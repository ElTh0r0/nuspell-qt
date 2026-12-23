# SPDX-FileCopyrightText: 2011 Volker Götz
# SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
# SPDX-License-Identifier: BSD-2-Clause

TEMPLATE   = app

TARGET     = nuspellchecker-qt

QT        += core gui widgets
CONFIG    += c++17
DEFINES   += QT_NO_FOREACH

CONFIG(debug, debug|release) {
  CONFIG  += warn_on
  DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060c00
}

SOURCES   += main.cpp \
             dialog.cpp \
             nuspellcheck.cpp \
             nuspellcheckdialog.cpp

HEADERS   += dialog.h \
             nuspellcheck.h \
             nuspellcheckdialog.h

FORMS     += dialog.ui \
             nuspellcheckdialog.ui

unix {
   LIBS   += -lnuspell -licuuc -licudata
}

win32 {
   INCLUDEPATH += C:/path/to/nuspell/include
   LIBS += C:/path/to/nuspell/nuspell.lib
}
