/* SPDX-License-Identifier: GPL-2.0-or-later */
#pragma once

#include <QByteArray>
#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>
#include <QString>

namespace RedesignLinuxDownload {
enum class Result { Saved, InvalidName, BadChecksum, WriteFailed };

// Called only with a filename selected for the installed package, and a
// checksum from the release's verified manifest. The caller owns the private
// directory and removes the entire batch unless every file is saved.
inline Result savePackage(const QString &folder, const QString &name,
                          const QByteArray &body, const QString &expectedSha)
{
    if (name.isEmpty() || name == QLatin1String(".") || name == QLatin1String("..")
        || QFileInfo(name).fileName() != name || name.contains(QLatin1Char('\\')))
        return Result::InvalidName;
    if (QString::fromLatin1(QCryptographicHash::hash(body, QCryptographicHash::Sha256).toHex()) != expectedSha)
        return Result::BadChecksum;
    if (folder.isEmpty() || !QFileInfo(folder).isDir())
        return Result::WriteFailed;
    const QString path = QDir(folder).filePath(name);
    if (QFileInfo::exists(path) || QFileInfo(path).isSymLink())
        return Result::WriteFailed;
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)
        || !file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner)
        || file.write(body) != body.size() || !file.commit())
        return Result::WriteFailed;
    return Result::Saved;
}
}
