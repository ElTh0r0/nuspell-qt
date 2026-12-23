// SPDX-FileCopyrightText: 2011 Volker Götz
// SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
// SPDX-License-Identifier: BSD-2-Clause

#include <QApplication>

#include "./dialog.h"

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);
  Dialog w;
  w.show();

  return a.exec();
}
