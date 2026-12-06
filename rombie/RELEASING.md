# Releasing the Rombie Xbox engine

How a new engine version gets from this fork to a download on GitHub. The engine
is built and released from `github.com/Bro-Code-Technologies/xemu-rombie`
(branch `rombie`, checked out at `C:\Users\Michael\Projects\rombie-premium-engines\xemu-rombie`); the
build itself is in [docs/rombie/notes.md](../docs/rombie/notes.md#building-windows-target).
This file covers what comes after the code works: the version, the zip and the
setup, the tag, the GitHub release and promoting it.

A person publishes the release. Nothing here is automated.

## Names

| What | Format | 2026.0.0 |
| --- | --- | --- |
| Version | `YYYY.N.patch` | `2026.0.0` |
| Git tag | `rombie-xbox-engine-<version>` | `rombie-xbox-engine-2026.0.0` |
| Release name | `Rombie Xbox Engine <version>` | `Rombie Xbox Engine 2026.0.0` |
| Zip (from `package.ps1`) | `rombie-xbox-engine-<version>-windows-x64.zip` | `rombie-xbox-engine-2026.0.0-windows-x64.zip` |
| Setup (from `package.ps1`) | `rombie-xbox-engine-setup.exe`, the same name in every release | `rombie-xbox-engine-setup.exe` |
| Commit message | `Rombie Xbox engine <version>: <what changed>` | `Rombie Xbox engine 2026.0.0: first release` |

The setup's name carries no version, so
`https://github.com/Bro-Code-Technologies/xemu-rombie/releases/latest/download/rombie-xbox-engine-setup.exe`
(`XBOX_ENGINE_SETUP` in Rombie's `src/lib/xboxEngine.ts`) always reaches the latest release's.

Versions follow Rombie's other engines: `N` counts up through the year and goes
back to 0 in January. Raise `N` when the engine's behavior changes and `patch`
for fixes. The engine releases on its own tag, never with Rombie's version. The
wire protocol has its own number (`PROTOCOL_VERSION` in
`ui/xui/rombie-engine.cc`), and a protocol change is the point to raise
`XBOX_MIN_ENGINE_VERSION` in Rombie.

## Pre-release and official

Rombie's "Get the Xbox engine" link points at
`https://github.com/Bro-Code-Technologies/xemu-rombie/releases/latest`, and
GitHub's "latest" skips pre-releases. So:

- A **pre-release** is invisible to players. Staging testers get its direct link.
- An **official release** (the "latest release") is what every Rombie player is
  sent to. Promote one only after it has been checked on staging, and before the
  `apps.rombie.system.xbox` flag is switched on in production.
- While `apps.rombie.system.xbox.engine-setup` is on, Rombie's Get and Update links
  download `XBOX_ENGINE_SETUP`, the latest release's setup. Switch it on only once
  the latest release carries the setup, and switch it off before making a release
  without one the latest (a rollback to an older release, say).

A bug found after a release has gone out is fixed in a new version (2026.0.1),
never by changing the files of the old one.

## Steps

1. **Make the change** on the `rombie` branch.
   - `ui/rombie-engine-version.h`: all four macros (`_MAJOR`, `_MINOR`, `_PATCH`
     and the `ROMBIE_XBOX_ENGINE_VERSION` string). The version resource in
     `version.rc` uses the same macros, which is what Windows and the browser's
     "Open Rombie Xbox Engine?" prompt show.
   - `ALLOWED_ORIGINS` in `ui/xui/rombie-engine.cc`, if the pages allowed to
     drive the engine change. Then update Rombie's `.docs/architecture.md`
     (Xbox, the Security bullet) to match.
2. **Commit and push the branch.** Build from a clean tree (`git status` shows
   nothing), so the exe really is built from the commit you are about to tag.
3. **Close any running engine.** A running `xemu.exe` or
   `rombie-xbox-engine.exe` holds `dist\xemu.exe`, and the build's packaging
   step cannot replace it. Check Task Manager.
4. **Build** (from the directory that contains the clone, Docker running):
   ```powershell
   docker run --rm -v C:\Users\Michael\Projects\rombie-premium-engines\xemu-rombie:/xemu -w /xemu `
     -e CCACHE_DIR=/xemu/ccache ghcr.io/xemu-project/xemu-win64-toolchain:latest `
     ./build.sh -p win64-cross
   .\dist\xemu.exe --version | Out-String   # must print the new version
   ```
5. **Package** (from the fork's root):
   ```powershell
   powershell -File rombie\package.ps1
   ```
   It writes `dist\rombie-xbox-engine-<version>-windows-x64.zip` (about 50 MB;
   the name is taken from `ui/rombie-engine-version.h`) and
   `dist\rombie-xbox-engine-setup.exe`, which installs the same files for the
   current Windows user (`rombie\setup.iss`), and prints the setup's SHA-256. It
   downloads the blank hard disk image and its license from the pinned
   xemu-dashboard release and stops if either file's SHA-256 differs. The setup
   is built with Inno Setup 7, whose compiler `package.ps1` expects at
   `%LOCALAPPDATA%\Programs\Inno Setup 7\ISCC.exe` (or pass `-Iscc <path>`).
   `dist\` is not tracked by git.
6. **Try the setup and the zip the way a player would.** Run
   `rombie-xbox-engine-setup.exe` and click Install: it installs into
   `%LOCALAPPDATA%\Programs\Rombie Xbox Engine`, says the engine is set up, and
   points the `rombie-xbox://` link there. Play an Xbox game from Rombie's dev
   server (`http://localhost:10020`), then run the setup again (an update) and
   play again. Installed apps in Windows Settings removes it, its link and
   `%LOCALAPPDATA%\RombieXbox`. Then unzip the zip into a new folder outside the
   build tree, and:
   - `.\rombie-xbox-engine.exe --version | Out-String` prints the new version.
     The engine has no console window, so PowerShell only shows its output when
     it is piped, as here.
   - Run the exe once. It says it is set up. This also re-registers the
     `rombie-xbox://` link to this folder, so a tester who had an older engine
     installed must do it once, or the browser keeps starting the old one.
   - Play an Xbox game from Rombie's dev server (`http://localhost:10020`). The
     browser's prompts ("Open Rombie Xbox Engine?", tick Always allow, and access
     to other apps and services) should appear the first time.
7. **Tag the release commit and push the tag:**
   ```powershell
   git tag rombie-xbox-engine-<version>
   git push origin rombie-xbox-engine-<version>
   ```
8. **Publish on GitHub.** Repository, Releases, Draft a new release:
   1. Choose the tag you just pushed.
   2. Release title: `Rombie Xbox Engine <version>`.
   3. Paste the description from the template below.
   4. Attach `rombie-xbox-engine-<version>-windows-x64.zip` and
      `rombie-xbox-engine-setup.exe`.
   5. For a release that still needs staging: tick **Set as a pre-release**.
      Otherwise tick **Set as the latest release**.
   6. Publish release.
9. **Check the release page.** The zip and the setup are attached with the right
   names, the tag points at the commit you meant, and the downloads work. For a
   pre-release, also open `.../releases/latest` and confirm it did **not** change.

## Promoting a pre-release to the official release

After staging has signed it off: open the release, Edit, untick **Set as a
pre-release**, tick **Set as the latest release**, Update release. Then open
`.../releases/latest` and confirm it lands on this release, and follow the "Get
the Xbox engine" link on rombie.app's Docs page. Do this **before** the Xbox
feature flag is turned on for everyone.

To roll back, open the previous good release and make it the latest.

## Description template

Everything between the lines goes into the GitHub release description. Replace
`<version>`, and change the "New in" line for each release: one plain sentence
about what is different for the player.

```markdown
## Rombie Xbox Engine <version>

The Xbox engine is the small Windows program that runs original Xbox games for [Rombie](https://rombie.app). You install it once. After that, Rombie starts it whenever you play an Xbox game, and the game plays on Rombie's page like any other console.

### Install

1. Download `rombie-xbox-engine-setup.exe` below and run it. It isn't code-signed: if your browser says the file isn't commonly downloaded, choose **Keep**, and if Windows says it protected your PC, choose **More info**, then **Run anyway**. Click **Install**. It installs the engine for your Windows user, with no administrator needed, and tells you when it's set up.
2. Play an Xbox game in Rombie. The first time, your browser asks to open Rombie Xbox Engine: tick **Always allow** and open it. It may also ask whether the site can access other apps and services on your device: allow that too.

To update the engine, run a newer setup. To remove it, use Installed apps in Windows Settings.

Would you rather keep the engine in a folder of your own? Download `rombie-xbox-engine-<version>-windows-x64.zip` instead, unzip it into a folder you'll keep and run `rombie-xbox-engine.exe` once. If you move the folder, run the engine once more from its new place. To remove it, run `rombie-xbox-engine.exe --unregister`, then delete the folder.

### What you need

- Windows 10 (22H2) or Windows 11, 64-bit
- A graphics card with OpenGL 4.0
- Chrome or Edge on the same computer
- Your own Xbox MCPX boot ROM, flash BIOS and game discs (`.iso`, in XISO form). None are included, and none leave your computer.

Setup details are in Rombie's Docs page.

### About this release

- New in <version>: <one plain sentence about what is different for the player>
- Built from xemu, with Rombie's engine mode and a few small hooks, all on the `rombie` branch of this repository.
- Runs without a window and talks to Rombie only over your own computer.
- Includes xemu-dashboard's blank hard disk image, which every game's own disk starts from. It contains no Microsoft code.
- Rombie shows an "update the Xbox engine" message if your version is too old for it. There is no auto-updater.

### License and source

The Xbox engine is free software under the GNU GPL v2 or later, as xemu is. The source for this release is the commit tagged `rombie-xbox-engine-<version>` in this repository.
```

### Ready to paste for 2026.0.2

```markdown
## Rombie Xbox Engine 2026.0.2

The Xbox engine is the small Windows program that runs original Xbox games for [Rombie](https://rombie.app). You install it once. After that, Rombie starts it whenever you play an Xbox game, and the game plays on Rombie's page like any other console.

### Install

1. Download `rombie-xbox-engine-2026.0.2-windows-x64.zip` below and unzip it into a folder you'll keep.
2. Run `rombie-xbox-engine.exe` once. It isn't code-signed, so if Windows says it protected your PC, choose **More info**, then **Run anyway**. The engine tells you when it's set up.
3. Play an Xbox game in Rombie. The first time, your browser asks to open Rombie Xbox Engine: tick **Always allow** and open it. It may also ask whether the site can access other apps and services on your device: allow that too.

If you move the folder, run the engine once more from its new place. To remove it, run `rombie-xbox-engine.exe --unregister`, then delete the folder.

### What you need

- Windows 10 (22H2) or Windows 11, 64-bit
- A graphics card with OpenGL 4.0
- Chrome or Edge on the same computer
- Your own Xbox MCPX boot ROM, flash BIOS and game discs (`.iso`, in XISO form). None are included, and none leave your computer.

Setup details are in Rombie's Docs page.

### About this release

- New in 2026.0.2: the engine also accepts Rombie running on your own computer for development (ports 10020 to 10029), in place of the old port 5173. Nothing changes for play on rombie.app. Save states made on 2026.0.1 can't be loaded by this version (Rombie shows which version made each one); in-game saves carry over.
- Built from xemu, with Rombie's engine mode and a few small hooks, all on the `rombie` branch of this repository.
- Runs without a window and talks to Rombie only over your own computer.
- Includes xemu-dashboard's blank hard disk image, which every game's own disk starts from. It contains no Microsoft code.
- Rombie shows an "update the Xbox engine" message if your version is too old for it. There is no auto-updater.

### License and source

The Xbox engine is free software under the GNU GPL v2 or later, as xemu is. The source for this release is the commit tagged `rombie-xbox-engine-2026.0.2` in this repository.
```

### Ready to paste for 2026.1.0

```markdown
## Rombie Xbox Engine 2026.1.0

The Xbox engine is the small Windows program that runs original Xbox games for [Rombie](https://rombie.app). You install it once. After that, Rombie starts it whenever you play an Xbox game, and the game plays on Rombie's page like any other console.

### Install

1. Download `rombie-xbox-engine-2026.1.0-windows-x64.zip` below and unzip it into a folder you'll keep.
2. Run `rombie-xbox-engine.exe` once. It isn't code-signed, so if Windows says it protected your PC, choose **More info**, then **Run anyway**. The engine tells you when it's set up.
3. Play an Xbox game in Rombie. The first time, your browser asks to open Rombie Xbox Engine: tick **Always allow** and open it. It may also ask whether the site can access other apps and services on your device: allow that too.

If you move the folder, run the engine once more from its new place. To remove it, run `rombie-xbox-engine.exe --unregister`, then delete the folder.

### What you need

- Windows 10 (22H2) or Windows 11, 64-bit
- A graphics card with OpenGL 4.0
- Chrome or Edge on the same computer
- Your own Xbox MCPX boot ROM, flash BIOS and game discs (`.iso`, in XISO form). None are included, and none leave your computer.

Setup details are in Rombie's Docs page.

### About this release

- New in 2026.1.0: friends you invite with Rombie's Invite to Play can play Xbox games with you, by netplay or System Link, each on their own PC with the same game. A game's own saves are now stored while it keeps running, and they leave out what came from the disc (Halo 2's go from hundreds of megabytes to a few). Save states made on 2026.0.2 can't be loaded by this version (Rombie shows which version made each one); in-game saves carry over.
- Built from xemu, with Rombie's engine mode and a few small hooks, all on the `rombie` branch of this repository.
- Runs without a window and talks to Rombie only over your own computer.
- Includes xemu-dashboard's blank hard disk image, which every game's own disk starts from. It contains no Microsoft code.
- Rombie shows an "update the Xbox engine" message if your version is too old for it. There is no auto-updater.

### License and source

The Xbox engine is free software under the GNU GPL v2 or later, as xemu is. The source for this release is the commit tagged `rombie-xbox-engine-2026.1.0` in this repository.
```

### Ready to paste for 2026.1.1

```markdown
## Rombie Xbox Engine 2026.1.1

The Xbox engine is the small Windows program that runs original Xbox games for [Rombie](https://rombie.app). You install it once. After that, Rombie starts it whenever you play an Xbox game, and the game plays on Rombie's page like any other console.

### Install

1. Download `rombie-xbox-engine-setup.exe` below and run it. It isn't code-signed: if your browser says the file isn't commonly downloaded, choose **Keep**, and if Windows says it protected your PC, choose **More info**, then **Run anyway**. Click **Install**. It installs the engine for your Windows user, with no administrator needed, and tells you when it's set up.
2. Play an Xbox game in Rombie. The first time, your browser asks to open Rombie Xbox Engine: tick **Always allow** and open it. It may also ask whether the site can access other apps and services on your device: allow that too.

To update the engine, run a newer setup. To remove it, use Installed apps in Windows Settings.

Would you rather keep the engine in a folder of your own? Download `rombie-xbox-engine-2026.1.1-windows-x64.zip` instead, unzip it into a folder you'll keep and run `rombie-xbox-engine.exe` once. If you move the folder, run the engine once more from its new place. To remove it, run `rombie-xbox-engine.exe --unregister`, then delete the folder.

### What you need

- Windows 10 (22H2) or Windows 11, 64-bit
- A graphics card with OpenGL 4.0
- Chrome or Edge on the same computer
- Your own Xbox MCPX boot ROM, flash BIOS and game discs (`.iso`, in XISO form). None are included, and none leave your computer.

Setup details are in Rombie's Docs page.

### About this release

- New in 2026.1.1: the engine comes with a one-click setup, `rombie-xbox-engine-setup.exe`, that installs it for your Windows user and sets it up, and your browser now asks to open Rombie Xbox Engine, where it used to name xemu. Set up an earlier engine from its zip? Run the setup, and the browser starts the new engine from then on. Save states made on 2026.1.0 can't be loaded by this version (Rombie shows which version made each one); in-game saves carry over.
- Built from xemu, with Rombie's engine mode and a few small hooks, all on the `rombie` branch of this repository.
- Runs without a window and talks to Rombie only over your own computer.
- Includes xemu-dashboard's blank hard disk image, which every game's own disk starts from. It contains no Microsoft code.
- Rombie shows an "update the Xbox engine" message if your version is too old for it. There is no auto-updater.

### License and source

The Xbox engine is free software under the GNU GPL v2 or later, as xemu is. The source for this release is the commit tagged `rombie-xbox-engine-2026.1.1` in this repository.
```
