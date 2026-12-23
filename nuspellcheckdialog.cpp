// SPDX-FileCopyrightText: 2011 Volker Götz
// SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
// SPDX-License-Identifier: BSD-2-Clause

#include "./nuspellcheckdialog.h"

#include "./nuspellcheck.h"
#include "ui_nuspellcheckdialog.h"

NuspellCheckDialog::NuspellCheckDialog(NuspellCheck *pSpellChecker,
                                       QWidget *pParent)
    : QDialog(pParent), ui(new Ui::NuspellCheckDialog) {
  ui->setupUi(this);
  m_pSpellChecker = pSpellChecker;

  connect(ui->listWidget, &QListWidget::currentTextChanged, ui->ledtReplaceWith,
          &QLineEdit::setText);

  connect(ui->btnAddToDict, &QPushButton::clicked, this,
          &NuspellCheckDialog::addToDict);
  connect(ui->btnReplaceOnce, &QPushButton::clicked, this,
          &NuspellCheckDialog::replaceOnce);
  connect(ui->btnReplaceAll, &QPushButton::clicked, this,
          &NuspellCheckDialog::replaceAll);
  connect(ui->btnIgnoreOnce, &QPushButton::clicked, this,
          &NuspellCheckDialog::ignoreOnce);
  connect(ui->btnIgnoreAll, &QPushButton::clicked, this,
          &NuspellCheckDialog::ignoreAll);
  connect(ui->btnCancel, &QPushButton::clicked, this,
          &NuspellCheckDialog::reject);
}

NuspellCheckDialog::~NuspellCheckDialog() { delete ui; }

NuspellCheckDialog::SpellCheckAction NuspellCheckDialog::checkWord(
    const QString &sWord) {
  m_sUnkownWord = sWord;
  ui->lblUnknownWord->setText(QStringLiteral("<b>%1</b>").arg(m_sUnkownWord));

  ui->ledtReplaceWith->clear();

  QStringList suggestions = m_pSpellChecker->suggest(sWord);
  ui->listWidget->clear();
  ui->listWidget->addItems(suggestions);

  if (suggestions.count() > 0)
    ui->listWidget->setCurrentRow(0, QItemSelectionModel::Select);

  m_ReturnCode = AbortCheck;
  QDialog::exec();
  return m_ReturnCode;
}

QString NuspellCheckDialog::replacement() const {
  return ui->ledtReplaceWith->text();
}

void NuspellCheckDialog::ignoreOnce() {
  m_ReturnCode = IgnoreOnce;
  accept();
}

void NuspellCheckDialog::ignoreAll() {
  m_pSpellChecker->ignoreWord(m_sUnkownWord);
  m_ReturnCode = IgnoreAll;
  accept();
}

void NuspellCheckDialog::replaceOnce() {
  m_ReturnCode = ReplaceOnce;
  accept();
}

void NuspellCheckDialog::replaceAll() {
  m_ReturnCode = ReplaceAll;
  accept();
}

void NuspellCheckDialog::addToDict() {
  m_pSpellChecker->addToUserWordlist(m_sUnkownWord);
  m_ReturnCode = AddToDict;
  accept();
}
