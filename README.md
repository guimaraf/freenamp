# Freenamp

> **YouTube Retro Audio Player** — A lightweight, modern C++20 desktop music player with the authentic look, feel, and modular docking mechanics of classic Winamp, powered by `libmpv` and `yt-dlp`.

[![Build and Release](https://github.com/guimaraf/freenamp/actions/workflows/build.yml/badge.svg)](https://github.com/guimaraf/freenamp/actions/workflows/build.yml)
[![Latest Release](https://img.shields.io/github/v/release/guimaraf/freenamp)](https://github.com/guimaraf/freenamp/releases/latest)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

![Freenamp](assets/frenamp.png)

> [!NOTE]
> ### ⚖️ Legal Disclaimer / Isenção de Responsabilidade
> 
> **English**: Freenamp is an open-source educational and research project created to explore modular retro GUI design, digital signal processing (DSP) equalization, and media playback interoperability using C++20, SDL2, and `libmpv`. Freenamp **does not** host, archive, cache, or distribute any copyrighted audio, video, or media files. All playback and stream resolution are performed strictly on the client side at the explicit request of the end user via `yt-dlp`. Users are solely responsible for complying with applicable local copyright laws and third-party terms of service.
> 
> **Português**: O Freenamp é um projeto de código aberto desenvolvido estritamente para fins educacionais e de pesquisa técnica em interface gráfica retrô modular, processamento de sinal digital (DSP) e interoperabilidade multimídia em C++20, SDL2 e `libmpv`. O Freenamp **não** hospeda, armazena, distribui nem mantém em cache nenhum arquivo de áudio, vídeo ou conteúdo protegido por direitos autorais. Toda reprodução e resolução de streams ocorrem exclusivamente no lado do cliente por solicitação direta do usuário final através do `yt-dlp`. O usuário é o único responsável por assegurar a conformidade de seu uso com as leis de direitos autorais e os termos de serviço aplicáveis em sua jurisdição.

### 🚀 Download (v1.1.21)

| Platform | Package | Description |
| :--- | :--- | :--- |
| **Linux (x86_64)** | [freenamp-linux-x86_64.tar.gz](https://github.com/guimaraf/freenamp/releases/download/v1.1.21/freenamp-linux-x86_64.tar.gz) | 100% portable bundle with bundled libraries & `iniciar_freenamp.sh` launcher |
| **Linux (x86_64)** | [Freenamp-x86_64.AppImage](https://github.com/guimaraf/freenamp/releases/download/v1.1.21/Freenamp-x86_64.AppImage) | Standalone single-file AppImage executable |
| **Windows (x64)** | [freenamp-windows-x64.zip](https://github.com/guimaraf/freenamp/releases/download/v1.1.21/freenamp-windows-x64.zip) | Standalone portable bundle with isolated DLLs in `core/` |
| **Checksums** | [SHA256SUMS.txt](https://github.com/guimaraf/freenamp/releases/download/v1.1.21/SHA256SUMS.txt) | Cryptographic verification |

---

## English

### Overview

**Freenamp** combines the iconic retro aesthetics of classic media players with direct, high-performance streaming from YouTube. It runs entirely natively with low CPU and memory footprints, bypassing the bloat of web browsers and Electron apps.

### Key Features

- **Modular Retro Interface**:
  - **Main Unit**: Classic green LED digital clock (click to toggle between elapsed and remaining countdown `-MM:SS` time), track number, scrolling marquee title with full Latin/UTF-8 accented character support, volume/pan faders, and playback transport controls.
  - **Info Unit**: Real-time stream technical metrics (`160 kbps`, `48.0 kHz`, `STEREO`, `Opus Audio`) and segmented LED loading progress indicators.
  - **10-Band Equalizer**: Interactive sliders with preamp gain adjustment and 10 frequency bands (60 Hz to 16 kHz).
  - **Scalable Playlist**: Freely resizable via the bottom-right drag grip (`///`), multi-track selection (<kbd>Shift</kbd>/<kbd>Ctrl</kbd>+Click, <kbd>Ctrl+A</kbd>), drag-and-drop track reordering with visual insertion indicator, batch removal, and clean UTF-8 metadata display with total duration and track count.
- **Global Multimedia Keys in Background**: Full playback control (Play/Pause, Next, Prev, Stop) even when minimized or unfocused via Win32 `RegisterHotKey` on Windows and MPRIS v2 D-Bus on Linux.
- **Native Windows Volume Mixer Integration & OSD Protection**: Registers the audio session cleanly as `"Freenamp"` in the Windows Volume Mixer (WASAPI) and natively blocks RivaTuner Statistics Server (RTSS / MSI Afterburner) hardware monitoring overlays from injecting into the player UI.
- **Magnetic Window Docking**: Subwindows magnetically attract and snap together or to screen borders. Moving the main unit moves docked child windows together.
- **YouTube Playlists & Mixes**: Seamlessly resolves single videos, full playlists, and YouTube radio mixes up to 50 tracks.
- **Smart Token & CDN Expiration Renewal**: Automatically parses YouTube CDN expiration tokens (`expire=<timestamp>`). Expired streams are re-resolved transparently on-demand without user intervention.
- **Portable updates (Windows x64)**: Open **U** or press **F12** to check for updates. Choose **Sim** (Yes) once to install the available Freenamp, yt-dlp and Deno updates. Freenamp restarts automatically when the application itself is updated. For an extractor-only update, the prompt shows the installed Freenamp version. Each portable copy keeps its own session.
- **Full Session & Geometry Persistence**: Automatically persists volume, balance, shuffle, repeat, countdown clock mode, selected track, internal window positions (`x`, `y`), playlist size (`w`, `h`), and visibility states in `cache/settings.json`.
- **Stand-Alone Portable Package**: Packaged with internal DLLs isolated in a `core/` directory and standalone native Windows executable.

### Keyboard & Mouse Shortcuts

| Shortcut | Description |
| :--- | :--- |
| <kbd>Media Play/Pause</kbd> | Toggle Play / Pause (Global / Minimized) |
| <kbd>Media Next</kbd> | Next track (Global / Minimized) |
| <kbd>Media Prev</kbd> | Previous track (Global / Minimized) |
| <kbd>Media Stop</kbd> | Stop playback (Global / Minimized) |
| <kbd>Click on LED Clock</kbd> | Toggle between elapsed (`MM:SS`) and remaining (`-MM:SS`) time |
| <kbd>Space</kbd> | Toggle Play / Pause |
| <kbd>X</kbd> | Play (if multiple tracks selected, plays the first selected) |
| <kbd>C</kbd> | Pause |
| <kbd>V</kbd> | Stop |
| <kbd>Z</kbd> | Previous track |
| <kbd>B</kbd> | Next track |
| <kbd>Left Arrow</kbd> | Seek backward 5 seconds |
| <kbd>Right Arrow</kbd> | Seek forward 5 seconds |
| <kbd>Up Arrow</kbd> | Volume up (+5%) |
| <kbd>Down Arrow</kbd> | Volume down (-5%) |
| <kbd>L</kbd> or <kbd>Ctrl</kbd> + <kbd>V</kbd> or <kbd>Ctrl</kbd> + <kbd>O</kbd> | Open "Add YouTube URL" modal |
| <kbd>Ctrl</kbd> + <kbd>A</kbd> | Select all tracks in playlist |
| <kbd>Shift</kbd> / <kbd>Ctrl</kbd> + <kbd>Click</kbd> | Multi-select tracks in playlist (range or individual) |
| <kbd>Delete</kbd> | Remove selected track(s) from playlist |
| <kbd>Mouse Wheel</kbd> | Scroll tracklist up / down |
| <kbd>Enter</kbd> *(in dialog)* | Add URL and close modal |
| <kbd>Esc</kbd> *(in dialog)* | Cancel and close modal |

### Usage Guide

1. **Running the Player**:
   - Double-click `freenamp.exe`.
   - Optionally, pass a YouTube video or playlist link via command line:
     ```bash
     freenamp.exe "https://www.youtube.com/watch?v=VIDEO_ID"
     ```
2. **Adding Music**:
   - Click the **`+ URL`** button on the playlist toolbar, or press <kbd>L</kbd> / <kbd>Ctrl+V</kbd>.
   - If a valid YouTube URL is already in your Windows clipboard, Freenamp automatically pastes it into the field.
   - Click **`ADICIONAR`** or press <kbd>Enter</kbd>.
3. **Managing the Playlist**:
   - **Play**: Double-click any track or select it and press <kbd>X</kbd> (with multi-selection, pressing Play starts the first selected track).
   - **Multi-Select**: Hold <kbd>Shift</kbd> + Click to select a range, <kbd>Ctrl</kbd> + Click to toggle individual tracks, or press <kbd>Ctrl+A</kbd> to select all.
   - **Reorder**: Drag and drop selected track(s) directly with the mouse (guided by the yellow insertion line), or click **`^`** (Move Up) / **`v`** (Move Down).
   - **Delete Track(s)**: Select one or more tracks and press <kbd>Delete</kbd> or click **`- REM`**.
   - **Clear All**: Click **`CLEAR`** to empty the playlist and purge temporary playback caches.
4. **Resizing & Arranging**:
   - Drag any window by its title bar. Windows snap magnetically to each other.
   - Resize the playlist by dragging the **`///`** grip in the bottom-right corner.
   - Window positions and playlist dimensions are preserved automatically on exit.

---

## Português do Brasil

### Visão Geral

O **Freenamp** une a estética icônica retrô dos reprodutores de mídia clássicos (como o lendário Winamp) à praticidade de reproduzir áudios diretamente do YouTube. Desenvolvido nativamente em C++20 com `libmpv` e `SDL2`, o player é ultrarrápido, consome pouca memória e elimina o peso de navegadores ou aplicações baseadas em Electron.

### Recursos Principais

- **Interface Retrô Modular**:
  - **Quadro Principal**: Relógio digital em LED verde (clique no tempo para alternar entre modo normal `MM:SS` e regressivo `-MM:SS`), número da faixa, letreiro deslizante com suporte completo a acentuação e caracteres latinos UTF-8, sliders de volume/pan e botões clássicos de transporte.
  - **Quadro Info**: Exibição técnica das características do áudio (`160 kbps`, `48.0 kHz`, `STEREO`, `Opus Audio`) e barra segmentada de progresso em LED durante o carregamento de URLs.
  - **Equalizador de 10 Bandas**: Sliders verticais independentes de 60 Hz a 16 kHz com controle de ganho pré-amplificador (Preamp) e botão Flat.
  - **Playlist Escalonável**: Redimensionamento livre pelo canto inferior direito (`///`), seleção múltipla de faixas (<kbd>Shift</kbd>/<kbd>Ctrl</kbd>+Clique, <kbd>Ctrl+A</kbd>), reordenação por arrastar e soltar (drag-and-drop) com linha guia amarela ou botões (`^`/`v`), exclusão em lote e suporte a caracteres acentuados UTF-8.
- **Teclas Multimídia Globais em Segundo Plano**: Controle total de reprodução (Play/Pause, Próxima, Anterior, Stop) com a janela minimizada ou em segundo plano via `RegisterHotKey` no Windows e MPRIS v2 D-Bus no Linux.
- **Assinatura Nativa no Mixer do Windows e Bloqueio de OSD**: Identifica-se limpa e exclusivamente como `"Freenamp"` no Mixer de Volume do Windows (WASAPI) e bloqueia nativamente a injeção de overlays de monitoramento de jogos (RivaTuner Statistics Server / MSI Afterburner).
- **Acoplamento Magnético (Window Docking)**: As janelas internas se atraem e se encaixam magneticamente entre si e nas bordas do aplicativo. Ao mover o painel principal, as janelas acopladas movem-se juntas.
- **Playlists e Mixes do YouTube**: Suporte completo a links de vídeos únicos, playlists convencionais e mixes automáticos gerados pelo YouTube (até 50 faixas).
- **Renovação Automática de Links Expirados**: Analisa o parâmetro criptográfico `expire=` da CDN do Google. Se o link expirar de um dia para o outro, o Freenamp renova o stream em segundo plano automaticamente ao dar Play, sem exigir recarregamentos manuais.
- **Atualizações na pasta portátil (Windows x64)**: Clique em **U** ou pressione **F12** para verificar atualizações. Escolha **Sim** uma vez para instalar as atualizações disponíveis do Freenamp, yt-dlp e Deno. Quando o aplicativo é atualizado, ele reinicia automaticamente e preserva a sessão. Se houver atualização apenas para o resolvedor, a confirmação mostra a versão instalada do Freenamp.
- **Persistência Total de Sessão e Geometria**: Salva e restaura volume, balanço, modo shuffle, repeat, modo regressivo do relógio, faixa selecionada, posições (`x`, `y`), tamanho da playlist (`w`, `h`) e estados de visibilidade em `cache/settings.json`.
- **Distribuição Portátil Standalone**: DLLs organizadas na pasta interna `core/` e executável Windows nativo com ícone em alta definição embutido.

### Atalhos de Teclado e Mouse

| Atalho | Ação |
| :--- | :--- |
| <kbd>Teclas Multimídia</kbd> | Play/Pause, Próxima, Anterior e Parar globais (em segundo plano ou minimizado) |
| <kbd>Clique no Relógio LED</kbd> | Alternar entre tempo decorrido (`MM:SS`) e contagem regressiva (`-MM:SS`) |
| <kbd>Espaço</kbd> | Alternar Reproduzir / Pausar |
| <kbd>X</kbd> | Tocar (Play — com múltiplas faixas selecionadas, toca a primeira da seleção) |
| <kbd>C</kbd> | Pausar (Pause) |
| <kbd>V</kbd> | Parar (Stop) |
| <kbd>Z</kbd> | Faixa anterior |
| <kbd>B</kbd> | Próxima faixa |
| <kbd>Seta Esquerda</kbd> | Retroceder 5 segundos |
| <kbd>Seta Direita</kbd> | Avançar 5 segundos |
| <kbd>Seta Cima</kbd> | Aumentar volume (+5%) |
| <kbd>Seta Baixo</kbd> | Diminuir volume (-5%) |
| <kbd>L</kbd> ou <kbd>Ctrl</kbd> + <kbd>V</kbd> ou <kbd>Ctrl</kbd> + <kbd>O</kbd> | Abrir modal "Adicionar URL do YouTube" |
| <kbd>Ctrl</kbd> + <kbd>A</kbd> | Selecionar todas as músicas da playlist |
| <kbd>Shift</kbd> / <kbd>Ctrl</kbd> + <kbd>Clique</kbd> | Seleção múltipla de músicas (intervalo contínuo ou itens alternados) |
| <kbd>Delete</kbd> | Remover música(s) selecionada(s) da playlist |
| <kbd>Scroll do Mouse</kbd> | Rolar lista de músicas para cima / baixo |
| <kbd>Enter</kbd> *(no diálogo)* | Confirmar adição da URL |
| <kbd>Esc</kbd> *(no diálogo)* | Cancelar e fechar diálogo |

### Guia Rápido de Uso

1. **Iniciando o Player**:
   - Execute o arquivo `freenamp.exe`.
   - Você também pode abrir uma URL diretamente via linha de comando:
     ```bash
     freenamp.exe "https://www.youtube.com/watch?v=SEU_VIDEO"
     ```
2. **Adicionando Músicas**:
   - Clique no botão **`+ URL`** na barra inferior da playlist ou pressione <kbd>L</kbd> / <kbd>Ctrl+V</kbd>.
   - Se houver um link de vídeo ou playlist do YouTube na área de transferência do Windows, o Freenamp preenche o campo automaticamente.
   - Pressione **`ADICIONAR`** ou aperte <kbd>Enter</kbd>.
3. **Gerenciando a Lista de Reprodução**:
   - **Tocar**: Dê duplo clique em qualquer música da lista ou selecione-a e pressione <kbd>X</kbd> (se várias músicas estiverem selecionadas, apertar Play inicia apenas a primeira selecionada).
   - **Seleção Múltipla**: Segure <kbd>Shift</kbd> + Clique para selecionar um bloco de músicas, <kbd>Ctrl</kbd> + Clique para marcar/desmarcar músicas individuais, ou <kbd>Ctrl+A</kbd> para selecionar todas.
   - **Reordenar**: Arraste as faixas selecionadas diretamente com o mouse para a posição desejada (indicada pela linha amarela) ou use os botões **`^`** (Subir) e **`v`** (Descer).
   - **Remover**: Selecione uma ou mais músicas e pressione <kbd>Delete</kbd> no teclado ou clique no botão **`- REM`**.
   - **Limpar**: Clique em **`CLEAR`** para esvaziar a lista e purgar os caches temporários de streaming.
4. **Organização das Janelas**:
   - Arraste qualquer módulo pela sua barra de título. As janelas se alinham automaticamente por magnetismo.
   - Redimensione a playlist arrastando o canto inferior direito com as três linhas diagonais (**`///`**).
   - A posição e tamanho de todas as janelas internas são gravados automaticamente e restaurados na próxima abertura.

---

### Compilação e atualização no Windows

Com CMake e MinGW disponíveis no PATH, execute estes scripts no checkout.

```powershell
.\compile\scripts\fetch_deps.ps1
.\compile\scripts\build_freenamp.ps1
```

O pacote de desenvolvimento é gerado em `build/freenamp_portable/`. Uma cópia portátil em outra pasta continua independente. Para atualizar só o YouTube nessa outra cópia sem compilar, use o PowerShell.

```powershell
.\compile\scripts\update_ytdlp.ps1 -InstallDir 'D:\Apps\Freenamp'
```

Para gerar e instalar o Freenamp em outra pasta, use `build_freenamp.ps1 -InstallDir 'D:\Apps\Freenamp'`. Só a troca do aplicativo exige que a instância na pasta de destino esteja fechada. Para habilitar o menu **U** numa instalação existente, extraia uma vez o ZIP completo do Windows preservando a pasta `cache/` ao lado do executável. Em um repositório privado, o atualizador procura um `GITHUB_TOKEN` de leitura no ambiente local.

### Compilação e Uso no Linux (100% Portátil)

#### 1. Pré-requisitos de compilação (Ubuntu / Debian / Mint):
```bash
sudo apt update && sudo apt install -y build-essential cmake pkg-config libsdl2-dev libmpv-dev curl unzip
```

#### 2. Gerar o pacote portátil standalone com 1 comando:
```bash
bash compile/scripts/build_linux_portable.sh
```
A pasta portátil estará pronta em `build/freenamp_portable_linux/`, contendo o binário `freenamp`, as bibliotecas em `core/`, o extrator em `bin/yt-dlp` e o runtime JavaScript em `bin/deno` e os arquivos de cache/assets.

#### 3. Execução:
```bash
cd build/freenamp_portable_linux
./iniciar_freenamp.sh
```
*(Ou dê duplo clique em `iniciar_freenamp.sh` no gerenciador de arquivos do seu ambiente Linux, ou execute `./freenamp` diretamente).*

#### 4. Empacotar em AppImage (Opcional):
```bash
bash compile/scripts/build_appimage.sh
./build/Freenamp-x86_64.AppImage
```
