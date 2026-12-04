#!/usr/bin/env python3
"""
Generate clean relative symlinks across all sizes of the Neuro-Grid icon theme.
Covers KDE Plasma 6 (org.kde.*), GNOME (org.gnome.*), XFCE (org.xfce.*),
Flatpak reverse-DNS IDs, Qt6 tools, Orion OS apps, and common Linux aliases.

Usage:
    python3 scripts/generate-symlinks.py
"""

from pathlib import Path
import os
import sys

REPO_ROOT = Path(__file__).resolve().parent.parent
ICON_ROOT = REPO_ROOT / "icons" / "neuro-grid"
PNG_SIZES = ("16", "22", "32", "48", "128")

# Mapping: category -> { alias_name: target_name }
# Only creates a symlink when target exists and alias does not already exist as a regular file.
SYMLINKS: dict[str, dict[str, str]] = {
    "apps": {
        # --- Orion OS ---
        "distributor-logo-orion": "orion-logo",
        "start-here-orion": "orion-logo",
        "orion-dash": "orion-logo",

        # --- KDE Plasma 6 / KDE Apps ---
        "dolphin": "system-file-manager",
        "org.kde.dolphin": "system-file-manager",
        "konsole": "utilities-terminal",
        "org.kde.konsole": "utilities-terminal",
        "org.kde.systemsettings": "systemsettings",
        "system-settings": "systemsettings",
        "org.kde.kate": "kate",
        "org.kde.kcalc": "kcalc",
        "org.kde.spectacle": "spectacle",
        "org.kde.discover": "plasmadiscover",
        "org.kde.plasma-systemmonitor": "utilities-system-monitor",
        "org.kde.kinfocenter": "applications-system",
        "org.kde.kmenuedit": "kmenuedit",
        "org.kde.kwalletmanager": "kwalletmanager",
        "org.kde.krita": "krita",
        "org.kde.dragonplayer": "dragonplayer",
        "org.kde.kmail2": "kmail",
        "org.kde.kontact": "kmail",
        "org.kde.plasmashell": "plasmashell",
        "org.kde.khelpcenter": "system-help",
        "org.kde.ksystemlog": "utilities-log-viewer",
        "org.kde.partitionmanager": "disk-utility",

        # --- Flatpak / Cross-desktop reverse-DNS & aliases ---
        "org.mozilla.firefox": "firefox",
        "firefox-esr": "firefox",
        "com.visualstudio.code": "code",
        "visual-studio-code": "code",
        "vscode": "code",
        "code-oss": "code",
        "com.obsproject.Studio": "obs",
        "obs-studio": "obs",
        "com.valvesoftware.Steam": "steam",
        "steam-native": "steam",
        "com.discordapp.Discord": "discord",
        "org.videolan.VLC": "vlc",
        "org.telegram.desktop": "telegram",
        "telegram-desktop": "telegram",
        "org.gimp.GIMP": "gimp",
        "org.chromium.Chromium": "chromium",
        "chromium-browser": "chromium",
        "com.google.Chrome": "google-chrome",
        "google-chrome-stable": "google-chrome",
        "brave-browser": "brave",
        "com.brave.Browser": "brave",
        "com.opera.Opera": "opera",
        "com.spotify.Client": "spotify-client",
        "spotify": "spotify-client",
        "org.blender.Blender": "blender",
        "org.inkscape.Inkscape": "inkscape",
        "org.audacityteam.Audacity": "audacity",
        "org.mozilla.Thunderbird": "thunderbird",
        "com.transmissionbt.Transmission": "transmission",
        "net.lutris.Lutris": "lutris",
        "org.wireshark.Wireshark": "wireshark",
        "org.darktable.Darktable": "darktable",
        "org.filezillaproject.Filezilla": "filezilla",
        "com.calibre_ebook.calibre": "calibre-viewer",
        "org.libretro.RetroArch": "retroarch",
        "org.DolphinEmu.dolphin-emu": "dolphin-emu",
        "org.ppsspp.PPSSPP": "ppsspp-qt",
        "org.virtualbox.VirtualBox": "virtualbox",
        "net.scribus.Scribus": "scribus",
        "Alacritty": "Alacritty-backup",
        "alacritty": "Alacritty-backup",
        "com.kagi.Orion.native": "internet-web-browser",

        # --- LibreOffice ---
        "libreoffice-startcenter": "libreoffice-main",
        "org.libreoffice.LibreOffice.startcenter": "libreoffice-main",
        "org.libreoffice.LibreOffice.writer": "libreoffice-writer",
        "org.libreoffice.LibreOffice.calc": "libreoffice-calc",
        "org.libreoffice.LibreOffice.impress": "libreoffice-impress",
        "org.libreoffice.LibreOffice.draw": "libreoffice-draw",
        "org.libreoffice.LibreOffice.math": "libreoffice-math",
        "org.libreoffice.LibreOffice.base": "libreoffice-base",

        # --- GNOME reverse-DNS ---
        "org.gnome.Calculator": "accessories-calculator",
        "org.gnome.Connections": "vncviewer",
        "org.gnome.DiskUtility": "disk-utility",
        "org.gnome.Evince": "accessories-document-viewer",
        "org.gnome.FileRoller": "utilities-file-archiver",
        "org.gnome.Maps": "gnome-maps",
        "org.gnome.Nautilus": "system-file-manager",
        "org.gnome.PowerStats": "gnome-power-statistics",
        "org.gnome.Screenshot": "accessories-screenshot",
        "org.gnome.Settings": "systemsettings",
        "org.gnome.Snapshot": "accessories-camera",
        "org.gnome.SystemMonitor": "utilities-system-monitor",
        "org.gnome.Terminal": "utilities-terminal",
        "org.gnome.Weather": "gnome-weather",
        "org.gnome.Yelp": "system-help",
        "org.gnome.baobab": "baobab",
        "org.gnome.eog": "accessories-image-viewer",
        "org.gnome.seahorse.Application": "preferences-system-privacy",
        "org.gnome.tweaks": "gnome-tweak-tool",
        "org.gnome.gedit": "gedit",
        "org.gnome.TextEditor": "accessories-text-editor",
        "ca.desrt.dconf-editor": "dconf-editor",
        "gnome-color-manager": "preferences-color",
        "gnome-balsa2": "internet-mail",
        "org.gtk.Demo4": "preferences-gtk-config",
        "org.gtk.PrintEditor4": "preferences-gtk-config",
        "org.gtk.WidgetFactory4": "preferences-gtk-config",
        "org.gtk.gtk4.NodeEditor": "preferences-gtk-config",

        # --- XFCE reverse-DNS ---
        "org.xfce.ScreenSaver": "preferences-system-splash",
        "org.xfce.about": "desktop-environment-xfce",
        "org.xfce.appfinder": "preferences-system-search",
        "org.xfce.filemanager": "system-file-manager",
        "org.xfce.mailreader": "internet-mail",
        "org.xfce.mousepad": "accessories-text-editor",
        "org.xfce.notification": "preferences-system-notifications-alt-symbolic",
        "org.xfce.panel": "desktop-environment-xfce",
        "org.xfce.parole": "multimedia-video-player",
        "org.xfce.powermanager": "preferences-system-power",
        "org.xfce.ristretto": "accessories-image-viewer",
        "org.xfce.session": "xfce4-session",
        "org.xfce.settings.accessibility": "preferences-system",
        "org.xfce.settings.appearance": "preferences-desktop-plasma-theme",
        "org.xfce.settings.color": "preferences-color",
        "org.xfce.settings.default-applications": "preferences-desktop-filetype-association",
        "org.xfce.settings.display": "preferences-system-devices",
        "org.xfce.settings.editor": "dconf-editor",
        "org.xfce.settings.keyboard": "preferences-desktop-keyboard",
        "org.xfce.settings.manager": "systemsettings",
        "org.xfce.settings.mouse": "input-mouse",
        "org.xfce.terminal": "utilities-terminal",
        "org.xfce.terminalemulator": "utilities-terminal",
        "org.xfce.thunar": "system-file-manager",
        "org.xfce.volman": "preferences-system-disks",
        "org.xfce.webbrowser": "internet-web-browser",
        "org.xfce.workspaces": "preferences-system-windows-move",
        "org.xfce.xfdesktop": "desktop-environment-xfce",
        "org.xfce.xfwm4": "desktop-environment-xfce",
        "org.xfce.xfwm4-tweaks": "utilities-tweak-tool",
        "xfsm-logout": "system-log-out",
        "stock_xfburn": "disk-burner",

        # --- System / Hardware / CLI / Dev Utilities ---
        "nvidia-settings": "nvidia",
        "gvim": "vim",
        "neovim": "nvim",
        "htop": "utilities-system-monitor",
        "btop": "utilities-system-monitor",
        "bauh": "system-software-install",
        "brasero": "disk-burner",
        "gcdmaster": "disk-burner",
        "xarchiver": "utilities-file-archiver",
        "xscreensaver": "preferences-system-splash",
        "xine": "multimedia-video-player",
        "pnmixer": "multimedia-volume-control",
        "hwmixvolume": "multimedia-volume-control",
        "ibus-setup": "ibus",
        "preferences-system-network": "network-manager",
        "highlight": "accessories-text-editor",
        "hwloc": "utilities-system-monitor",
        "xterm-color_48x48": "utilities-terminal",
        "xterm": "utilities-terminal",
        "uxterm": "utilities-terminal",
        "xfe": "system-file-manager",
        "xfi": "accessories-image-viewer",
        "xfp": "system-software-install",
        "xfw": "accessories-text-editor",
        "assistant-qt6": "qtassistant",
        "designer-qt6": "qtdesigner",
        "linguist-qt6": "qtlinguist",
        "qdbusviewer-qt6": "qt",
    },
    "places": {
        "folder-download": "folder-downloads",
    },
}


def main() -> int:
    created = 0
    skipped_missing_target = []

    for cat, mapping in SYMLINKS.items():
        for alias, target in mapping.items():
            # PNG sizes
            for sz in PNG_SIZES:
                d = ICON_ROOT / cat / sz
                target_file = d / f"{target}.png"
                alias_file = d / f"{alias}.png"
                if not target_file.exists():
                    if sz == "128":
                        skipped_missing_target.append(f"{cat}/{alias} -> {target}")
                    continue
                if alias_file.exists() and not alias_file.is_symlink():
                    continue
                if alias_file.is_symlink():
                    alias_file.unlink()
                os.symlink(f"{target}.png", alias_file)
                created += 1

            # Scalable SVG (when target has an SVG)
            sd = ICON_ROOT / cat / "scalable"
            target_svg = sd / f"{target}.svg"
            alias_svg = sd / f"{alias}.svg"
            if target_svg.exists():
                if not (alias_svg.exists() and not alias_svg.is_symlink()):
                    if alias_svg.is_symlink():
                        alias_svg.unlink()
                    os.symlink(f"{target}.svg", alias_svg)
                    created += 1

    print(f"Created/updated {created} relative symlinks.")
    if skipped_missing_target:
        print(f"WARNING: {len(skipped_missing_target)} missing targets:")
        for item in skipped_missing_target:
            print(f"  - {item}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
