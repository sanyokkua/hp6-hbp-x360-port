# Player guide

How to use the port after it is installed. Installing: [README](../README.md#install). Something does not work:
[Troubleshooting](troubleshooting.md).

## Controls

A controller works as on the Xbox 360. Connect it before or while you play.

| Controller (Xbox / PlayStation) | In the game |
|---|---|
| Left stick | walk, fly |
| Right stick | the wand and spells |
| **Start** (Options) | pause |
| **Back** (Share) | the map |
| **A** (Cross) | use, pick up, choose |
| **B** (Circle) | back |
| **X** (Square) | talk, skip a line of speech |
| **Y** (Triangle) | wand out, wand away |
| **LB** (L1), **RB** (R1) | previous, next |
| **LT** (L2) | run; in a duel dodge to the left |
| **RT** (R2) | in a duel dodge to the right |
| D-pad, left and right stick click | as on the Xbox 360 |

The keyboard and the first controller work at the same time. You can change this, and the keys, under **Controls** in the settings menu.

| Key | In the game |
|---|---|
| A, D | left stick left, right |
| Arrow keys | left stick and D-pad |
| O, L, K, ; | right stick up, down, left, right |
| Space | **A** |
| Backspace | **B** |
| Left Shift | **X** |
| Left Ctrl | **Y** |
| Q, E | **LB**, **RB** |
| S, W | **LT**, **RT** |
| Return | **Start** (pause) |
| Escape | **Back** |
| Z, C | left and right stick click |

To change a key, open the settings menu, choose **Controls**, pick the control, then press the new key.

## Settings menu

| | Controller | Keyboard and mouse |
|---|---|---|
| Open and close | **Back + Start** (Share + Options) | **F1** (**fn+F1** on a MacBook) or **Cmd+,** |
| Choose a section | up / down, then **A** | arrows, then Return, or the mouse |
| Choose a setting | up / down | arrows, or the mouse |
| Change it | left / right | arrows, or click the arrows |
| Go back | **B** | Esc |
| Jump to the sections | **LB** (L1) | Q |
| Jump to **Exit Game** and **Close Menu** | **RB** (R1) | E |

The game gets no input while the menu is open. The game does not pause: pause it first.

The choices rise from left to right; **Off** or the original stands first. Defaults are in **bold**.

| Section | Setting | Choices | What it does |
|---|---|---|---|
| Graphics | Display mode | Window, **Full Screen** | window or whole screen; Cmd+F switches too |
| Graphics | VSync | Off, **On** | shows a picture only when the screen is ready |
| Graphics | Resolution Scale | **1x**, 2x, 3x, 4x, 5x | draws the game with more detail; needs a restart |
| Graphics | Anti-Aliasing | **Original**, 2x | smoother edges at a scale of 3x or more; needs a restart |
| Graphics | Anisotropic Filtering | **Original**, 2x, 4x, 8x, 16x | floors and walls stay sharp when seen at a slant |
| Graphics | Sharpening | **Off (Original)**, 25%, 50%, 75%, 100% | crisper outlines and small text |
| Graphics | Picture Look | **Original**, Warm, Cool, Classic, Vivid, Black and White | ready-made colors |
| Graphics | Brightness | -50 to +50, **+0** | lighter or darker |
| Graphics | Contrast | 50% to 150%, **100%** | difference between light and dark |
| Graphics | Gamma | 50% to 200%, **100%** | brightness of the middle tones |
| Graphics | Saturation | 0% to 200%, **100%** | how strong the colors are |
| Graphics | Warmth | -100 to +100, **+0** | towards blue or orange |
| Graphics | Frame Rate | **30 (Original)**, 60 | pictures a second in levels and menus; the game keeps its speed, films stay as they are |
| Graphics | Show FPS | **Off**, On | pictures a second, and the slowest one in milliseconds |
| Graphics | FPS Corner | **Top left**, Top right, Bottom left, Bottom right | where these numbers stand |
| Graphics | FPS Size | Small, **Medium**, Large | how big these numbers are |
| Sound | Master Volume | 0% to **100%** | volume of the whole game |
| Sound | Mute | **Off**, On | no sound; the volume you chose stays |
| Sound | Mute in Background | **Off**, On | silence while another app is in front |
| Controls | Vibration | Off, **On** | rumble of the controller |
| Controls | Stick Dead Zone | **Original**, 5% to 25% | ignores small stick movements |
| Controls | Trigger Dead Zone | **Original**, 5% to 25% | ignores the first bit of both triggers |
| Controls | Keyboard as Controller | Off, Without a controller, **With the first controller**, As one more controller | when the keyboard plays, and as which player |
| Controls | Test controller and keys | Start test | shows what the game receives; hold **B** or press Esc to end it |
| Controls | Keyboard keys | Reset to default | puts every key back to its default |
| Other | Game files, Saves, Logs | Open | opens the folder in Finder, behind the game |
| Other | About | - | the port's version, license and credits |
| Other | All settings | Reset to default | puts every setting and key back to its default |

## Picture and speed

**Preparing the graphics (shaders).** The installer does this at its end, for your Mac: 1 to 2 minutes on an M1 Pro. The first start of the game is then as quick
as every other. After an update of macOS, or when the folder `cache/` is missing, the game does it once more before the menu and shows a bar: about 2 minutes on an M1 Pro. A busy Mac takes longer.

**Resolution Scale** draws the game with more detail than the original. Above the best step for your display you gain little,
and a slower Mac can lose speed. The menu names the size of each step:

| Scale | Picture size |
|---|---|
| 1x (original) | 1280×720 |
| 2x | 2560×1440 |
| 3x | 3840×2160 |
| 4x | 5120×2880 |
| 5x | 6400×3600 |

Measured on a Mac with an M1 Pro, full screen, **Frame Rate** 60, 3x: 60 pictures a second in Quidditch practice, and 59 to 60 in every minute of 13 minutes of the
story. Other steps are not measured.

## Saving and quitting

The game asks about autosave when you begin a new game. It saves by itself. **Continue** in the main menu loads your last save.

If you played version 0.1, your saves, settings and keys are copied at the first start of the new version.

To quit, choose **Exit Game** in the settings menu, press **Cmd+Q** or close the window. Progress after your last save is lost.

## Files and folders

The installer accepts a disc image (`.iso`, `.xiso`) or a folder with the disc's files. Before installing you can change where the
app, the game files, the saves and the logs go. **Stop** during the installation removes what was written.

Everything is in `~/Library/Application Support/Harry Potter and the Half-Blood Prince/`, unless you chose other places in the installer. In Finder:
**Go > Go to Folder**. The settings menu opens the game files, saves and logs too (**Other**).

| Folder | What is inside |
|---|---|
| `saves/` | your saves. Copy this folder to back them up |
| `player/` | `settings.ini`, the choices of the settings menu |
| `game/` | the files from your disc, about 3.1 GB. The `saves/` folder inside belongs to the game; your saves are not there |
| `logs/` | logs of the game and the installer |
| `cache/` | prepared graphics; made again at the next start when missing |
| `install.json`, `paths.ini` | where everything was installed. **Rebuild** and **Remove** need them: do not delete them |

## Update and remove

**Update:** download the new installer, open it and choose **Rebuild**. It does not ask for the disc again. Saves and settings
stay. An installer of the same version shows **Reinstall** instead.

**Update from version 0.1:** open the new installer and choose your disc image again. The new version takes the place of the old one. At its first start the
game copies your saves, settings and keys; the old files stay where they are.

**Remove:** open the installer and choose **Remove**. Your saves and settings stay unless you tick **Also delete my saves and settings**.

**Files of version 0.1:** the installer does not delete them.

- `save/` and `settings.toml` in the folder above: the new version has its own copies. You can delete the old ones when your saves load.
- `~/Library/Caches/Harry Potter and the Half-Blood Prince/`: you can delete it.
- `game/` (about 3.1 GB): the new version uses this folder too. **Remove** leaves it. Delete it by hand only after **Remove**.

After installing you can delete the `.dmg` file and the installer. Keep your disc image: a new installation needs it. Download the installer again to update or remove the
game.
