# 🧠 NEURO-GRID Theme for KDE Plasma 6

Um tema cyberpunk completo para **KDE Plasma 6** e **Orion OS**, inspirado em interfaces neurais, circuitos neon e monitores CRT.

![Neuro-Grid Qt6 Application Style Preview](style/preview.png)

## ✨ Características

- **⚡ Estilo de Aplicativos Qt6 Nativo (`Neuro-Grid`)**: Plugin C++ (`QStylePlugin`) que aparece nativamente em **Configurações do Sistema → Estilo do Aplicativo** ao lado de Breeze, Oxygen e Fusion — com cantos chanfrados estilo HUD, radio buttons hexagonais, barras de progresso e sliders em gradiente ciano→violeta→magenta, foco neon e scrollbars minimalistas
- **🎨 Paleta de Cores Neon**: Ciano elétrico (`#00FFFF`) e Magenta (`#FF00FF`) sobre fundo escuro de alto contraste
- **🧩 Pacote de Ícones Nítidos**: Mais de **2.580 ícones** re-renderizados em tamanhos exatos (`16×16`, `22×22`, `32×32`, `48×48`, `128×128`) + SVGs escaláveis, sem borrão de reescala fracionária e com **820+ symlinks** cobrindo KDE Plasma 6 (`org.kde.*`), GNOME (`org.gnome.*`), XFCE (`org.xfce.*`), Flatpak, Qt6 e apps nativos do Orion OS (`orionfiles`, `orion-logo`, `orion-apps-manager`, `start-orion`)
- **📺 Wallpaper 4K CRT**: Grid de perspectiva e scanlines em alta definição
- **🔤 Fonte Nasalization**: Tipografia futurista incluída e instalada automaticamente
- **🌌 Tema Global, Splash Screen, SDDM & Plymouth**: Identidade visual unificada do boot ao desktop

## 📦 Componentes Incluídos

| Diretório | Descrição |
|-----------|-----------|
| `style/` | Estilo de aplicativos Qt6 nativo em C++ (`neurogrid6.so` + `neuro-grid.themerc` + `neurogrid-preview`) |
| `colors/` | Esquema de cores `Neuro-Grid.colors` |
| `plasma/` | Tema do Plasma 6 (`desktoptheme/neuro-grid`) com `metadata.json` nativo |
| `look-and-feel/` | Tema Global e Splash Screen QML (`org.neurogrid.desktop`) |
| `aurorae/` | Decoração de janelas Aurorae com bordas neon |
| `icons/` | Tema de ícones `neuro-grid` (tamanhos exatos `16/22/32/48/128` + `scalable`, fallback `breeze-dark,breeze,Papirus-Dark,hicolor`) |
| `cursors/` | Cursores neon pré-compilados com symlinks Wayland/X11 |
| `konsole/` | Perfil e esquema de cores do terminal Konsole |
| `wallpapers/` | Papel de parede 4K Neuro-Grid |
| `fonts/` | Fonte `NasalizationRg.otf` |
| `sddm/` | Tema de tela de login SDDM |
| `plymouth/` | Tema de boot splash Plymouth |
| `scripts/` | `generate-symlinks.py` para manter aliases de aplicativos (KDE 6, GNOME, XFCE, Flatpak, Orion OS) |

## 🚀 Instalação

```bash
git clone https://github.com/Filliall/neuro-grid-theme.git
cd neuro-grid-theme

# Instala o tema completo + compila e ativa o Estilo de Aplicativos Qt6 Neuro-Grid
./install.sh --with-style
```

### Opções do Instalador

| Comando | Ação |
|---------|------|
| `./install.sh` | Instala para o usuário atual (`~/.local/share`) e aplica o tema |
| `./install.sh --with-style` | Compila e instala o plugin Qt6 `neurogrid6.so` e ativa **Neuro-Grid** em Estilo do Aplicativo |
| `./install.sh --no-apply` | Instala/atualiza os arquivos do tema sem alterar o tema ativo |
| `./install.sh --with-sddm` | Instala para o usuário atual + instala e ativa o tema de login SDDM |
| `./install.sh --with-plymouth` | Instala para o usuário atual + instala o tema de boot Plymouth |
| `sudo ./install.sh --system` | Instala globalmente no sistema (`/usr/share` ou `/opt/kf6/share`), incluindo estilo Qt6, SDDM e Plymouth |

## 🛠️ Manutenção dos Symlinks de Ícones

Para adicionar novos aliases de aplicativos (Flatpak, KDE 6, etc.), edite [`scripts/generate-symlinks.py`](scripts/generate-symlinks.py) e execute:

```bash
python3 scripts/generate-symlinks.py
```

## 🐛 Solução de Problemas

### Ícones não atualizaram imediatamente no Plasma
O `install.sh` já remove o cache antigo e reconstrói os índices automaticamente, mas se precisar forçar manualmente:

```bash
rm -f ~/.cache/icon-cache.kcache
gtk-update-icon-cache -q -t -f ~/.local/share/icons/neuro-grid
kbuildsycoca6 --noincremental
```

Para recarregar o painel e a área de trabalho:
```bash
kquitapp6 plasmashell && kstart6 plasmashell
```

## 📄 Licença

GPL v3 — Sinta-se livre para usar, modificar e distribuir.

## 🙏 Créditos

Criado por **Fabio Lopes** com base no conceito **NEURO-GRID** — Interface Neural Cyberpunk para o **Orion OS** e KDE Plasma 6.
- **Site:** www.quarkapps.com.br
- **Email:** asupernova.2023@gmail.com

---

**⚡ Interface ativada. Bem-vindo à rede.**
