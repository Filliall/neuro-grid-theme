#!/usr/bin/env bash
# NEURO-GRID KDE Plasma 6 Theme Installer (v2.1)
# Compatível com SysVinit/systemd, /usr e /opt/kf6, Wayland e X11.
#
# Uso:
#   ./install.sh                  Instala para o usuário atual e aplica o tema
#   ./install.sh --no-apply       Instala para o usuário atual sem alterar o tema ativo
#   ./install.sh --with-sddm      Instala para o usuário atual + instala/ativa o tema no SDDM
#   ./install.sh --with-plymouth  Instala para o usuário atual + instala o tema Plymouth
#   sudo ./install.sh --system    Instala para todos os usuários do sistema (inclui SDDM e Plymouth)

set -euo pipefail

THEME_NAME="neuro-grid"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

MODE="user"
APPLY=1
WITH_SDDM=0
WITH_PLYMOUTH=0

for arg in "$@"; do
    case "$arg" in
        --system)
            MODE="system"
            APPLY=0
            WITH_SDDM=1
            WITH_PLYMOUTH=1
            ;;
        --no-apply)
            APPLY=0
            ;;
        --with-sddm)
            WITH_SDDM=1
            ;;
        --with-plymouth)
            WITH_PLYMOUTH=1
            ;;
        -h|--help)
            echo "Uso: $0 [--no-apply] [--with-sddm] [--with-plymouth] [--system]"
            exit 0
            ;;
        *)
            echo "ERRO: opção desconhecida: $arg" >&2
            exit 1
            ;;
    esac
done

create_cursor_symlinks() {
    local cdir="$1/cursors"
    [ -d "$cdir" ] || return 0
    ln -sf left_ptr "$cdir/default"
    ln -sf left_ptr "$cdir/arrow"
    ln -sf pointer "$cdir/hand"
    ln -sf pointer "$cdir/hand1"
    ln -sf pointer "$cdir/hand2"
    ln -sf left_ptr "$cdir/openhand"
    ln -sf left_ptr "$cdir/closedhand"
    ln -sf left_ptr "$cdir/grab"
    ln -sf left_ptr "$cdir/grabbing"
    ln -sf left_ptr "$cdir/move"
    ln -sf left_ptr "$cdir/dnd-move"
    ln -sf left_ptr "$cdir/dnd-none"
    ln -sf left_ptr "$cdir/dnd-no-drop"
    ln -sf left_ptr "$cdir/alias"
    ln -sf left_ptr "$cdir/link"
    ln -sf left_ptr "$cdir/copy"
    ln -sf text "$cdir/xterm"
    ln -sf text "$cdir/ibeam"
    ln -sf wait "$cdir/watch"
    ln -sf crosshair "$cdir/cross"
    ln -sf size_all "$cdir/fleur"
}

if [ "$MODE" = "system" ]; then
    if [ "$(id -u)" -ne 0 ]; then
        echo "ERRO: --system exige root (sudo $0 --system)" >&2
        exit 1
    fi
    if [ -d /opt/kf6/share ]; then
        KDE_SHARE="/opt/kf6/share"
    else
        KDE_SHARE="/usr/share"
    fi
    ICON_DIR="/usr/share/icons"
    FONT_DIR="/usr/share/fonts/OTF"
    echo "==> Instalando NEURO-GRID no sistema (KDE: ${KDE_SHARE}, Ícones: ${ICON_DIR})..."
else
    KDE_SHARE="${XDG_DATA_HOME:-$HOME/.local/share}"
    ICON_DIR="${XDG_DATA_HOME:-$HOME/.local/share}/icons"
    FONT_DIR="${XDG_DATA_HOME:-$HOME/.local/share}/fonts"
    echo "==> Instalando NEURO-GRID para o usuário atual (${KDE_SHARE})..."
fi

mkdir -p \
    "${KDE_SHARE}/color-schemes" \
    "${KDE_SHARE}/plasma/desktoptheme" \
    "${KDE_SHARE}/plasma/look-and-feel" \
    "${KDE_SHARE}/aurorae/themes" \
    "${KDE_SHARE}/konsole" \
    "${KDE_SHARE}/wallpapers" \
    "${ICON_DIR}" \
    "${FONT_DIR}"

# 1. Esquema de cores (nome exato Neuro-Grid.colors compatível com Look-and-Feel)
install -Dm644 "${SCRIPT_DIR}/colors/Neuro-Grid.colors" "${KDE_SHARE}/color-schemes/Neuro-Grid.colors"
echo "  [OK] Esquema de cores (Neuro-Grid.colors)"

# 2. Estilo do Plasma (com metadata.json nativo Plasma 6)
rm -rf "${KDE_SHARE}/plasma/desktoptheme/${THEME_NAME}"
cp -a "${SCRIPT_DIR}/plasma/desktoptheme/${THEME_NAME}" "${KDE_SHARE}/plasma/desktoptheme/"
echo "  [OK] Estilo do Plasma 6"

# 3. Decoração de janelas Aurorae
rm -rf "${KDE_SHARE}/aurorae/themes/${THEME_NAME}"
cp -a "${SCRIPT_DIR}/aurorae/${THEME_NAME}" "${KDE_SHARE}/aurorae/themes/"
echo "  [OK] Decoração de janelas (Aurorae)"

# 4. Konsole
cp -a "${SCRIPT_DIR}/konsole/"* "${KDE_SHARE}/konsole/"
echo "  [OK] Perfil e cores do Konsole"

# 5. Wallpaper
rm -rf "${KDE_SHARE}/wallpapers/${THEME_NAME}"
cp -a "${SCRIPT_DIR}/wallpapers/${THEME_NAME}" "${KDE_SHARE}/wallpapers/"
echo "  [OK] Papel de parede"

# 6. Tema Global + Splash Screen
rm -rf "${KDE_SHARE}/plasma/look-and-feel/org.neurogrid.desktop"
cp -a "${SCRIPT_DIR}/look-and-feel/org.neurogrid.desktop" "${KDE_SHARE}/plasma/look-and-feel/"
echo "  [OK] Tema Global e Splash Screen (org.neurogrid.desktop)"

# 7. Tema de ícones + start-orion.svg
rm -rf "${ICON_DIR}/${THEME_NAME}"
cp -a "${SCRIPT_DIR}/icons/${THEME_NAME}" "${ICON_DIR}/"
if [ -f "${SCRIPT_DIR}/start-orion.svg" ]; then
    install -Dm644 "${SCRIPT_DIR}/start-orion.svg" "${ICON_DIR}/${THEME_NAME}/apps/scalable/start-orion.svg"
    install -Dm644 "${SCRIPT_DIR}/start-orion.svg" "${ICON_DIR}/hicolor/scalable/apps/start-orion.svg"
fi
echo "  [OK] Tema de ícones"

# 8. Cursores pré-compilados + symlinks completos Wayland/X11
rm -rf "${ICON_DIR}/${THEME_NAME}-cursors"
cp -a "${SCRIPT_DIR}/cursors/${THEME_NAME}" "${ICON_DIR}/${THEME_NAME}-cursors"
create_cursor_symlinks "${ICON_DIR}/${THEME_NAME}-cursors"
echo "  [OK] Tema de cursores (${THEME_NAME}-cursors)"

# 9. Fonte Nasalization
if [ -f "${SCRIPT_DIR}/fonts/NasalizationRg.otf" ]; then
    install -Dm644 "${SCRIPT_DIR}/fonts/NasalizationRg.otf" "${FONT_DIR}/NasalizationRg.otf"
    command -v fc-cache >/dev/null 2>&1 && fc-cache -f "${FONT_DIR}" 2>/dev/null || true
    echo "  [OK] Fonte Nasalization instalada"
fi

# 10. Tema SDDM (opcional no modo usuário; sempre disponível para escolha no modo --system)
if [ "$WITH_SDDM" -eq 1 ] && [ -d "${SCRIPT_DIR}/sddm/${THEME_NAME}" ]; then
    if [ "$(id -u)" -eq 0 ]; then
        rm -rf "/usr/share/sddm/themes/${THEME_NAME}"
        mkdir -p "/usr/share/sddm/themes"
        cp -a "${SCRIPT_DIR}/sddm/${THEME_NAME}" "/usr/share/sddm/themes/"
        if [ "$MODE" = "user" ]; then
            mkdir -p /etc/sddm.conf.d
            printf '[Theme]\nCurrent=%s\n' "$THEME_NAME" > /etc/sddm.conf.d/20-neuro-grid.conf
        fi
    else
        sudo rm -rf "/usr/share/sddm/themes/${THEME_NAME}"
        sudo mkdir -p "/usr/share/sddm/themes"
        sudo cp -a "${SCRIPT_DIR}/sddm/${THEME_NAME}" "/usr/share/sddm/themes/"
        sudo mkdir -p /etc/sddm.conf.d
        printf '[Theme]\nCurrent=%s\n' "$THEME_NAME" | sudo tee /etc/sddm.conf.d/20-neuro-grid.conf >/dev/null
    fi
    echo "  [OK] Tema de login SDDM instalado em /usr/share/sddm/themes/${THEME_NAME}"
fi

# 11. Tema Plymouth (opcional com --with-plymouth ou --system)
if [ "$WITH_PLYMOUTH" -eq 1 ] && [ -d "${SCRIPT_DIR}/plymouth/${THEME_NAME}" ]; then
    if [ "$(id -u)" -eq 0 ]; then
        rm -rf "/usr/share/plymouth/themes/${THEME_NAME}"
        mkdir -p "/usr/share/plymouth/themes"
        cp -a "${SCRIPT_DIR}/plymouth/${THEME_NAME}" "/usr/share/plymouth/themes/"
    else
        sudo rm -rf "/usr/share/plymouth/themes/${THEME_NAME}"
        sudo mkdir -p "/usr/share/plymouth/themes"
        sudo cp -a "${SCRIPT_DIR}/plymouth/${THEME_NAME}" "/usr/share/plymouth/themes/"
    fi
    echo "  [OK] Tema Plymouth instalado em /usr/share/plymouth/themes/${THEME_NAME}"
fi

# Atualiza caches de ícones e KDE
if command -v gtk-update-icon-cache >/dev/null 2>&1; then
    gtk-update-icon-cache -q -t -f "${ICON_DIR}/${THEME_NAME}" 2>/dev/null || true
    gtk-update-icon-cache -q -t -f "${ICON_DIR}/hicolor" 2>/dev/null || true
fi

if [ "$MODE" = "user" ]; then
    export PATH="/opt/kf6/bin:/usr/bin:/bin:${PATH}"
    # Limpa cache antigo de ícones do KDE para aplicar os ícones nítidos imediatamente
    rm -f "${XDG_CACHE_HOME:-$HOME/.cache}/icon-cache.kcache"
    command -v kbuildsycoca6 >/dev/null 2>&1 && kbuildsycoca6 --noincremental >/dev/null 2>&1 || true

    if [ "$APPLY" -eq 1 ]; then
        echo "==> Aplicando tema NEURO-GRID no KDE Plasma 6..."
        plasma-apply-lookandfeel -a org.neurogrid.desktop 2>/dev/null || true
        plasma-apply-colorscheme Neuro-Grid 2>/dev/null || true
        plasma-apply-desktoptheme "${THEME_NAME}" 2>/dev/null || true
        plasma-apply-cursortheme "${THEME_NAME}-cursors" 2>/dev/null || true
        if command -v kwriteconfig6 >/dev/null 2>&1; then
            kwriteconfig6 --file kdeglobals --group Icons --key Theme "${THEME_NAME}"
            kwriteconfig6 --file kdeglobals --group KDE --key widgetStyle "Breeze"
            kwriteconfig6 --file kcminputrc --group Mouse --key cursorTheme "${THEME_NAME}-cursors"
            kwriteconfig6 --file kwinrc --group org.kde.kdecoration2 --key library "org.kde.kwin.aurorae"
            kwriteconfig6 --file kwinrc --group org.kde.kdecoration2 --key theme "__aurorae__svg__${THEME_NAME}"
            kwriteconfig6 --file ksplashrc --group KSplash --key Theme "org.neurogrid.desktop"
            kwriteconfig6 --file ksplashrc --group KSplash --key Engine "KSplashQML"
            kwriteconfig6 --file konsolerc --group "Desktop Entry" --key "DefaultProfile" "Neuro-Grid.profile"
        fi
        if command -v qdbus6 >/dev/null 2>&1; then
            qdbus6 org.kde.KWin /KWin reconfigure 2>/dev/null || true
        elif command -v dbus-send >/dev/null 2>&1; then
            dbus-send --type=method_call --dest=org.kde.KWin /KWin org.kde.KWin.reconfigure 2>/dev/null || true
        fi
    fi
fi

echo "==> NEURO-GRID instalado com sucesso!"
