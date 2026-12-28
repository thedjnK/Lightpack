// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "camera.h"
//#include "ui_camera.h"

//#include "videosettings.h"

#include <QCameraDevice>
#include <QMediaDevices>
#include <QMediaFormat>
#include <QMediaRecorder>
//#include <QVideoWidget>

//#include <QLineEdit>
//#include <QMessageBox>

#include <QAction>
#include <QActionGroup>
#include <QImage>
#include <QKeyEvent>
#include <QPalette>

#include <QDir>
#include <QTimer>

//#if QT_CONFIG(permissions)
//  #include <QPermission>
//#endif

//Camera::Camera() : ui(new Ui::Camera)
Camera::Camera(QObject *parent) : QObject{parent}
{
//    ui->setupUi(this);
    // disable all buttons by default
//    updateCameraActive(false);
//    readyForCapture(false);
//    ui->recordButton->setEnabled(false);
//    ui->pauseButton->setEnabled(false);
//    ui->stopButton->setEnabled(false);

    // try to actually initialize camera & mic
    init();
}

//Camera::~Camera() = default;
Camera::~Camera()
{
}

QString toFormattedString(const QCameraFormat &cameraFormat)
{
    QString string;
    const auto &separator = QStringLiteral(" ");

    string.append(QVideoFrameFormat::pixelFormatToString(cameraFormat.pixelFormat()));
    string.append(separator);

    string.append(QString::number(cameraFormat.resolution().width()));
    string.append(QStringLiteral("x"));
    string.append(QString::number(cameraFormat.resolution().height()));
    string.append(separator);

    string.append(QString::number(cameraFormat.minFrameRate()));
    string.append(QStringLiteral("-"));
    string.append(QString::number(cameraFormat.maxFrameRate()));
    string.append(QStringLiteral("FPS"));

    return string;
}

void Camera::init()
{
//#if QT_CONFIG(permissions)
//    // camera
//    QCameraPermission cameraPermission;
//    switch (qApp->checkPermission(cameraPermission)) {
//    case Qt::PermissionStatus::Undetermined:
//        qApp->requestPermission(cameraPermission, this, &Camera::init);
//        return;
//    case Qt::PermissionStatus::Denied:
//        qWarning("Camera permission is not granted!");
//        return;
//    case Qt::PermissionStatus::Granted:
//        break;
//    }
//#endif

    // Camera devices:

//    videoDevicesGroup = new QActionGroup(this);
//    videoDevicesGroup->setExclusive(true);
//    updateCameras();
//    connect(&m_devices, &QMediaDevices::videoInputsChanged, this, &Camera::updateCameras);

//    connect(videoDevicesGroup, &QActionGroup::triggered, this, &Camera::updateCameraDevice);
//    connect(ui->captureWidget, &QTabWidget::currentChanged, this, &Camera::updateCaptureMode);

    setCamera(QMediaDevices::defaultVideoInput());
}

void Camera::setCamera(const QCameraDevice &cameraDevice)
{
    m_camera.reset(new QCamera(cameraDevice));
    m_captureSession.setCamera(m_camera.get());

//    connect(m_camera.get(), &QCamera::activeChanged, this, &Camera::updateCameraActive);
    connect(m_camera.get(), &QCamera::errorOccurred, this, &Camera::displayCameraError);

    if (!m_mediaRecorder) {
        m_mediaRecorder.reset(new QMediaRecorder);
        m_captureSession.setRecorder(m_mediaRecorder.get());
//        connect(m_mediaRecorder.get(), &QMediaRecorder::recorderStateChanged, this,
//                &Camera::updateRecorderState);
//        connect(m_mediaRecorder.get(), &QMediaRecorder::durationChanged, this,
//                &Camera::updateRecordTime);
        connect(m_mediaRecorder.get(), &QMediaRecorder::errorChanged, this,
                &Camera::displayRecorderError);
    }

//    if (!m_imageCapture) {
//        m_imageCapture.reset(new QImageCapture);
//        m_captureSession.setImageCapture(m_imageCapture.get());
//        connect(m_imageCapture.get(), &QImageCapture::readyForCaptureChanged, this,
//                &Camera::readyForCapture);
//        connect(m_imageCapture.get(), &QImageCapture::imageCaptured, this,
//                &Camera::processCapturedImage);
//        connect(m_imageCapture.get(), &QImageCapture::imageSaved, this, &Camera::imageSaved);
//        connect(m_imageCapture.get(), &QImageCapture::errorOccurred, this,
//                &Camera::displayCaptureError);
//    }

//    m_captureSession.setVideoOutput(ui->viewfinder);

//    updateCameraActive(m_camera->isActive());
//    updateRecorderState(m_mediaRecorder->recorderState());
//    readyForCapture(m_imageCapture->isReadyForCapture());


    const QList<QCameraFormat> videoFormats = m_camera.get()->cameraDevice().videoFormats();

    for (const QCameraFormat &format : videoFormats)
    {
        //ui->videoFormatBox->addItem(toFormattedString(format), QVariant::fromValue(format));
        qDebug() << toFormattedString(format);
//        if (format.pixelFormat() == QVideoFrameFormat::Format_YUYV)
//        if (format.pixelFormat() == QVideoFrameFormat::Format_YUYV)
        if (format.pixelFormat() == QVideoFrameFormat::Format_Jpeg)
        {
qDebug() << "found 1";
            if (format.resolution().width() == 1280 && format.resolution().height() == 720)
            {
qDebug() << "found 2";
                m_mediaRecorder.get()->setVideoResolution(format.resolution());
                m_mediaRecorder.get()->setVideoFrameRate(30);
                m_mediaRecorder.get()->captureSession()->camera()->setCameraFormat(format);

                QMediaFormat formatnew;
                formatnew.setFileFormat(QMediaFormat::FileFormat::MPEG4);
                formatnew.setVideoCodec(QMediaFormat::VideoCodec::MotionJPEG);
                m_mediaRecorder.get()->setMediaFormat(formatnew);
                m_mediaRecorder.get()->setQuality(QMediaRecorder::NormalQuality);

            }
        }
    }

//    updateCaptureMode();

    m_camera->start();
    this->record();
}

//void Camera::configureVideoSettings()
//{
//    VideoSettings settingsDialog(m_mediaRecorder.get());
//
//    if (settingsDialog.exec())
//        settingsDialog.applySettings();
//}

void Camera::record()
{
    m_mediaRecorder->record();
//    updateRecordTime();
}

void Camera::stop()
{
    m_mediaRecorder->stop();
}

void Camera::startCamera()
{
    m_camera->start();
}

void Camera::stopCamera()
{
    m_camera->stop();
}

//void Camera::updateCaptureMode()
//{
//    int tabIndex = ui->captureWidget->currentIndex();
//    m_doImageCapture = (tabIndex == 0);
//}

//void Camera::updateCameraActive(bool active)
//{
//    if (active) {
//        ui->actionStartCamera->setEnabled(false);
//        ui->actionStopCamera->setEnabled(true);
//        ui->captureWidget->setEnabled(true);
//        ui->actionVideoSettings->setEnabled(true);
//    } else {
//        ui->actionStartCamera->setEnabled(true);
//        ui->actionStopCamera->setEnabled(false);
//        ui->captureWidget->setEnabled(false);
//        ui->actionVideoSettings->setEnabled(false);
//    }
//}

//void Camera::updateRecorderState(QMediaRecorder::RecorderState state)
//{
//    switch (state) {
//    case QMediaRecorder::StoppedState:
//        ui->recordButton->setEnabled(true);
//        ui->pauseButton->setEnabled(true);
//        ui->stopButton->setEnabled(false);
//        break;
//    case QMediaRecorder::PausedState:
//        ui->recordButton->setEnabled(true);
//        ui->pauseButton->setEnabled(false);
//        ui->stopButton->setEnabled(true);
//        break;
//    case QMediaRecorder::RecordingState:
//        ui->recordButton->setEnabled(false);
//        ui->pauseButton->setEnabled(true);
//        ui->stopButton->setEnabled(true);
//        break;
//    }
//}

void Camera::displayRecorderError()
{
    if (m_mediaRecorder->error() != QMediaRecorder::NoError)
//        QMessageBox::warning(this, tr("Capture Error"), m_mediaRecorder->errorString());
        qDebug() << "Recorder error: " << m_mediaRecorder->errorString();
}

void Camera::displayCameraError()
{
    if (m_camera->error() != QCamera::NoError)
//        QMessageBox::warning(this, tr("Camera Error"), m_camera->errorString());
        qDebug() << "Camera error: " << m_camera->errorString();
}

//void Camera::updateCameraDevice(QAction *action)
//{
//    setCamera(qvariant_cast<QCameraDevice>(action->data()));
//}

//void Camera::displayViewfinder()
//{
//    ui->stackedWidget->setCurrentIndex(0);
//}

//void Camera::displayCapturedImage()
//{
//    ui->stackedWidget->setCurrentIndex(1);
//}

//void Camera::readyForCapture(bool ready)
//{
//}

//void Camera::imageSaved(int id, const QString &fileName)
//{
//    Q_UNUSED(id);
//    ui->statusbar->showMessage(tr("Captured \"%1\"").arg(QDir::toNativeSeparators(fileName)));
//
//    m_isCapturingImage = false;
//    if (m_applicationExiting)
//        close();
//}

//void Camera::closeEvent(QCloseEvent *event)
//{
//    if (m_isCapturingImage) {
//        setEnabled(false);
//        m_applicationExiting = true;
//        event->ignore();
//    } else {
//        event->accept();
//    }
//}

//void Camera::updateCameras()
//{
//    ui->menuDevices->clear();
//    const QList<QCameraDevice> availableCameras = QMediaDevices::videoInputs();
//    for (const QCameraDevice &cameraDevice : availableCameras) {
//        QAction *videoDeviceAction = new QAction(cameraDevice.description(), videoDevicesGroup);
//        videoDeviceAction->setCheckable(true);
//        videoDeviceAction->setData(QVariant::fromValue(cameraDevice));
//        if (cameraDevice == QMediaDevices::defaultVideoInput())
//            videoDeviceAction->setChecked(true);
//
//        ui->menuDevices->addAction(videoDeviceAction);
//    }
//}

//#include "moc_camera.cpp"
