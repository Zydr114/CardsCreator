#ifndef FILEEXPORT_H
#define FILEEXPORT_H

#include <QString>
#include <QList>
#include <QImage>
#include <QMap>

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonValue>

#include <QIODevice>
#include <QFile>
#include <QDataStream>

#include <QFileDialog>
#include <QStandardPaths>

#include "elementData.h"

class fileExport
{
public:
    fileExport();

    static bool savePreset(const QString &path,
                           const QList<elementData> elements,
                           const int CANVAS_W, const int CANVAS_H, QString &errMessage);

    static bool loadPreset(const QString &path,
                           QList<elementData> &elements,
                           int &CANVAS_W, int &CANVAS_H, QString &errMessage);

    static bool saveProject(const QString &path,
                            const QList<elementData> elements,
                            const int CANVAS_W, const int CANVAS_H, QString &errMessage);

    static bool loadProject(const QString &path,
                            QList<elementData> &elements,
                            int &CANVAS_W, int &CANVAS_H, QString &errMessage);
};

#endif // FILEEXPORT_H
