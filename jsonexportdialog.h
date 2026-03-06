#ifndef JSONEXPORTDIALOG_H
#define JSONEXPORTDIALOG_H

#include <QDialog>
#include <QFileDialog>

namespace Ui {
class jsonExportDialog;
}

class jsonExportDialog : public QDialog
{
    Q_OBJECT

public:
    explicit jsonExportDialog(QWidget *parent = nullptr);
    ~jsonExportDialog();
    QString exportPath;
    bool isContentInclude();

private slots:
    void on_choosePath_clicked();

private:
    Ui::jsonExportDialog *ui;
};

#endif // JSONEXPORTDIALOG_H
