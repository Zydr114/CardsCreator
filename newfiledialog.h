#ifndef NEWFILEDIALOG_H
#define NEWFILEDIALOG_H

#include <QDialog>
#include <QColorDialog>
#include <QFileDialog>
#include <QFileInfo>

#include "elementData.h"

namespace Ui {
class newFileDialog;
}

class newFileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit newFileDialog(QWidget *parent = nullptr);
    ~newFileDialog();

    elementData getBgData();

private slots:
    void on_chooseImage_clicked();

    void on_chooseColor_clicked();

private:
    Ui::newFileDialog *ui;
    QImage bgImage;
    QColor bgColor;
    int w,h;
};

#endif // NEWFILEDIALOG_H
