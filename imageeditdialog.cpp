#include "imageeditdialog.h"
#include "ui_imageeditdialog.h"

imageEditDialog::imageEditDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::imageEditDialog)
{
    ui->setupUi(this);

    //initialize comboBox
    ui->compositionMode->clear();
    ui->compositionMode->addItem("正常",static_cast<int>(QPainter::CompositionMode_Source));
    ui->compositionMode->addItem("正片叠底",static_cast<int>(QPainter::CompositionMode_Multiply));
    ui->compositionMode->addItem("滤色",static_cast<int>(QPainter::CompositionMode_Screen));
    ui->compositionMode->addItem("叠加",static_cast<int>(QPainter::CompositionMode_Overlay));

    ui->scaleMode->clear();
    ui->scaleMode->addItem("保持比例",static_cast<int>(imageType::scaled));
    ui->scaleMode->addItem("拉伸",static_cast<int>(imageType::stretch));
    ui->scaleMode->addItem("填充",static_cast<int>(imageType::fill));
}

imageEditDialog::~imageEditDialog()
{
    delete ui;
}

void imageEditDialog::updatePreview()//更新预览就是对m_processedImage做修改，然后展示
{
    //检查是否存在
    if(m_originImage.isNull())
    {
        return;
    }
    QImage temp;
    //进行裁切
    int x = ui->imageX->value();
    int y = ui->imageY->value();
    int w = ui->imageWidth->value();
    int h = ui->imageHeight->value();
    QRect copyRect(x,y,w,h);
    if(w > 0 && h > 0)
    {
        temp = m_originImage.copy(copyRect);
    }
    //其余特效
    if(ui->isGray->isChecked())
    {
        temp = temp.convertToFormat(QImage::Format_Grayscale8);
    }
    if(ui->isReverse->isChecked())
    {
        temp.invertPixels(QImage::InvertRgb);
    }
    m_processedImage = temp;
    //实现预览
    QPixmap preview = QPixmap::fromImage(m_processedImage);
    QSize labelSize = ui->preview->size();
    if(!preview.isNull())
    {
        preview = preview.scaled(labelSize,
                                 Qt::KeepAspectRatio,
                                 Qt::SmoothTransformation);
    }
    ui->preview->setPixmap(preview);
}
void imageEditDialog::loadData(const elementData data)
{
    //将图片存入m_originImage用作处理
    m_originImage = data.image;
    name = data.name;
    ui->imagePath->setText(name);
    //初始化box坐标的spinbox
    ui->X_axis->setValue(data.x);
    ui->Y_axis->setValue(data.y);
    ui->boxHeight->setValue(data.h);
    ui->boxWidth->setValue(data.w);
    //combo box的初始化
    int indexCom = ui->compositionMode->findData(static_cast<int>(data.blendMode));
    if(indexCom != -1)
    {
        ui->compositionMode->setCurrentIndex(indexCom);
    }
    int indexSca = ui->scaleMode->findData(static_cast<int>(data.imagetype));
    if(indexSca != -1)
    {
        ui->scaleMode->setCurrentIndex(indexSca);
    }

    //裁切初始化
    ui->imageX->setValue(0);
    ui->imageY->setValue(0);
    ui->imageHeight->setValue(data.image.height());
    ui->imageWidth->setValue(data.image.width());
    //位置初始化
    ui->X_axis->setValue(data.x);
    ui->Y_axis->setValue(data.y);
    //初始化预览
    this->layout()->activate();//先让窗口完全展开
    updatePreview();
}
//实现选择图片的逻辑
void imageEditDialog::on_chooseImage_clicked()
{
    QString path = QFileDialog::getOpenFileName(this
                                                ,"选择原始图片"
                                                "Image(*.jpg *.png *.jpeg);;All Files(*)");
    QFileInfo file(path);
    name = file.fileName();
    if(path.isEmpty())
    {
        return;
    }
    m_originImage.load(path);
    ui->imagePath->setText(name);
    //裁切初始化
    ui->imageX->setValue(0);
    ui->imageY->setValue(0);
    ui->imageHeight->setValue(m_originImage.height());
    ui->imageWidth->setValue(m_originImage.width());
    updatePreview();
}
elementData imageEditDialog::getData() const
{
    elementData data;
    //basic data
    data.x = ui->X_axis->value();
    data.y = ui->Y_axis->value();
    data.w = ui->boxWidth->value();
    data.h = ui->boxHeight->value();
    data.name = ui->imagePath->text();
    data.type = elementType::image;
    data.image = m_processedImage;
    /*data.imagetype =(imageType)ui->scaleMode->currentIndex();
     above is a typical cuiruodaimai,use c style type transform and non-static variant finding*/
    //a strong version
    int val = ui->scaleMode->currentData().toInt();
    data.imagetype = static_cast<imageType>(val);
    //dui yu ling yi ge comboBox,ye zhe yang xie
    val = ui->compositionMode->currentData().toInt();
    data.blendMode = static_cast<QPainter::CompositionMode>(val);
    return data;
}


void imageEditDialog::on_isGray_checkStateChanged(const Qt::CheckState &arg1)
{
    updatePreview();
}


void imageEditDialog::on_isReverse_checkStateChanged(const Qt::CheckState &arg1)
{
    updatePreview();
}

void imageEditDialog::on_imageX_valueChanged(int arg1)
{
    updatePreview();
}

void imageEditDialog::on_imageY_valueChanged(int arg1)
{
    updatePreview();
}

void imageEditDialog::on_imageWidth_valueChanged(int arg1)
{
    updatePreview();
}
void imageEditDialog::on_imageHeight_valueChanged(int arg1)
{
    updatePreview();
}

void imageEditDialog::on_imageX_textChanged(const QString &arg1)
{
    updatePreview();
}

void imageEditDialog::on_imageY_textChanged(const QString &arg1)
{
    updatePreview();
}


void imageEditDialog::on_imageWidth_textChanged(const QString &arg1)
{
    updatePreview();
}

void imageEditDialog::on_imageHeight_textChanged(const QString &arg1)
{
    updatePreview();
}
