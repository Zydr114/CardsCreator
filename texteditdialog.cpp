#include "texteditdialog.h"
#include "ui_texteditdialog.h"

textEditDialog::textEditDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::textEditDialog)
{
    ui->setupUi(this);

    ui->textBoldness->addItem("极细 (Thin)",static_cast<int>(QFont::Thin));      // 0
    ui->textBoldness->addItem("细体 (Light)",static_cast<int>(QFont::Light));     // 25
    ui->textBoldness->addItem("正常 (Normal)",static_cast<int>(QFont::Normal));    // 50
    ui->textBoldness->addItem("中等 (Medium)",static_cast<int>(QFont::Medium));    // 57
    ui->textBoldness->addItem("半粗 (DemiBold)",static_cast<int>(QFont::DemiBold));  // 63
    ui->textBoldness->addItem("粗体 (Bold)",static_cast<int>(QFont::Bold));      // 75
    ui->textBoldness->addItem("特粗 (ExtraBold)",static_cast<int>(QFont::ExtraBold)); // 81
    ui->textBoldness->addItem("极粗 (Black)",static_cast<int>(QFont::Black));     // 87
}

textEditDialog::~textEditDialog()
{
    delete ui;
}

void textEditDialog::loadData(const elementData data)
{
    //load data from current elementData to dialog
    ui
        ->textEdit->
        setPlainText(data.content);
    ui
        ->textFont->
        setCurrentFont(data.font);
    ui
        ->textPoint->
        setValue(data.font.pointSize());
    ui->X_axis->setValue(data.x);
    ui->Y_axis->setValue(data.y);
    ui->boxHeight->setValue(data.h);
    ui->boxWidth->setValue(data.w);
    ui->elementName->setText(data.name);

    m_color = data.fontColor;
    updateColorPreview(m_color);
    //font data load
    ui->isItalic->setChecked(data.font.italic());
    ui->isUnderline->setChecked(data.font.underline());
    ui->textFont->setCurrentFont(data.font);
    ui->textPoint->setValue(data.font.pointSize());
    //处理字重数据
    int boldIndex = ui->textBoldness->findData(data.font.weight());
    if(boldIndex != -1)
    {
        ui->textBoldness->setCurrentIndex(boldIndex);
    }
    else
    {
        ui->textBoldness->setCurrentIndex(static_cast<int>(QFont::Normal));
    }
    switch(data.alignFlag)
    {
        case Qt::AlignLeft:
            ui->isLeft->setChecked(true);
            break;
        case Qt::AlignCenter:
            ui->isMiddle->setChecked(true);
            break;
        case Qt::AlignRight:
            ui->isRight->setChecked(true);
            break;
    }
}

elementData textEditDialog::getData() const
{
    elementData data;
    //read the dialog's data
    //set form data
    data.type = elementType::text;
    if(ui->isLeft->isChecked())
    {
        data.alignFlag = Qt::AlignLeft;
    }
    if(ui->isMiddle->isChecked())
    {
        data.alignFlag = Qt::AlignCenter;
    }
    if(ui->isRight->isChecked())
    {
        data.alignFlag = Qt::AlignRight;
    }
    data.x = ui->X_axis->value();
    data.y = ui->Y_axis->value();
    data.w = ui->boxWidth->value();
    data.h = ui->boxHeight->value();
    data.content = ui->textEdit->toPlainText();
    //set font data
    QFont font = ui->textFont->currentFont();
    font.setItalic(ui->isItalic->isChecked());
    font.setUnderline(ui->isUnderline->isChecked());
    font.setPointSize(ui->textPoint->value());
    font.setWeight(static_cast<QFont::Weight>(ui->textBoldness->currentData().toInt()));
    data.font = font;
    //set default name
    if(ui->elementName->text().isEmpty())
    {
        QString cleanText = data.content.simplified();
        const int MAX_END = 6;
        if(data.content.length() > MAX_END)
        {
            data.name = cleanText.left(MAX_END) + "...";
        }
        else
        {
            data.name = cleanText;
        }
    }
    else
    {
    //set given name
    data.name = ui->elementName->text();
    }
    data.fontColor = m_color;
    return data;
}

void textEditDialog::on_chooseColor_clicked()
{
    QColor initialColor = m_color;
    QColor color = QColorDialog::getColor(initialColor, this, "选择字体颜色");

    if(color.isValid())
    {
        m_color = color;
    }
    //update label color preview
    updateColorPreview(m_color);

}

void textEditDialog::updateColorPreview(QColor color)
{
    QString colorName = color.name();
    QString textColor = (color.lightness() > 128)?"black":"white";
    QString style = QString(
                        "background-color: %1; "
                        "color: %2; "
                        "border: 1px solid #888888;"
                        ).arg(colorName,textColor);

    ui->colorPreview->setStyleSheet(style);
    ui->colorPreview->setText(colorName.toUpper());
    ui->colorPreview->setAlignment(Qt::AlignCenter);
}

