# The Journey II

A location-based adventure game for Symbian phones, created by Andreas Jakl and released in 2004. You play a detective who has to solve a mysterious case, and to get from one scene to the next, you have to go outside and walk there.

<p>
  <img src="screenshots/s60-menu.png" alt="Main menu on Series 60" width="176">
  <img src="screenshots/s60-bar.png" alt="Meeting Sophie in the bar" width="176">
  <img src="screenshots/s60-explore.png" alt="Choosing an object to look at" width="176">
  <img src="screenshots/s60-castle.png" alt="At the castle entrance" width="176">
</p>

*Series 60 version (176 × 208 pixels)*

**Project website:** [journey2.andreasjakl.com](https://journey2.andreasjakl.com/), with background information, screenshots and a walkthrough

This repository contains the source code of the game for Series 60 and UIQ phones. The UIQ version can also be played on the touch screen. A later version for Symbian touchscreen phones, released in 2011, is not included.

> **Original code:** the [`original`](../../tree/original) branch contains the last version for these phones, 1.04, as it was in 2005. This `main` branch is based on it and [fixes bugs](#bug-fixes) that were found later.

## The game

The place where you start the game becomes your detective bureau. When the story sends you to the bar, you take a real walk of up to a few hundred meters until the game tells you that you have arrived. Each virtual location then stays at its real-world place for the rest of the game, so you can return to it.

At each location, you look at, use, take and combine objects, and talk to the people you meet. The story covers six areas, with more than 600 blocks of text, over 100 objects and hand-drawn illustrations, in English and German.

### How the location detection works

The game needs neither GPS nor a data connection. It reads the ID of the GSM cell the phone is connected to. It doesn't know where you are, but it does recognize when you move to a new cell and when you come back to a known one.

- The game checks the cell every 5 seconds. It changes the location only after 3 matching checks in a row, which avoids flickering between cells.
- Each location can store up to 3 cell IDs, because a phone may switch cells without moving.
- New cells become new locations only when the story is ready for the next one.

The code is in [`Journey2Location.cpp`](Journey2/src/Journey2Location.cpp).

<p>
  <img src="screenshots/uiq-menu.png" alt="Main menu on UIQ" width="208">
  <img src="screenshots/uiq-bureau.png" alt="The detective bureau" width="208">
  <img src="screenshots/uiq-inventory.png" alt="Using an inventory item with an object" width="208">
  <img src="screenshots/uiq-woods.png" alt="In the woods" width="208">
</p>

*UIQ version (208 × 320 pixels)*

## Repository contents

| Folder | Contents |
| --- | --- |
| [`Journey2`](Journey2) | The game (Symbian C++) |
| [`Mae`](Mae) | "Mobile Adventure Engine" tool, a small Series 60 app that generates the game text databases |
| [`mae-web`](mae-web) | PHP/MySQL tool for writing and translating the game text, including the full text in `mae.sql` |

Within `Journey2`:

| Folder | Contents |
| --- | --- |
| `src`, `inc` | Source code for both platforms. UIQ-specific parts use `#ifdef __UIQ__`. |
| `src/AdventureEngine`, `inc/AdventureEngine` | Generic adventure engine: rooms, objects, states, actions, inventory and cutscenes |
| `data`, `dataUIQ` | Resources, graphics, sounds and text databases for each platform. The `.dat` files are ordinary PNG, JPEG and WAV files. |
| `group`, `groupUIQ` | Build files for each platform |
| `install`, `installUIQ` | Installation package definitions for each platform |
| `aif` | Application icons |

[`Journey2Story.cpp`](Journey2/src/Journey2Story.cpp) defines the whole story. **It contains spoilers, and so do the text files.**

### From text to game

1. The text is edited in `mae-web`. Its export creates `j2gt_*.mae` and `j2gt_*.sql`, plus `GameTextDefines_*.h` with the text IDs.
2. `Mae` runs in the emulator and turns the `.mae` and `.sql` files into the databases `journey2_eng.db` and `journey2_ger.db`.
3. The game loads its text from the database, using the IDs in `GameTextDefines.h`.

The generated files are included, so you only need these steps to change the text.

## Bug fixes

The `main` branch differs from the [original code](../../tree/original) in these points. The story, text and graphics are unchanged.

- **Saved games:** the game saves to a temporary file first, so a failed save no longer destroys the previous one. A damaged saved game no longer blocks the start.
- **Full storage or memory:** the game can still be started, played and closed. Most memory leaks in these situations are fixed.
- **Location detection:** it continues after the phone has lost its network. The minimum stay of 45 seconds at a location now also applies when returning to known locations.
- **Text and menus:** scrolling quickly no longer skips text, shows empty pages or crashes the game. Shadows of very tall menus no longer write outside the screen memory.
- **Phone calls and input:** calls, timers and key presses no longer crash the game while it is closing or loading a picture.

The fixes were checked on a PC with a simple replacement for the Symbian functions, but not on a phone.

## Building

The project needs the original Symbian tools from that time. The build has not been tested with this repository.

**Requirements**

- Series 60: Series 60 SDK for Symbian OS 6.1, expected in `C:\Symbian\6.1\Series60`
- UIQ: UIQ 2.1 SDK, expected in `C:\Symbian\UIQ_21`, and the S2U library for running Series 60 code on UIQ
- The build scripts use absolute paths. Copy the `Journey2` folder to `C:\Symbian\dev\Journey2`, or adapt the paths.

**Series 60**

```bat
cd C:\Symbian\dev\Journey2\data
dobitmaps.bat

cd ..\group
buildforwins.bat
buildforarmi.bat
```

`dobitmaps.bat` copies the game data to the emulator, `buildforwins.bat` builds for the emulator, and `buildforarmi.bat` builds for the phone and creates the installation package. The database for the emulator is set with `Lang_EN.bat` or `Lang_DE.bat`. For UIQ, use the scripts in `dataUIQ` and `groupUIQ`.

**Files that are not included**

- `etelbgsm.h`: a Symbian telephony header that the Series 60 version needs to read the cell ID. Place it in the SDK's `epoc32\include` folder if your SDK doesn't have it.
- `s2u_rte.sis` and `1020229E.key`: the S2U runtime and its key, which `journey2uiq.pkg` includes in the UIQ package.

### Editions

The game was sold with a demo mode that ended after the first three locations, and an activation code unlocked the rest. This source is set up as the unlocked full version, so it needs no code. To bring the demo mode back, set `IS_CORPORATE_VER` to `0` in [`Journey2SharedData.h`](Journey2/inc/Journey2SharedData.h).

## License

© 2004–2005 Andreas Jakl. Released under the [MIT License](LICENSE).

The game was originally published under the name Mopius, which was Andreas Jakl's sole proprietorship at the time. That is why the name still appears in the game and in the source files. Mopius still exists today, but Andreas Jakl is no longer part of it.

`bitmapmethods` and `playeradapter` are based on Nokia's example code from the Series 60 SDK. They keep Nokia's copyright notice and are not covered by the MIT License.
