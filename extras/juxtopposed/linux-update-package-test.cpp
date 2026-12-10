/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "modules/gui/qt/util/redesign_linux_package.hpp"
#include <cassert>
#include <iostream>

using namespace RedesignLinuxPackage;
int main()
{
    assert(assetName(Format::Rpm, "0.9.5", false) == "vlc-redesign-0.9.5-1.x86_64.rpm");
    assert(assetName(Format::Rpm, "0.9.5", true, true) == "vlc-redesign-livetv-0.9.5-1.aarch64.rpm");
    assert(assetName(Format::Deb, "0.9.5", true) == "vlc-redesign_0.9.5_arm64.deb");
    assert(assetName(Format::Deb, "0.9.5", false, true) == "vlc-redesign-livetv_0.9.5_amd64.deb");
    assert(assetName(Format::AppImage, "0.9.5", false) == "vlc-redesign-0.9.5-x86_64.AppImage");
    assert(assetName(Format::Flatpak, "0.9.5", true) == "vlc-redesign-0.9.5-aarch64.flatpak");
    assert(assetName(Format::Portable, "0.9.5", true) == "vlc-redesign-0.9.5-linux-aarch64.tar.xz");
    assert(assetName(Format::Unknown, "0.9.5", false).empty());
    assert(assetName(Format::AppImage, "0.9.5", false, true).empty());
    for (const char *bad : {"", "../0.9.5", "0.9.5/", "0..5", "0.9.5.", "0.9", "0.9.5-rc1"})
        assert(assetName(Format::Rpm, bad, false).empty());
    std::cout << "Linux package name checks passed\n";
}
