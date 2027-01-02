
                        ***** The Exodus Project: ****
                        *     Ultima III Upgrade     *
                        *        Version 3.4         *
                        *  https://exodus.voyd.net/  *
                        ******************************

### Overview ###

The Ultima 3 Upgrade is a patch for Ultima III with the following features:
    *) The ability to switch between four video modes with new tile sets:
        * VGA 256-color mode
        * EGA 16-color mode
        * Simulated CGA Composite 16-color artifacting
        * CGA 4-color mode
    *) Themeable tilesets, including:
        * Standard CGA/EGA/VGA themes
        * Dungy's Alternate EGA theme
        * C64 theme
        * Ultima IV & V themes
    *) Enhanced MIDI Music from the C64 and Apple II versions
    *) Several new scenario mods, including:
        * Sosaria: The Lands of Lord British
        * Ultimore: A World Divided
        * Ultimore: Egypt
---
    *) And many others:
        * New hotkeys: Restore (ALT-R), Exit (ALT-X), and Main Menu (ALT-M)
        * Replaces the 0-7 numeric moon phases with actual moon icons
        * A Frame Limiter that ensures the game runs at a consistent rate
        * Ability to enable/disable the AutoSave feature
        * A Start a New Game menu option
        * Gameplay balance fixes to monster generation and food consumption
        * Properly timed PC speaker sound effects

### Installation & Configuration ###

Windows Installation:
    1) Download and run the setup wizard.
    2) Choose the game location, then let it patch and configure the game.

Manual Installation:
    1) Run the following program to patch and configure the game:
        * Windows/DOS:  u3up
        * Linux/MacOS:  ./u3up.sh
---
    2) Edit your dosbox.conf or dosboxULTIMA3.conf and change these values:
        * machine=svga_s3
        * cycles=10000      (or greater)
        * cputype=auto
    3) Run ULTIMA.COM (or ULTIMA3.COM) from DOSBox to start the game.
        * No change needed to GOG/Steam/EA DOSBox config

To change game configuration:
    *) If using the setup wizard:
        * Run 'Configure Ultima 3 Upgrade'
    *) Or navigate to the game folder and run:
        * Windows/DOS:  u3cfg
        * Linux/MacOS:  ./u3cfg.sh

General MIDI is preselected, but to choose a different music device:
    1) Mount the game folder in DOSBox
    2) Run `cd UPGRADE\MIDPAK` then `SETM`

To play any of the scenario mods:
    1) Change game configuration (as detailed above)
    2) Choose 'Scenario Mods' and pick a different mod
    3) See also the mod-specific documentation in the 'Upgrade Docs' folder
---

### Notes For Upgrading ###

If upgrading from U3 Upgrade v3.3 or earlier:
    *) DO NOT use platform-specific 'u3cfgw', 'u3upw', 'u3cfgl', or 'u3upl'.
       These tools are now obsolete and incompatible with the Upgrade patch.
    *) DO NOT use 'u3reset' from earlier versions. To reset your saved game
       select 'Start a New Game' in the game's main menu.
    *) You DO NOT need to change the [autoexec] in dosbox.conf.
       The game will now run with either ULTIMA.COM or ULTIMA3.COM.
    *) You DO NOT need DPMI to run the Upgrade tools.

If upgrading from floppy releases:
    *) Please copy the contents of all disks to the hard drive before applying
       the patch.
---
