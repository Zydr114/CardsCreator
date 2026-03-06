#ifndef ELEMENTDATA_H
#define ELEMENTDATA_H
#include <QPainter>
#include <QImage>

enum class elementType
{
    image,
    text,
    background,
};
enum class imageType
{
    fill,
    stretch,
    scaled,
};

struct elementData
{
    //public data
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;//a element box's (for example)RR axis is (x+w,y-h)
    QString name;
    elementType type;
    //text sp data
    QString content;
    QFont font;//include font,point,bold/itallic...
    int alignFlag = Qt::AlignLeft;
    QColor fontColor = Qt::black;
    //image sp data
    QImage image;
    imageType imagetype;
    QPainter::CompositionMode blendMode = QPainter::CompositionMode_Source;
};

#endif // ELEMENTDATA_H
