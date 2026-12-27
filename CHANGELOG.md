# Changelog

## 0.2.0 (2026-12-27)

The port has a new base and draws with Metal. The installer prepares the graphics from your disc. **HDR Output**, **Upscaling** and some smaller settings are gone.

### Graphics

- Improved: the graphics are prepared during the installation, not while you play. After an update of macOS the game does it once more before the menu.
- Improved: **Resolution Scale** goes up to 5x.
- Changed: **Anti-Aliasing** smooths the edges of the scene itself, no longer the finished picture. It works at a **Resolution Scale** of 3x or more.

### Sound

- Changed: **Master Volume** has a new scale. The volume you chose is converted: 85% becomes 70%.

### Controls

- New: the keyboard can be a player of its own. It can also play together with the first controller, as before.
- New: **Test controller and keys** shows what the game receives.

### Settings

- New: **Picture Look**, **Contrast**, **Saturation** and **Warmth**.
- New: the menu opens the folders with your game files, saves and logs.
- Improved: **Show FPS** also shows the slowest picture of each second, in milliseconds. **FPS Corner** and **FPS Size** place the numbers.
- Changed: some settings have new names. **Internal Resolution** is now **Resolution Scale**, **Gameplay Frame Rate** is **Frame Rate**, **Performance Overlay** is **Show FPS**.
- Changed: the old **Brightness** is now **Gamma**. The new **Brightness** makes the whole picture lighter or darker.
- Removed: **HDR Output**, **Upscaling**, **Mipmaps**, **Xbox 360 Display Gamma**, the 1.5x step, the old **Frame Rate** limit with **Auto**, **Check for Updates** and **Save Bug Report**.

### Installer

- New: the installer has a window of its own. You can choose the folders.
- New: **Remove** deletes the game. Your saves stay unless you choose to delete them.

### Technical

- Changed: the port has a new base, the porting kit's own Xbox 360 code. Metal takes the place of Vulkan and MoltenVK.
- Changed: the project is now under the MIT license. Version 0.1 stays under GPL-3.0-or-later.

### Before you update

- **HDR Output** and **Upscaling** are gone. If you need them, keep version 0.1.
- What you never changed starts as on the Xbox 360: **Resolution Scale** 1x, no **Sharpening**. Version 0.1 drew at up to 2x by itself. For a sharper picture choose 2x or more and restart the game.
- **Anti-Aliasing** starts at **Original**, whatever you chose before.

### How to update

- Open the new installer and choose your disc image again. The new version takes the place of version 0.1.
- At its first start the game copies your saves, settings and keys of version 0.1. The old files stay where they are.

### Good to know

- Do not delete the folder `game/` while the game is installed: both versions use it. **Remove** leaves it there (about 3.1 GB) if version 0.1 made it. Then you can delete it by hand.

## 0.1.2 (2026-11-28)

- Updated the port's runtime to the latest version (from the Deathly Hallows - Part 2 port) for better stability. No
  visible changes in the game.

## 0.1.1 (2026-11-28)

- Fewer objects missing for a moment after a loading screen, from the game's second start on.
- Updated the port's runtime and translation tools to the latest version (from the Deathly Hallows - Part 1 port) for
  better stability.

## 0.1.0 (2026-11-27)

First release: Harry Potter and the Half-Blood Prince (USA Xbox 360 disc), built on your Mac from your own disc
image by the installer.

- Plays from a new game into Hogwarts, with saving and Continue.
- The game's own 30 fps, or 60 fps (Settings > Display > Gameplay Frame Rate).
- Up to 3x the console's resolution, anti-aliasing, HDR, brightness.
- A settings menu over the game: Back + Start, F1 or Cmd+,.
- Controllers (Xbox, PlayStation, MFi) and the keyboard.
- Known limits: lessons, Quidditch matches and duels aren't tested yet; vibration wasn't checked.
