/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "modules/gui/qt/util/redesign_linux_download.hpp"
#include <QFile>
#include <QTemporaryDir>
#include <cassert>
#include <iostream>

using namespace RedesignLinuxDownload;
int main()
{
    QTemporaryDir folder;
    assert(folder.isValid());
    const QByteArray body("test package");
    const QString sha = QString::fromLatin1(QCryptographicHash::hash(body, QCryptographicHash::Sha256).toHex());
    const QString name = QStringLiteral("vlc-redesign-0.9.5-1.x86_64.rpm");
    const QString path = QDir(folder.path()).filePath(name);
    assert(savePackage(folder.path(), name, body + "!", sha) == Result::BadChecksum);
    assert(!QFileInfo::exists(path));
    for (const QString &bad : {QString(), QStringLiteral(".."), QStringLiteral("../escape.rpm"), QStringLiteral("/escape.rpm"), QStringLiteral("a\\b.rpm")})
        assert(savePackage(folder.path(), bad, body, sha) == Result::InvalidName);
    assert(savePackage(folder.path() + QStringLiteral("/missing"), name, body, sha) == Result::WriteFailed);
    assert(savePackage(folder.path(), name, body, sha) == Result::Saved);
    QFile file(path);
    assert(file.open(QIODevice::ReadOnly) && file.readAll() == body);
    assert(!(file.permissions() & (QFileDevice::ExeOwner | QFileDevice::ExeGroup | QFileDevice::ExeOther)));
    assert(savePackage(folder.path(), name, body, sha) == Result::WriteFailed);
    std::cout << "Linux verified package save checks passed\n";
}
