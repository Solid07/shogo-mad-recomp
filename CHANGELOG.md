# Changes

Each release's section here becomes its release notes on GitHub, so write it for
players. The Release workflow refuses to publish a version that has no section.

## Unreleased

- **Menus pause the game.** The level went on behind the menu, the mission log, dialogs
  and the Pause key, and you could come back to find yourself dead.
- **No more blast of sound on leaving a menu.** Its clicks were held back while the game was
  paused, and all played at once.
- **Music in the fortress.** The level asks for a music folder under a name the game
  doesn't have, so it was silent.
- **Fast lifts carry you.** They went up through whoever stood on them, as in the
  Communications Facility.
- **Lifts go when you're on them.** Calling one from its button and then stepping on could
  turn it straight back, and you can stand still and wait for one you got on too early.
- **Ladders are climbable.** Looking only a little upwards, you hung at the bottom or crept
  up, the slower the higher the frame rate, and slid back from the top.
- **The bridge cutscene in Maritropa plays once.** It started over for as long as your mech
  stood where it had begun.
- **The cat comes to the squeaky toy.** Shots passed through it (and through bodies on the
  ground), so "Stray Cat" couldn't be finished.
- **The museum's tunnel stays flooded.** In the History of Warfare museum, switching off the
  big fan took the water with it, and there was no swimming up to the level above.
- **Ryo waits for his door.** In the last room, his mech ran straight through its closed
  door and was on top of you when the cutscene ended. Saves made in that level keep the old
  door.
- **Doors, glass, signs and crates that did nothing.** A dozen levels have two with the same
  name, and the second was only scenery: it never opened or broke, and you could walk
  through it.
- **Mechs crush what they step on.** Walking or driving a mech over people and small
  parked cars destroys them again. They used to come through it unharmed.

## 1.1

- Choose **Classic**, **Balanced**, or **Custom** in **Options > Enemy AI**. Balanced
  is the default. It adds a 300–600 ms reaction delay, increases aim spread by 50%,
  and disables enemy critical hits while preserving base damage.
- Adjust reaction times, aim spread, damage, and critical hits in Custom. Presets
  show their values in darker text and keep your Custom settings when you switch.
- Destroyed ammo crates and other breakable objects stay gone after loading a save.
- Triple-monitor menus show the full logo and keep the original main menu text size.

## 0.3.1

- **Uninstall asks in the launcher.** Uninstall no longer opens a separate dialog box. The
  first press asks you to press Enter (or click) again to confirm. Esc, choosing another
  row, or waiting a few seconds calls it off.

## 0.3.0

- **The game moves to `~/Games/Shogo`.** The imported game now sits in `~/Games/Shogo`.
  Your saves and settings stay where they were, in
  `~/Library/Application Support/Shogo Recomp/Game`. The first time you open the new
  version, the launcher moves an existing import there for you.
- **Uninstall.** A new **Uninstall…** button in the launcher removes the game from
  `~/Games/Shogo` after asking first. Your saves and settings are kept, so they're
  there again when you re-import.

## 0.2.2

- **App icon.** Shogo now has its own icon, so Finder, Spotlight and launchers like
  Raycast no longer show a blank one. It's original art, not the game's. While you
  play, the Dock still shows the game's own icon.

## 0.2.1

- **Opens without a warning.** The app is now signed by its developer and notarized
  by Apple, so macOS no longer says it "couldn't verify" Shogo the first time you
  open it.

## 0.2.0

- **Import from Steam.** Steam's copy of Shogo is Windows-only, so the launcher
  shows how to download it with SteamCMD (installed with Homebrew), with buttons
  that copy each Terminal command. Then pick the downloaded folder to import it.
- **Pick or drop either copy.** Import from GOG asks for the GOG installer, and
  Import from Steam asks for the game folder. You can also drag either onto the
  launcher.
- **WASD by default.** New players start with WASD movement and mouse look.
  Importing again keeps your own key bindings and saves.
- **Multiplayer says it isn't ready yet**, instead of opening menus that can't
  connect.

## 0.1.0

- **First release.** Shogo's whole single-player campaign runs natively on Apple
  Silicon. That includes the levels, cutscenes, music and sound, the intro movies,
  and saving. The game runs at your Mac's native resolution, or in the Original look.
- **Import from GOG.** The launcher reads the game straight out of GOG's installer,
  without running any Windows code.
