// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "camera.h"

#include <QCoreApplication>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    Camera *camera = new Camera(app.instance());
//    Camera camera;
//    camera.init();
//    camera.show();

    app.exec();
    delete camera;
    camera = nullptr;
    return 0;
};
