# TI-BASIC Studio [![Discord Chat Link](https://img.shields.io/discord/1012426214226530424?logo=discord)](https://discord.gg/RDTtu258fW) [![Release](https://img.shields.io/github/v/release/EzCE/ti-basic-studio?include_prereleases)](https://github.com/EzCE/ti-basic-studio/releases/latest)

TI-BASIC Studio is an on-calc TI-BASIC IDE for the TI-84 Plus CE and TI-83 Premium CE calculators. 

## Screenshots

![File editing](screenshots/hello.gif) ![Themes](screenshots/themes.gif) ![Fast navigation](screenshots/goto.gif) ![Clipboard](screenshots/clipboard.gif)

## Features

- Editor with up to 13 lines and 38 columns on screen at once (over twice as many characters as the TI-OS editor!)
- Dark and light color themes
- Toggleable syntax highlighting
- Support for editing and recalling archived files
- Special characters menu
- Quick jump to lines and fast navigation shortcuts
- Clipboard supporting up to 10000 bytes of data
- And more!

## Installation

1. Download the latest version of TI-BASIC Studio from [the GitHub releases page](https://github.com/EzCE/ti-basic-studio/releases/latest).
2. Send **TISTUDIO.8xp** to your calculator using TI-Connect CE or TiLP. If you don't have the [CE C libraries](https://tiny.cc/clibs), you'll need to download and send those as well.
3. Run **prgmTISTUDIO** from the programs menu. You will need to use the [arTIfiCE jailbreak](https://yvantt.github.io/arTIfiCE) if you are on an OS version 5.5 and above.

## Navigation

In menus:

| Key                                                    | Action performed        |
|--------------------------------------------------------|-------------------------|
| <kbd>2nd</kbd>/<kbd>enter</kbd>                        | Select an option.       |
| <kbd>↑</kbd>, <kbd>↓</kbd>, <kbd>←</kbd>, <kbd>→</kbd> | Scroll through options. |
| <kbd>clear</kbd>                                       | Exit the menu.          |

In the editor (most keys behave identically to the TI-OS editor):

| Key                                                    | Action performed                                                |
|--------------------------------------------------------|-----------------------------------------------------------------|
| <kbd>clear</kbd>                                       | Close the currently opened file.                                |
| <kbd>↑</kbd>, <kbd>↓</kbd>, <kbd>←</kbd>, <kbd>→</kbd> | Move the cursor.                                                |
| <kbd>2nd</kbd> + <kbd>←</kbd>/<kbd>→</kbd>             | Move the cursor to the start/end of a line.                     |
| <kbd>alpha</kbd> + <kbd>↑</kbd>/<kbd>↓</kbd>           | Scroll the current page up/down by 10 full (not wrapped) lines. |
| <kbd>y=</kbd>                                          | Open/exit files menu.                                           |
| <kbd>window</kbd>                                      | Open/exit tools menu.                                           |
| <kbd>zoom</kbd>                                        | Open/exit goto line menu.                                       |
| <kbd>trace</kbd>                                       | Open/exit clipboard menu.                                       |
| <kbd>graph</kbd>                                       | Open/exit settings menu.                                        |
| <kbd>del</kbd>                                         | Delete the character in front of the cursor.                    |
| <kbd>mode</kbd>                                        | Backspace.                                                      |
| <kbd>alpha</kbd> + <kbd>mode</kbd>                     | Open the mode tokens menu.                                      |

## Bugs

If you encounter a bug while using TI-BASIC Studio, don't hesitate to [make an issue](https://github.com/EzCE/ti-basic-studio/issues) or report it on the [Discord server](https://discord.gg/RDTtu258fW). Feel free to request features or ask for help on the discord or in the [Cemetech topic](https://ceme.tech/t21650) as well!

© 2026 RoccoLox Programs and TIny_Hacker
