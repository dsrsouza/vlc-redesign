/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef REDESIGN_LINUX_PACKAGE_HPP
#define REDESIGN_LINUX_PACKAGE_HPP

#include <string>

namespace RedesignLinuxPackage {
enum class Format { Unknown, AppImage, Deb, Rpm, Flatpak, Portable };

inline bool releaseVersion(const std::string &version)
{
    unsigned dots = 0;
    bool digit = false;
    for (char c : version) {
        if (c >= '0' && c <= '9')
            digit = true;
        else if (c == '.' && digit) {
            ++dots;
            digit = false;
        } else
            return false;
    }
    return digit && dots == 2;
}

inline std::string assetName(Format format, const std::string &version, bool arm64, bool liveTv = false)
{
    if (!releaseVersion(version))
        return {};
    const std::string arch = arm64 ? "aarch64" : "x86_64";
    const std::string base = liveTv ? "vlc-redesign-livetv" : "vlc-redesign";
    switch (format) {
    case Format::Deb:
        return base + "_" + version + "_" + (arm64 ? "arm64" : "amd64") + ".deb";
    case Format::Rpm:
        return base + "-" + version + "-1." + arch + ".rpm";
    case Format::AppImage:
        return liveTv ? std::string() : base + "-" + version + "-" + arch + ".AppImage";
    case Format::Flatpak:
        return liveTv ? std::string() : base + "-" + version + "-" + arch + ".flatpak";
    case Format::Portable:
        return liveTv ? std::string() : base + "-" + version + "-linux-" + arch + ".tar.xz";
    default:
        return {};
    }
}
}
#endif
