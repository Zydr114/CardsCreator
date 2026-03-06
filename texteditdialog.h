#ifndef TEXTEDITDIALOG_H
#define TEXTEDITDIALOG_H

#include "elementData.h"

#include <QDialog>
#include <QColorDialog>

namespace Ui {
class textEditDialog;
}

class textEditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit textEditDialog(QWidget *parent = nullptr);
    ~textEditDialog();

    void loadData(const elementData data);
    elementData getData() const;

private slots:
    void on_chooseColor_clicked();

private:
    Ui::textEditDialog *ui;
    QColor m_color = Qt::black;
    void updateColorPreview(QColor color);
};

#endif // TEXTEDITDIALOG_H
