#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "texteditdialog.h"
#include "imageeditdialog.h"
#include "newfiledialog.h"
#include "fileexport.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("CardsCreator Ver 2.0");
    //initialize resize-timer
    m_resizeTimer = new QTimer(this);
    m_resizeTimer->setSingleShot(true);//chu fa shi fan hui true,qie dan ci chu fa
    m_resizeTimer->setInterval(100);//100ms
    //lian jie ding shi qi xing hao ,xiao dou ,shi xian preview_label de suo fang
    connect(m_resizeTimer,&QTimer::timeout,this,&MainWindow::updatePreview);
    ui->splitter->setSizes({200,800});
    if(ui->imagePreview)
    {
        ui->imagePreview->installEventFilter(this);
    }
    //实现自定义右键菜单
    ui->elementList->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(ui->elementList,
            &QListWidget::customContextMenuRequested,
            this,
            &MainWindow::on_list_element_rightclick);
}
MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::refreshUiList()
{
    ui->elementList->clear();
    for(const elementData &data : std::as_const(m_elementList))
    {
        QIcon icon;
        QString name;
        if(data.type == elementType::image)
        {
            icon = style()->standardIcon(QStyle::SP_FileIcon);
            name = data.name;
        }
        if(data.type == elementType::text)
        {
            icon = style()->standardIcon(QStyle::SP_MessageBoxInformation);
            name = data.name;
        }
        if(data.type == elementType::background)
        {
            icon = style()->standardIcon(QStyle::SP_DirHomeIcon);
            name = "背景：" + data.name;
            this->setWindowTitle("CardsCreator Ver 2.0  :  " +
                                 data.name +
                                 "  (" + QString::number(CANVAS_W) + "*"+ QString::number(CANVAS_H) + ")");
        }
        QListWidgetItem *item = new QListWidgetItem(icon,name);
        ui->elementList->addItem(item);
    }
}

void MainWindow::on_insertText_triggered()
{
    if(!isBgExist())
    {
        QMessageBox::warning(this,"警告","项目不存在");
        return;
    }
    elementData temp;
    temp.type = elementType::text;
    m_elementList.push_back(temp);
    refreshUiList();
    int newRow = m_elementList.size() - 1;
    ui->elementList->setCurrentRow(newRow);
    editElement(newRow);
    updatePreview();
}

void MainWindow::on_insertImage_triggered()
{
    if(!isBgExist())
    {
        QMessageBox::warning(this,"警告","项目不存在");
        return;
    }
    elementData temp;
    temp.type = elementType::image;
    m_elementList.push_back(temp);
    refreshUiList();
    int newRow = m_elementList.size() - 1;
    ui->elementList->setCurrentRow(newRow);
    editElement(newRow);
    updatePreview();
}

void MainWindow::editElement(int row)
{
    elementData &data = m_elementList[row];
    if(data.type == elementType::text)
    {
        textEditDialog dialog(this);
        dialog.setWindowTitle("编辑文本元素");

        dialog.loadData(data);
        if(dialog.exec() == QDialog::Accepted)
        {
            data = dialog.getData();
            refreshUiList();
        }
    }
    if(data.type == elementType::image)
    {
        imageEditDialog dialog(this);
        dialog.setWindowTitle("编辑图片元素");

        dialog.loadData(data);
        if(dialog.exec() == QDialog::Accepted)
        {
            data = dialog.getData();
            refreshUiList();
        }
    }
}

void MainWindow::on_elementList_itemDoubleClicked(QListWidgetItem *item)
{
    int row = ui->elementList->row(item);
    editElement(row);
    updatePreview();
    if (row < ui->elementList->count())
    {
        ui->elementList->setCurrentRow(row);
    }
}

QImage MainWindow::renderEngine(int currentRow)
{
    //main render engine
    //read the elementList by row,choose the type,paint the element
    QImage canvas(CANVAS_W, CANVAS_H, QImage::Format_ARGB32_Premultiplied);

    canvas.fill(Qt::transparent);
    QPainter painter(&canvas);
    // 开启抗锯齿
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    int counter = 0;
    for (const elementData &data : std::as_const(m_elementList))
    {
        painter.save();
        painter.setCompositionMode(data.blendMode);
        if (data.type == elementType::background)
        {
            if (!data.image.isNull()) {
                // 背景强制铺满整个画布，忽略 x,y,w,h
                painter.drawImage(QRect(0, 0, CANVAS_W, CANVAS_H), data.image);
            }
        }
        else if (data.type == elementType::image)
        {
            if (!data.image.isNull())
            {
                //转换成pixmap加快绘制
                QRect targetRect(data.x, data.y, data.w, data.h);
                QPixmap pix = QPixmap::fromImage(data.image);

                if (data.imagetype == imageType::stretch)
                {
                    painter.drawPixmap(targetRect, pix);
                }
                else if (data.imagetype == imageType::scaled)
                {
                    QPixmap scaled = pix.scaled(targetRect.size(),
                                                Qt::KeepAspectRatio,
                                                Qt::SmoothTransformation);

                    // 计算居中位置
                    int x = targetRect.x() + (targetRect.width() - scaled.width()) / 2;
                    int y = targetRect.y() + (targetRect.height() - scaled.height()) / 2;

                    painter.drawPixmap(x, y, scaled);
                }
                else if (data.imagetype == imageType::fill)
                {
                    painter.setClipRect(targetRect);

                    QPixmap scaled = pix.scaled(targetRect.size(),
                                                Qt::KeepAspectRatioByExpanding,
                                                Qt::SmoothTransformation);
                    // 计算居中位置
                    int x = targetRect.x() + (targetRect.width() - scaled.width()) / 2;
                    int y = targetRect.y() + (targetRect.height() - scaled.height()) / 2;

                    painter.drawPixmap(x, y, scaled);
                }
            }
        }
        else if (data.type == elementType::text)
        {
            // 设置字体
            painter.setFont(data.font);
            // 设置颜色
            painter.setPen(data.fontColor);
            // 定义绘制区域
            QRect textRect(data.x, data.y, data.w, data.h);
            int flags = data.alignFlag | Qt::TextWordWrap;
            painter.drawText(textRect,
                             flags,
                             data.content);
        }

        painter.restore();

        counter++;
    }
    //绘制选中元素的边框
    if(currentRow >= 1)
    {
        //依据窗口大小动态调整线宽
        QPen dashline(Qt::red, ui->imagePreview->width()/400, Qt::DashLine);
        painter.setPen(dashline);
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(QRect(m_elementList.at(currentRow).x,
                               m_elementList.at(currentRow).y,
                               m_elementList.at(currentRow).w,
                               m_elementList.at(currentRow).h));
    }
    return canvas;
}

void MainWindow::updatePreview()
{
    currentRow = ui->elementList->currentRow();
    QImage finalImage = renderEngine(currentRow);

    //display to ui
    if (ui->imagePreview)
    {
        // 获取 Label 实际大小
        QSize labelSize = ui->imagePreview->size();
        // 缩放到 Label 大小显示
        QPixmap previewPix = QPixmap::fromImage(finalImage).scaled(labelSize,
                                                                   Qt::KeepAspectRatio,
                                                                   Qt::SmoothTransformation);
        ui->imagePreview->setPixmap(previewPix);
    }
}

void MainWindow::on_newFile_triggered()
{
    newFileDialog dialog(this);
    if(dialog.exec() == QDialog::Accepted)
    {
        ui->elementList->clear();
        MainWindow::m_elementList.clear();
        elementData data;
        data = dialog.getBgData();
        m_elementList.push_back(data);
        CANVAS_H = data.h;
        CANVAS_W = data.w;
    }
    refreshUiList();
    updatePreview();
}

bool MainWindow::isBgExist()
{
    if(m_elementList.isEmpty())
    {
        return false;
    }
    return true;
}

bool MainWindow::eventFilter(QObject *watched,QEvent *event)
{
    if(watched == ui->imagePreview && event->type() == QEvent::Resize)
    {
        m_resizeTimer->start();
        return QMainWindow::eventFilter(watched, event);
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::on_build_triggered()
{
    if(m_elementList.isEmpty())
    {
        QMessageBox::warning(this,"导出错误","当前没有图片内容！");
        return;
    }
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    //默认使用背景名作为文件名
    defaultPath += "/" + m_elementList.begin()->name + ".jpg";
    QString filePath = QFileDialog::getSaveFileName(this,
                                                    "导出",
                                                    defaultPath,
                                                    "JPG Image(*.jpg);;PNG Image(*.png);;BMP Image(*.bmp)");
    if(filePath.isEmpty())
    {
        return;
    }
    QImage finalImage = renderEngine(-1);
    //set dpi ≈300
    finalImage.setDotsPerMeterX(11811);
    finalImage.setDotsPerMeterY(11811);
    //save
    bool isSuccess = finalImage.save(filePath,nullptr,100);
    if(isSuccess)
    {
        QMessageBox::information(this, "成功", "卡牌导出成功！");
    }
    else
    {
        QMessageBox::critical(this, "失败", "图片保存失败，请检查路径或权限。");
    }
}

void MainWindow::on_write_triggered()
{
    errMessage.clear();
    if(m_elementList.isEmpty())
    {
        QMessageBox::warning(this,"导出错误","当前没有图片内容！");
        return;
    }
    QString filePath = QFileDialog::getSaveFileName(this,
                                                    "导出预设",
                                                    "",
                                                    "Json File(*.json)");
    if(!fileExport::savePreset(filePath, m_elementList, CANVAS_W, CANVAS_H, errMessage))
    {
        if(!errMessage.isEmpty())
        {
            QMessageBox::warning(this,"警告",errMessage);
            return;
        }
        return;
    }
    QMessageBox::information(this,"成功！", QString("预设已保存至:\n%1").arg(filePath));
}


void MainWindow::on_read_triggered()
{
    errMessage.clear();
    QString filePath = QFileDialog::getOpenFileName(this,
                                                    "读取预设",
                                                    "",
                                                    "Json File(*.json)");
    if(!fileExport::loadPreset(filePath, m_elementList, CANVAS_W, CANVAS_H, errMessage))
    {
        if(!errMessage.isEmpty())
        {
            QMessageBox::warning(this,"警告",errMessage);
            return;
        }
    }
    QMessageBox::information(this,"成功",QString("已成功读取位于:\n%1\n的预设").arg(filePath));
    QString bgPath = QFileDialog::getOpenFileName(this,
                                                  "选择背景图片",
                                                  "",
                                                  "JPG Image(*.jpg);;PNG Image(*.png);;BMP Image(*.bmp)");
    if(bgPath.isEmpty() || !m_elementList.begin()->image.load(bgPath))
    {
        QMessageBox::warning(this,"警告","未选择背景图片！");
        return;
    }
    refreshUiList();
    updatePreview();
}


void MainWindow::on_saveProj_triggered()
{
    errMessage.clear();
    if(m_elementList.isEmpty())
    {
        QMessageBox::warning(this,"导出错误","当前没有图片内容！");
        return;
    }
    QString filePath = QFileDialog::getSaveFileName(this,
                                                    "保存工程文件",
                                                    "",
                                                    "Cards Creator Building file(*.ccb)");
    if(!fileExport::saveProject(filePath, m_elementList, CANVAS_W, CANVAS_H, errMessage))
    {
        if(!errMessage.isEmpty())
        {
            QMessageBox::warning(this,"警告",errMessage);
            return;
        }
        return;
    }
    QMessageBox::information(this,"成功",QString("工程文件已成功保存至:\n%1").arg(filePath));
}


void MainWindow::on_loadProj_triggered()
{
    errMessage.clear();
    QString filePath = QFileDialog::getOpenFileName(this,
                                                    "读取工程文件",
                                                    "",
                                                    "Cards Creator Building file(*.ccb)");
    if(!fileExport::loadProject(filePath, m_elementList, CANVAS_W, CANVAS_H, errMessage))
    {
        if(!errMessage.isEmpty())
        {
            QMessageBox::warning(this,"警告",errMessage);
            return;
        }
    }
    QMessageBox::information(this,"成功",QString("已成功读取位于:\n%1\n的工程文件").arg(filePath));
    refreshUiList();
    updatePreview();
    ui->elementList->setCurrentRow(0);
}

void MainWindow::on_list_element_rightclick(const QPoint &pos)
{
    QListWidgetItem *item = ui->elementList->itemAt(pos);//鼠标传入的坐标上有没有元素？
    if(!item)
    {
        return;
    }
    int row = ui->elementList->row(item);

    //create menu
    QMenu menu(this);
    QAction *actionEdit = menu.addAction("编辑");
    QAction *actionDelete = menu.addAction("删除");
    QAction *actionCopy = menu.addAction("复制");

    if(m_elementList[row].type == elementType::background)
    {
        actionDelete->setEnabled(false);
        actionCopy->setEnabled(false);
    }
    //实现具体动作
    //。。。lambda表达式。。。匿名函数。。。从未知的可怖中括号中召唤出旧日的伟大存在。。。
    //在函数之间设下禁忌的联结。。
    connect(actionEdit,&QAction::triggered,
            [this,row](){this->editElement(row);});
    connect(actionDelete,&QAction::triggered,
            [this,row](){this->deleteElement(row);});
    connect(actionCopy,&QAction::triggered,
            [this,row](){this->copyElement(row);});

    menu.exec(ui->elementList->mapToGlobal(pos));//pos获取的是控件内的坐标，这里转换为全窗口的坐标
}

void MainWindow::deleteElement(int row)
{
    //越界检查
    if(row <= 0 || row >= m_elementList.size())
    {
        return;
    }
    //删除确认
    int reply = QMessageBox::question(this,
                                       "确认删除",
                                       "确定要删除这个图层吗？",
                                       QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;
    m_elementList.removeAt(row);

    delete ui->elementList->takeItem(row);
    //设定选中到删除的上一个元素
    currentRow = currentRow - 1;
    refreshUiList();
    updatePreview();
}

void MainWindow::copyElement(int row)
{
    if(row <= 0 || row >= m_elementList.size())
    {
        return;
    }
    elementData copy;
    copy = m_elementList[row];
    copy.name = copy.name + "-副本";
    m_elementList.push_back(copy);
    refreshUiList();
    updatePreview();
}

void MainWindow::on_elementList_currentRowChanged(int currentRow)
{
    updatePreview();
}

