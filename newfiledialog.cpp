#include "newfiledialog.h"
#include "ui_newfiledialog.h"

newFileDialog::newFileDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::newFileDialog)
{
    ui->setupUi(this);

    ui->isImageBg->setChecked(true);
}

newFileDialog::~newFileDialog()
{
    delete ui;
}

elementData newFileDialog::getBgData()
{
    elementData data;
    data.type = elementType::background;
    if(ui->isColorBg->isChecked())
    {
        //create a color-filled image as bg
        QImage m_bgImage(ui->canvaWidth->value(),
                         ui->canvaHeight->value(),
                         QImage::Format_ARGB32);
        m_bgImage.fill(bgColor);
        bgImage = m_bgImage;
    }
    data.x = 0;
    data.y = 0;
    data.w = bgImage.width();
    data.h = bgImage.height();

    data.image = bgImage;
    data.name = ui->nameEdit->text();
    //因为render engine首先依据background类别来初始化
    //其余的参数均不需要，在render engine中也不需要考虑，因此留空
    return data;
}
void newFileDialog::on_chooseImage_clicked()
{
    QString path = QFileDialog::getOpenFileName(this,
                                                "选择背景图片"
                                                "Image(*.jpg *.jpeg *.png");
    bgImage.load(path);
    //将图片wh直接作为画布wh
    ui->canvaHeight->setValue(bgImage.height());
    ui->canvaWidth->setValue(bgImage.width());
    ui->imagePath->setText(path);
    QFileInfo file(path);
    ui->nameEdit->setText(file.fileName());
}


void newFileDialog::on_chooseColor_clicked()
{
   bgColor = QColorDialog::getColor(Qt::white,
                                    this,
                                    "选择背景颜色");
    QString colorName = bgColor.name();
    QString textColor = (bgColor.lightness() > 128)?"black":"white";
    QString style = QString(
                        "background-color: %1; "
                        "color: %2; "
                        "border: 1px solid #888888;"
                        ).arg(colorName,textColor);
    ui->colorPreview->setStyleSheet(style);
}

