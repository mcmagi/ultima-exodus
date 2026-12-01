
                        **** The Exodus Project: ****
                        *    Ultima III Upgrade     *
                        *  http://exodus.voyd.net/  *
                        *****************************

Installation:

    1) Run the following program to patch the game:
        * u3up    (Can be launched directly from explorer or within DOSBOX)
    2) Edit dosbox.conf (dosboxULTIMA3.conf for GOG/Steam) and change these values:
        * machine=svga_s3
        * cycles=10000      (or greater)
        * cputype=auto
    3) Run ULTIMA.COM from DOSBOX to start the game.
        * No change needed to GOG/Steam/EA dosbox confing for this

Optional Steps:

    *) Run the following program to change the default configuration:
        * u3cfg   (Can be launched directly from explorer)

---

If upgrading from U3 Upgrade v3.3 or earlier:

    *) Do NOT use platform-specific 'u3cfgw', 'u3upw', 'u3cfgl', or 'u3upl'. These
       tools are now obsolete and incompatible with the Upgrade patch.
    *) Fiddling with the dosbox.conf autoexec is no longer necessary.
       If you changed this for earlier versions, then change it back.
       Just run ULTIMA.COM as before, which GOG/Steam/EA should already do.

If upgrading from U3 Upgrade v3.2 or earlier:

    *) Do NOT use 'u3reset' from earlier versions.  This tool is now obsolete
       and incompatible with the Upgrade patch.
    *) DPMI is no longer needed to run the Upgrade tools.

If upgrading from floppy releases:

    *) Please copy the contents of all disks to the hard drive.
