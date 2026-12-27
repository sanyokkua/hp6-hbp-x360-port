# Troubleshooting

## Installing

| Problem | What to do |
|---|---|
| macOS says the installer cannot be opened | Allow it once: see [macOS blocks the installer](#macos-blocks-the-installer) |
| macOS says the file is damaged | Delete it and download it again from [Releases](https://github.com/sanyokkua/hp6-hbp-x360-port/releases/latest) |
| Command Line Tools are missing | Open Terminal, type `xcode-select --install`, wait until it finishes, press **Try again** in the installer |
| The installer refuses your disc image | It must be a supported version: see "Supported discs" in the [game notes](games/hp6.md#supported-discs) |
| Not enough disk space | Free the amount the installer asks for. Part of it is needed only while installing |
| The installer stays at "Preparing the graphics" | Wait: 1 to 2 minutes on an M1 Pro, longer on a busy Mac |
| The installation stops with an error | Try once more. If it stops again, report it with the installer's log (below) |

### macOS blocks the installer

The installer is not checked by Apple, so macOS blocks it the first time. Do this only with a file from this project's
[Releases](https://github.com/sanyokkua/hp6-hbp-x360-port/releases/latest) page. The pictures are examples: your installer has another name.

1. Open the installer once and close the message with **Done**.
2. Open **System Settings > Privacy & Security** and scroll down to **Security**. Click **Open Anyway** next to the installer's name.

   <img src="screenshots/macos/1-privacy-and-security.webp" width="480" alt="The Security section of Privacy & Security, with Open Anyway next to the blocked installer">

3. macOS asks once more. Click **Open Anyway**.

   <img src="screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

4. Confirm with Touch ID or your Mac password. The installer opens, and macOS does not ask for this copy again.

   <img src="screenshots/macos/3-touch-id-or-password.webp" width="260" alt="macOS asks for Touch ID or an administrator's password">

You do not need to change **Allow applications from**.

## Playing

| Problem | What to do |
|---|---|
| The game runs slowly | Lower **Resolution Scale** in the settings menu |
| The controller does nothing | Check it in the settings menu: **Controls > Test controller and keys** |
| The settings menu does not open with F1 | On a MacBook press **fn+F1**, or use **Cmd+,** |
| A setting made things worse | **Other > All settings > Reset to default** |
| "The game's files are not installed." | Open the installer and choose **Rebuild**, or choose your disc image again |

## Known issues

| What you see | When | What to do |
|---|---|---|
| The game goes on behind the settings menu | Always | Pause the game first |
| "Preparing the graphics for this Mac" at a start | After an update of macOS, or when the prepared graphics are missing or damaged. Not at a normal first start: the installer has prepared them | Wait, about 2 minutes on an M1 Pro; it is done once |
| A picture stops for a moment, once | Graphics that were not prepared ahead | Nothing |
| The pages of the open book are almost pure white | While you brew a potion | Nothing: the game's own light is that bright |
| A small grey rectangle for a moment | In the fade before the flying film | Nothing |
| Other discs are refused | Only the USA version is supported | Use a USA disc |

**Not tested with this version:**

- the story after the way to the first Potions lesson at Hogwarts, Quidditch matches, and a two-player duel after its first round;
- **Resolution Scale** 5x, and switching **Display mode**;
- two controllers at once, and unplugging a controller while you play;
- an update over the published 0.1.2 file. An update over 0.1.2 built from the same source was tested.

## Logs and reports

1. Write down what you did, what you expected and what happened.
2. Open the logs: settings menu, **Other > Logs**. The game's log is the newest file. The installer writes a file named
   `install-` with the date and time.
3. Open an [issue](https://github.com/sanyokkua/hp6-hbp-x360-port/issues) with the game, the port's version, your Mac, the macOS version, a
   screenshot and the log.

Read the log before you attach it: it can contain folder names of your Mac. Never attach game files.
