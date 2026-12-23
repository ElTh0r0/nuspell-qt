// SPDX-FileCopyrightText: 2011 Volker Götz
// SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
// SPDX-License-Identifier: BSD-2-Clause

#ifndef NUSPELLCHECK_H
#define NUSPELLCHECK_H

#include <QString>
#include <QStringList>
#include <nuspell/dictionary.hxx>

class NuspellCheck {
 public:
  NuspellCheck(nuspell::Dictionary *p_Dict, const QString &sUserDictionary);
  ~NuspellCheck();

  auto spell(const QString &sWord) -> bool;
  auto suggest(const QString &sWord) -> QStringList;
  void ignoreWord(const QString &sWord);
  void addToUserWordlist(const QString &sWord);

 private:
  void put_word(const QString &sWord);
  nuspell::Dictionary *m_pDict;
  QString m_sUserDictionary;
  QStringList m_UserWordsList;
};

#endif  // NUSPELLCHECK_H
