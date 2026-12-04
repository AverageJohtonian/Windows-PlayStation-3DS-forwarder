<img src="https://files.catbox.moe/3zv3ts.png">

## What is this?
If you've ever tried to inject PlayStation games on your 3DS, you may know the struggle, Sakitoshi's injector and NSUI are great tools made by awesome people but some games just refuse to run due to outdated cores while others lag or chop like a badly cut video or audio during gameplay.

So instead of sticking with outdated RetroArch's cores, I made my own PSX3D core, meaning you get better speeds and you can play finally play on old 3DS models!

## Supported PlayStation formats

- .M3U
- .CHD
- .PBP
- .CUE
- .ISO
- .IMG
- .MDF
- .BIN
- .SBI

### LibCrypt
#### If your game has LibCrypt encryption, you have to put .SBI files in the same folder and rename them the same as your game. For example, single disc directories must look like this:

* RESIDENT EVIL 2.bin
* RESIDENT EVIL 2.cue
* RESIDENT EVIL 2.sbi

or

* RESIDENT EVIL 2.chd
* RESIDENT EVIL 2.sbi

#### Multidisc directories must look like these:

* FINAL FANTASY IX (Germany).m3u
* FINAL FANTASY IX (Germany) (Disc 1).chd
* FINAL FANTASY IX (Germany) (Disc 2).chd
* FINAL FANTASY IX (Germany) (Disc 3).chd
* FINAL FANTASY IX (Germany) (Disc 4).chd
* FINAL FANTASY IX (Germany) (Disc 1).sbi
* FINAL FANTASY IX (Germany) (Disc 2).sbi
* FINAL FANTASY IX (Germany) (Disc 3).sbi
* FINAL FANTASY IX (Germany) (Disc 4).sbi

## Usage

1. Grab the latest release and extract it.
2. Run Start.bat.
3. Select Check build environment, you only have to do this your first time.
4. Select Build a game CIA.
5. Enter the short title name, full title name and publisher.
6. Select your main PlayStation game file.
7. Select the icon and banner images and a PCM 16-bits .WAV file for the sound.
8. The builder stages the game inside the ROMFS, generates a random Title ID, SMDH icon and banner then packages the CIA and checks the CIA structure.
9. The generated .CIA is saved in the output folder.

### Assets
- **Icon:** Must be in .PNG format, final size is 48 x 48px.
- **Banner:** Must be in .PNG format, final size is 256 x 128px.
- **Sound:** Must be in PCM-16 bits .WAV format and it has to be shorter than 3 seconds (e.g. 2.9 seconds), otherwise the sound would corrupt.

## Tutorial videos

[![Tutorial video](https://img.youtube.com/vi/sAQcbDe_Aco/0.jpg)](https://www.youtube.com/watch?v=sAQcbDe_Aco)

## Thanks to
- [BreadChaser](https://github.com/BreadChaser) for creating [PSX3D](https://github.com/BreadChaser/PSX3D) and [BreadBox](https://github.com/BreadChaser/BreadBox).
- [Luke Willis](https://github.com/SirFluffDev) for creating the [original injection tool](https://github.com/SirFluffDev/ps1-3ds-forwarder/).
- [Sakitoshi](https://github.com/Sakitoshi) for creating the [original Retroarch PCSX-ReARMed cores](https://github.com/Sakitoshi/rarch3ds_forwarder_creator).
- [Gin](https://github.com/GinXSol7x3) for making the [previous PBP version](https://github.com/GinXSol7x3/psx-3ds-forwarder-) and fix the .ELF and the menu.
- [Leap](https://github.com/leapbtw) for fixing an error with create.sh in the [previous tool](https://github.com/SirFluffDev/ps1-3ds-forwarder/pull/4).
- [CrystalTikal](https://gbatemp.net/members/crystaltikal.702551/) for creating a [tutorial](https://gbatemp.net/threads/release-ps1-forwarder-creator.550175/post-10490719) on how to use the previous tool on Windows.

## Known bugs
- Minor glitches depending on the game. They don't affect gameplay whatsoever.
