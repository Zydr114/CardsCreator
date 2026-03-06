#ifndef IMAGEEDITDIALOG_H
#define IMAGEEDITDIALOG_H

#include "elementData.h"

#include <QDialog>
#include <QPixmap>
#include <QFileDialog>

namespace Ui {
class imageEditDialog;
}

class imageEditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit imageEditDialog(QWidget *parent = nullptr);
    ~imageEditDialog();

    void loadData(const elementData data);
    elementData getData() const;
    //所有对图片的修改都先暂时在存储在processedImage中，在getData()中回写到data.image中
    QImage m_originImage;
    QImage m_processedImage;
    QString name;

private slots:
    void on_chooseImage_clicked();

    void on_isGray_checkStateChanged(const Qt::CheckState &arg1);

    void on_isReverse_checkStateChanged(const Qt::CheckState &arg1);

    void on_imageX_valueChanged(int arg1);

    void on_imageY_textChanged(const QString &arg1);

    void on_imageWidth_textChanged(const QString &arg1);

    void on_imageHeight_valueChanged(int arg1);

    void on_imageX_textChanged(const QString &arg1);

    void on_imageHeight_textChanged(const QString &arg1);

    void on_imageWidth_valueChanged(int arg1);

    void on_imageY_valueChanged(int arg1);

private:
    Ui::imageEditDialog *ui;
    void updatePreview();
};

#endif // IMAGEEDITDIALOG_H
