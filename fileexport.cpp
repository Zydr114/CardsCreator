#include "fileexport.h"

fileExport::fileExport() {}

const quint64 MAGIC_NUM = 0xCA2D2025;

const qint32 FILE_VER = 1;

bool fileExport::savePreset(const QString &path,
                            const QList<elementData> elements,
                            const int CANVAS_W, const int CANVAS_H ,QString &errMessage)
{
    //basic json file structrue:
    //root->elementlist<item(name,boxRect,style)>
    QJsonObject root;
    root["canvasH"] = CANVAS_H;
    root["canvasW"] = CANVAS_W;

    QJsonArray elementList;
    for(const elementData &data : elements)
    {
        QJsonObject item;
        item["name"] = data.name;

        QJsonArray boxRect;
        boxRect<<data.x
               <<data.y
               <<data.w
               <<data.h;
        item["rect"] = boxRect;

        QJsonObject style;
        if(data.type == elementType::background)
        {
            item["type"] = static_cast<int>(elementType::background);
        }
        if(data.type == elementType::image)
        {
            item["type"] = static_cast<int>(elementType::image);
            style["blendMode"] = static_cast<int>(data.blendMode);
            style["scaleMode"] = static_cast<int>(data.imagetype);
        }
        if(data.type == elementType::text)
        {
            item["type"] = static_cast<int>(elementType::text);
            style["font"] = data.font.toString();
            style["color"] = data.fontColor.name(QColor::HexArgb);
            style["alignFlag"] = data.alignFlag;
        }
        item["style"] = style;
        elementList.append(item);
    }
    root["elementList"] = elementList;

    QFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug()<<"Failed to open file in \""<<path<<"\"";
        return false;
    }
    QJsonDocument doc(root);
    QByteArray bytes = doc.toJson(QJsonDocument::Indented);

    file.write(bytes);
    file.close();

    return true;
}

bool fileExport::loadPreset(const QString &path,
                QList<elementData> &elements,
                int &CANVAS_W, int &CANVAS_H, QString &errMessage)
{
    errMessage.clear();
    QFile file(path);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        errMessage = "打开文件失败！";
        return false;
    }

    QByteArray bytes = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(bytes, &error);
    if(error.error != QJsonParseError::NoError || !doc.isObject())
    {
        errMessage = "Json文件解析失败！";
        return false;
    }
    //在一切都成功之后。。。
    //。。。初始化一切
    elements.clear();
    CANVAS_H = 0;
    CANVAS_W = 0;
    //实现读取json
    QJsonObject root = doc.object();
    CANVAS_H = root["canvasH"].toInt();
    CANVAS_W = root["canvasW"].toInt();

    QJsonArray elementList = root["elementList"].toArray();
    for(const QJsonValue &val : std::as_const(elementList))
    {
        QJsonObject obj = val.toObject();
        elementData data;
        data.name = obj["name"].toString();
        QJsonArray rectArr = obj["rect"].toArray();
        if (rectArr.size() == 4)
        {
            data.x = rectArr[0].toInt();
            data.y = rectArr[1].toInt();
            data.w = rectArr[2].toInt();
            data.h = rectArr[3].toInt();
        }
        QJsonObject style = obj["style"].toObject();
        if(static_cast<elementType>(obj["type"].toInt()) == elementType::background)
        {
            data.type = elementType::background;
        }
        if(static_cast<elementType>(obj["type"].toInt()) == elementType::image)
        {
            data.type = elementType::image;
            data.blendMode = static_cast<QPainter::CompositionMode>(style["blendMode"].toInt());
            data.imagetype = static_cast<imageType>(style["scaleMode"].toInt());
        }
        if(static_cast<elementType>(obj["type"].toInt()) == elementType::text)
        {
            data.type = elementType::text;
            data.font.fromString(style["font"].toString());
            data.alignFlag = style["alignFlag"].toInt();
            data.fontColor = style["color"].toString();
        }
        elements.push_back(data);
    }
    return true;
}

bool fileExport::saveProject(const QString &path,
                             const QList<elementData> elements,
                             const int CANVAS_W, const int CANVAS_H, QString &errMessage)
{
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly))
    {
        errMessage = "保存工程失败！";
        return false;
    }

    QDataStream out(&file);

    QMap<QString, QImage> imagePool;
    int imageRes = 1;

    QJsonObject root;
    root["canvasH"] = CANVAS_H;
    root["canvasW"] = CANVAS_W;

    QJsonArray elementList;
    for(const elementData &data : elements)
    {
        QJsonObject item;
        item["name"] = data.name;

        QJsonArray boxRect;
        boxRect<<
            data.x<<
            data.y<<
            data.w<<
            data.h;
        item["rect"] = boxRect;
        QJsonObject style;
        if(data.type == elementType::background)
        {
            item["type"] = static_cast<int>(elementType::background);
            imagePool.insert("bg",data.image);
        }
        if(data.type == elementType::image)
        {
            item["type"] = static_cast<int>(elementType::image);
            style["blendMode"] = static_cast<int>(data.blendMode);
            style["scaleMode"] = static_cast<int>(data.imagetype);
            if(!data.image.isNull())
            {
                QString resId = QString("res_%1").arg(imageRes++);
                imagePool.insert(resId, data.image);
                item["content"] = resId;
            }
        }
        if(data.type == elementType::text)
        {
            item["type"] = static_cast<int>(elementType::text);
            item["content"] = data.content;
            style["font"] = data.font.toString();
            style["color"] = data.fontColor.name(QColor::HexArgb);
            style["alignFlag"] = data.alignFlag;
        }
        item["style"] = style;
        elementList.append(item);
    }
    root["elementList"] = elementList;
    //write to binary file
    out.setVersion(QDataStream::Qt_6_0);
    //head meta data
    out<<MAGIC_NUM<<FILE_VER;
    out<<CANVAS_W<<CANVAS_H;
    //binary json data;
    QJsonDocument doc(root);
    out<<doc.toJson(QJsonDocument::Compact);
    //image resource pool
    out<<imagePool;

    file.close();
    return true;
}

bool fileExport::loadProject(const QString &path,
                             QList<elementData> &elements,
                             int &CANVAS_W, int &CANVAS_H, QString &errMessage)
{
    errMessage.clear();
    QFile file(path);

    if(!file.open(QIODevice::ReadOnly))
    {
        errMessage = "打开工程文件失败！";
        return false;
    }

    QDataStream in(&file);
    //check meta data isValid
    quint64 magic;
    qint32 version;
    int w,h;

    in.setVersion(QDataStream::Qt_6_0);
    in>>magic>>version;
    if(magic != MAGIC_NUM)
    {
        errMessage = "不支持的格式！";
        return false;
    }
    QByteArray bytes;
    QMap<QString,QImage> imagePool;

    in>>w>>h;
    CANVAS_H = h;
    CANVAS_W = w;

    in>>bytes;
    in>>imagePool;
    if(in.status()!=QDataStream::Ok)
    {
        errMessage = "工程文件损坏！";
        return false;
    }
    //analyse project file
    //translate to json
    QJsonObject root = QJsonDocument::fromJson(bytes).object();

    elements.clear();
    QJsonArray elementList = root["elementList"].toArray();
    for(const QJsonValue &val : std::as_const(elementList))
    {
        elementData data;
        QJsonObject obj = val.toObject();

        data.name = obj["name"].toString();

        QJsonArray rectArr = obj["rect"].toArray();
        if(rectArr.size() == 4)
        {
            data.x = rectArr[0].toInt();
            data.y = rectArr[1].toInt();
            data.w = rectArr[2].toInt();
            data.h = rectArr[3].toInt();
        }
        QJsonObject style = obj["style"].toObject();
        if(static_cast<elementType>(obj["type"].toInt()) == elementType::background)
        {
            data.type = elementType::background;
            data.image = imagePool["bg"];
        }
        if(static_cast<elementType>(obj["type"].toInt()) == elementType::image)
        {
            data.type = elementType::image;
            data.blendMode = static_cast<QPainter::CompositionMode>(style["blendMode"].toInt());
            data.imagetype = static_cast<imageType>(style["scaleMode"].toInt());
            data.image = imagePool[obj["content"].toString()];
        }
        if(static_cast<elementType>(obj["type"].toInt()) == elementType::text)
        {
            data.type = elementType::text;
            data.font.fromString(style["font"].toString());
            data.alignFlag = style["alignFlag"].toInt();
            data.fontColor = style["color"].toString();
            data.content = obj["content"].toString();
        }
        elements.push_back(data);
    }
    return true;
}
