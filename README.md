# Luminosus (Eos Edition): abandoned

> [!WARNING]
> **Luminosus is no longer maintained.** The original [ETCLabs project](https://github.com/ETCLabs/LuminosusEosEdition) has not been updated since May 2020, more than six years ago, and is marked "not maintained anymore".
>
> **Looking for sound-to-light? Use [Sound2Light](https://github.com/MTLightingDev/Sound2Light) instead.** It is actively maintained and available for Mac and Windows.

This repository is a fork of the Luminosus source code. It is not a maintained replacement for Luminosus.

## Use Sound2Light for sound-to-light

[Sound2Light](https://github.com/MTLightingDev/Sound2Light) listens to live audio and turns it into OSC messages for your lighting console. It has:

- Four adjustable frequency bands, plus overall level, silence and tempo (BPM) detection
- Triggers for channels, submasters, cues, macros and effect rates
- Built-in message templates for ETC Eos family, Cobalt, ColorSource and Hog 4, and custom messages for anything else that accepts OSC
- Built-in test signals, so you can try it without a sound source

![Sound2Light main window](https://raw.githubusercontent.com/MTLightingDev/Sound2Light/master/doc/screenshot_main_window.png)

### Get Sound2Light

| System | How to get it |
|---|---|
| Mac (Apple Silicon, macOS 26 or later) | [Download from the releases page](https://github.com/MTLightingDev/Sound2Light/releases) |
| Windows (64-bit) | [Microsoft Store](https://apps.microsoft.com/detail/9N5N133G1KKK), listed as **Sound 2 Light** |
| Linux | [Build from source](https://github.com/MTLightingDev/Sound2Light/blob/master/doc/building.md) |

New to it? Start with the [quick start](https://github.com/MTLightingDev/Sound2Light#quick-start). Please report Sound2Light problems [in its own repository](https://github.com/MTLightingDev/Sound2Light/issues).

### What Sound2Light does not replace

Sound2Light covers only the sound-to-light part of Luminosus. It does not include the other features, such as cue list editing, fader banks, MIDI conversion or music playback, and it does not run on Android or iOS.

## About Luminosus

Luminosus was an unofficial companion app for ETC Eos family consoles, published through ETCLabs. Its [manual](doc/Manual_en.pdf) and [changelog](doc/Changelog.txt) are still in this repository for reference.

Neither Luminosus nor Sound2Light is official ETC software, and ETC Support cannot help with either.

## License and credits

Luminosus is Copyright (c) 2018 Electronic Theatre Controls, Inc., under the MIT license. See [LICENSE.txt](LICENSE.txt) and [CREDITS.txt](CREDITS.txt).
