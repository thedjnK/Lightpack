// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef CAMERA_H
#define CAMERA_H

#include <QCoreApplication>
#include <QAction>
#include <QCamera>
#include <QImageCapture>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QMediaRecorder>
//#include <QMainWindow>

#include <memory>

QT_BEGIN_NAMESPACE
//namespace Ui {
//class Camera;
//}
class QActionGroup;
QT_END_NAMESPACE

//class Camera : public QMainWindow
class Camera : public QObject
{
    Q_OBJECT

public:
    explicit Camera(QObject *parent = nullptr);
    ~Camera();

private slots:
    void init();
    void setCamera(const QCameraDevice &cameraDevice);

    void startCamera();
    void stopCamera();

    void record();
    void stop();

//    void configureVideoSettings();

    void displayRecorderError();
    void displayCameraError();

//    void updateCameraDevice(QAction *action);

//    void updateCameraActive(bool active);
//    void updateCaptureMode();
//    void updateRecorderState(QMediaRecorder::RecorderState state);

//    void displayViewfinder();
//    void displayCapturedImage();

//    void readyForCapture(bool ready);
//    void imageSaved(int id, const QString &fileName);

//    void updateCameras();

//protected:
//    void closeEvent(QCloseEvent *event) override;

private:
//    std::unique_ptr<Ui::Camera> ui;

    QActionGroup *videoDevicesGroup = nullptr;

    QMediaDevices m_devices;
//    std::unique_ptr<QImageCapture> m_imageCapture;
    QMediaCaptureSession m_captureSession;
    std::unique_ptr<QCamera> m_camera;
    std::unique_ptr<QMediaRecorder> m_mediaRecorder;

    bool m_isCapturingImage = false;
    bool m_applicationExiting = false;
    bool m_doImageCapture = true;
};

#endif
