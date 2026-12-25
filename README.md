# SoH Discord Presence

A lightweight, standalone Discord Rich Presence integration for **Ship of Harkinian** (*The Legend of Zelda: Ocarina of Time* PC Port).

---

## 🌟 Features

- **Game Over Detection**:
  Displays `💀 Game Over (0/X)` as soon as Link runs out of health.
- **Age State Detection**:
  Dynamically shows whether you are playing as **Adult Link**, **Child Link**, or navigating the **Main Menu / Title Screen**.
- **System Tray Integration**:
  Runs silently in the Windows system tray with a context menu to exit cleanly.
- **Fully Configurable**:
- **Zero Heavy Dependencies**:
  Built natively in C# for Windows using Discord's Native IPC pipe interface without external package dependencies.

---

## 📸 Discord Rich Presence Preview

| State | Presence Example |
| :--- | :--- |
| **In-Game (Adult)** | **Details:** Playing as Adult Link<br>**State:** ❤️ 14.5/20 |
| **Low Health (Child)** | **Details:** Playing as Child Link<br>**State:** ❤️ 0.25/3 |
| **Game Over** | **Details:** Playing as Adult Link<br>**State:** 💀 Game Over (0/20) |
| **Main Menu** | **Details:** Main Menu<br>**State:** Title Screen |

---

## 🚀 Getting Started

### Prerequisites
- **Windows OS**
- **Ship of Harkinian** (`soh.exe`)
- **Discord Desktop App** running

### Quick Start
1. Download `SOHDiscordPresence.exe`.
2. Place `config.json` and `app.ico` in the same directory as `SOHDiscordPresence.exe`.
3. Launch `SOHDiscordPresence.exe`.
4. Start **Ship of Harkinian** and enjoy live Discord Rich Presence status!

---

## Drop-in mod (`versionOOT.dll`)

The same presence without a separate program: a DLL that the game loads by itself.

1. Download [`mod/bin/versionOOT.dll`](mod/bin/versionOOT.dll).
2. Put it next to `soh.exe`, not in the `mods` folder.
3. Rename it to `version.dll`. The game only loads it under that exact name.
4. Start the game with the Discord desktop app open.

Discord then shows the location and the hearts, such as `Kokiri Forest` and `❤️ 2.5/3`, instead of the age of Link.

To remove the mod, delete `version.dll`. Do not run `SOHDiscordPresence.exe` at the same time, or two programs will fight over the same status.

- **Game versions**: Ship of Harkinian 9.3.3 is recognized directly. For other versions, the addresses are read from the `debug` folder shipped with the game, so keep that folder. Without it, only the game name and the elapsed time are displayed.
- **Settings (optional)**: create `SoHDiscordPresence.json` next to the game, with any of the keys of [`config.json`](config.json) except `process_name` and `hide_console`.
- **Something is wrong?** `SoHDiscordPresence.log`, next to the game, says which game version was found and whether Discord answered.
- **Antivirus**: the DLL is not signed, so Windows or an antivirus may warn about it. The source code is in [`mod/src`](mod/src).
- **Linux and Steam Deck (Wine or Proton)**: add `WINEDLLOVERRIDES="version=n,b"` to the launch command. The Discord app must be reachable from Wine.

The game asks Windows for `version.dll`, and Windows looks in the game folder first. The mod passes every call on to the real system file and only reads the memory of the game, never writes to it.

To build it, run [`mod/build.bat`](mod/build.bat) (CMake with Visual Studio or MinGW-w64). It also runs the tests.

---

## 🛠️ Building from Source

To compile the application manually on Windows using the included `build.bat`:

```cmd
build.bat
```

Or execute the C# compiler directly:

```cmd
C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /target:winexe /win32icon:app.ico /r:System.Windows.Forms.dll /r:System.Drawing.dll /out:SOHDiscordPresence.exe Program.cs
```

---

## 📄 License

Created by **Imashiro**. Open-source project for the Ship of Harkinian community.
