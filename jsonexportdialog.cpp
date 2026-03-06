#include "jsonexportdialog.h"
#include "ui_jsonexportdialog.h"

jsonExportDialog::jsonExportDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::jsonExportDialog)
{
    ui->setupUi(this);
}

jsonExportDialog::~jsonExportDialog()
{
    delete ui;
}

void jsonExportDialog::on_choosePath_clicked()
{
    exportPath = QFileDialog::getSaveFileName(this,
                                              "导出"
                                              "Json File(*.json)");
    ui->pathPreview->setText(exportPath);
}

bool jsonExportDialog::isContentInclude()
{
    return ui->isContentInclude->isChecked();
}
