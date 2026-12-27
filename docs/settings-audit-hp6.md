# Settings audit

Status: version 0.2.0, 2026-12-26.

One line per row of the settings menu (`engine/x360/host/rows.cpp`, `games/hp6/game.cpp`). A row is `proven` when its effect was seen in this
game: a picture, a log line, a measurement. `host`: seen with the stand-in console of `tests/host_test.py` only. `open`: not tried.

The port has no row for the picture's shape, Ambient Occlusion, Detail Distance, Motion Blur or Bloom: they need hooks that this game
does not have.

| Page | Row | How proven | Status (2026-12-26) |
|---|---|---|---|
| Graphics | Display mode | not tried | open |
| Graphics | VSync | changed in the menu and kept after a restart; its effect on the picture not seen | open |
| Graphics | Resolution Scale | 2x, main menu: the log says 2560x1472, the picture is sharper and whole; 3x: 3840x2208, opening and Quidditch practice; 4x: 5120x2944, first steps at the Burrow, sharper than 2x; 5x not tried | proven to 4x |
| Graphics | Anti-Aliasing | changed in the menu and kept after a restart; the edges not compared | open |
| Graphics | Anisotropic Filtering | changed in the menu and kept after a restart; the ground not compared | open |
| Graphics | Sharpening | changed in the menu and kept after a restart; the picture not compared | open |
| Graphics | Picture Look, Brightness, Contrast, Gamma, Saturation, Warmth | changed one after the other in the main menu; the picture changed each time; kept after a restart | proven |
| Graphics | Frame Rate | menus: 120 pictures in 2.1 s at 60, in 4.0 s at 30; unit test of the picture step (`games/hp6/tests/picture_step_test.cpp`); opening, flying lesson and Burrow: 26,344 pictures in 439 s | proven |
| Graphics | Show FPS, FPS Corner, FPS Size | the numbers appear, move to the top right and grow; kept after a restart | proven |
| Sound | Master Volume, Mute, Mute in Background | changed in the menu and kept after a restart; the sound was heard at the original volume, not these rows | open |
| Controls | Vibration | On: felt with a PS4 controller over Bluetooth; changed in the menu, stored and kept after a restart; Off not felt | On proven, Off open |
| Controls | Stick Dead Zone, Trigger Dead Zone | changed in the menu, stored and kept after a restart; not felt with a controller | open |
| Controls | Keyboard as Controller | changed to As one more controller, kept after a restart; this port's default is With the first controller (`games/hp6/game.cpp`); the two-player duel used two test pads, not the keyboard | open |

## Resolution Scale

The menu counts 1x as 1280x720 (`games/hp6/game.cpp`). The game hands over 1280x736 at 1x and 2560x1472 at 2x (log of the runs). The scene is drawn in two tiles,
each 640 wide with 2 samples ([why this matters](PORTING-hp6.md#5-shared-faults-found-through-this-game)).

No best step is set for this game. Measured at 3x, 60 and full screen in Quidditch practice, 175 s: 60.0 pictures a second, 0.22 % over 20 ms, GPU 12.7 ms
a picture. 13 minutes of the story at the same settings: 59.5 to 60.0 pictures a second in every minute.

Read only at the start: Resolution Scale, Anti-Aliasing. The other rows apply at once. Keys in `player/settings.ini`: `HP6_<name>`.
