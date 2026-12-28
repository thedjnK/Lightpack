#TEMPLATE = app
TARGET = camera

QT = core
QT += multimedia
#multimediawidgets

HEADERS = \
    camera.h
#    videosettings.h \

SOURCES = \
    main.cpp \
    camera.cpp
#    videosettings.cpp \

#FORMS +=

#} else {
#    FORMS += \
#        camera.ui \
#        videosettings.ui
#}

#target.path = $$[QT_INSTALL_EXAMPLES]/multimedia/camera
INSTALLS += target

#QT += widgets
