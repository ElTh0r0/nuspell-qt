// SPDX-FileCopyrightText: 2011 Volker Götz
// SPDX-FileCopyrightText: 2020-2026 Thorsten Roth
// SPDX-License-Identifier: BSD-2-Clause

#include "./nuspellcheck.h"

#include <QDebug>
#include <QFile>

NuspellCheck::NuspellCheck(nuspell::Dictionary *p_Dict,
                           const QString &sUserDictionary)
    : m_pDict(p_Dict), m_sUserDictionary(sUserDictionary) {
  QFile userDictonaryFile(m_sUserDictionary);
  if (!m_sUserDictionary.isEmpty() && userDictonaryFile.exists()) {
    if (userDictonaryFile.open(QIODevice::ReadOnly)) {
      QTextStream stream(&userDictonaryFile);
      for (QString word = stream.readLine(); !word.isEmpty();
           word = stream.readLine())
        put_word(word);
      userDictonaryFile.close();
    } else {
      qWarning() << "User dictionary in " << m_sUserDictionary
                 << "could not be opened";
    }
  } else {
    qDebug() << "User dictionary not set.";
  }
}

NuspellCheck::~NuspellCheck() {}

auto NuspellCheck::spell(const QString &sWord) -> bool {
  if (!m_UserWordsList.contains(sWord)) {
    return m_pDict->spell(sWord.toStdString());
  }
  return true;
}

auto NuspellCheck::suggest(const QString &sWord) -> QStringList {
  auto sugs = std::vector<std::string>();
  m_pDict->suggest(sWord.toStdString(), sugs);

  QStringList suggestions;
  std::transform(
      sugs.begin(), sugs.end(), std::back_inserter(suggestions),
      [](const std::string &v) { return QString::fromStdString(v); });

  return suggestions;
}

void NuspellCheck::ignoreWord(const QString &sWord) { put_word(sWord); }

void NuspellCheck::put_word(const QString &sWord) { m_UserWordsList << sWord; }

void NuspellCheck::addToUserWordlist(const QString &sWord) {
  put_word(sWord);
  if (!m_sUserDictionary.isEmpty()) {
    QFile userDictonaryFile(m_sUserDictionary);
    if (userDictonaryFile.open(QIODevice::Append)) {
      QTextStream stream(&userDictonaryFile);
      stream << sWord << "\n";
      userDictonaryFile.close();
    } else {
      qWarning() << "User dictionary in " << m_sUserDictionary
                 << "could not be opened for appending a new word";
    }
  } else {
    qDebug() << "User dictionary not set.";
  }
}
