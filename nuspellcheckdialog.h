// SPDX-FileCopyrightText: 2011 Volker Götz
// SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
// SPDX-License-Identifier: BSD-2-Clause

#ifndef NUSPELLCHECKDIALOG_H
#define NUSPELLCHECKDIALOG_H

#include <QDialog>

class NuspellCheck;

namespace Ui {
class NuspellCheckDialog;
}

class NuspellCheckDialog : public QDialog {
  Q_OBJECT

 public:
  enum SpellCheckAction {
    AbortCheck,
    IgnoreOnce,
    IgnoreAll,
    ReplaceOnce,
    ReplaceAll,
    AddToDict
  };

  explicit NuspellCheckDialog(NuspellCheck *pSpellChecker,
                              QWidget *pParent = 0);
  ~NuspellCheckDialog();

  auto replacement() const -> QString;

 public slots:
  NuspellCheckDialog::SpellCheckAction checkWord(const QString &sWord);

 protected slots:
  void ignoreOnce();
  void ignoreAll();
  void replaceOnce();
  void replaceAll();
  void addToDict();

 private:
  Ui::NuspellCheckDialog *ui;
  NuspellCheck *m_pSpellChecker;
  QString m_sUnkownWord;
  SpellCheckAction m_ReturnCode;
};

#endif  // NUSPELLCHECKDIALOG_H
