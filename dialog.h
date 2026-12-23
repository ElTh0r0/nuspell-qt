// SPDX-FileCopyrightText: 2011 Volker Götz
// SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
// SPDX-License-Identifier: BSD-2-Clause

#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

namespace Ui {
class Dialog;
}

class Dialog : public QDialog {
  Q_OBJECT

 public:
  explicit Dialog(QWidget *pParent = 0);
  ~Dialog();

 protected slots:
  void checkSpelling();

 private:
  void replaceAll(int nPos, const QString &sOld, const QString &sNew);
  Ui::Dialog *ui;
};

#endif  // DIALOG_H
