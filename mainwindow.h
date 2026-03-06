#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "elementData.h"

#include <QMainWindow>
#include <QListWidgetItem>
#include <QPainter>
#include <QMessageBox>
#include <QTimer>
#include <QResizeEvent>
#include <QStandardPaths>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonValue>
#include <QFile>
#include <QMenu>
#include <QAction>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QList<elementData> m_elementList;

protected:
    bool eventFilter(QObject *watched,QEvent *event) override;

private slots:
    void on_insertText_triggered();

    void on_insertImage_triggered();

    void on_elementList_itemDoubleClicked(QListWidgetItem *item);

    void on_newFile_triggered();

    void on_build_triggered();

    void on_write_triggered();

    void on_read_triggered();

    void on_saveProj_triggered();

    void on_loadProj_triggered();

    void on_elementList_currentRowChanged(int currentRow);

    void on_list_element_rightclick(const QPoint &pos);

private:
    Ui::MainWindow *ui;
    void refreshUiList();
    void editElement(int row);
    void deleteElement(int row);
    void copyElement(int row);
    void updatePreview();
    QImage renderEngine(int currentRow = -1);

    int currentRow = -1;

    bool isBgExist();
    int CANVAS_H;
    int CANVAS_W;

    QString errMessage;//use to communicate with fileExport

    QTimer *m_resizeTimer;
};
#endif // MAINWINDOW_H
