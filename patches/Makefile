# directories
ROOT = ..
include ${ROOT}/Makefile.include

# upgrade patch filenames
U2PAT = ${PATCHES}/u2up-$(call stripdots,${U2VER}).pat
U3PAT = ${PATCHES}/u3up-$(call stripdots,${U3VER}).pat
U5PAT = ${PATCHES}/u5up-$(call stripdots,${U5VER}).pat

# incremental patch filenames
U2PAT_UTA = ${PATCHES}/u2-uta.pat
U2PAT_UTX = ${PATCHES}/u2-utx.pat
U2PAT_U16 = ${PATCHES}/u2-u16.pat
U2PAT_UC = ${PATCHES}/u2-uc.pat
U2PAT_MAP = ${PATCHES}/u2-map.pat
U2PAT_GOG = ${PATCHES}/u2-gog.pat
U2PAT_SAVE = ${PATCHES}/u2-save.pat
U2PAT_V11 = ${PATCHES}/u2up-11.pat
U2PAT_V12 = ${PATCHES}/u2up-12.pat
U3PAT_R1X = ${PATCHES}/u3-r1x.pat
U3PAT_R2 = ${PATCHES}/u3-r2.pat
U3PAT_R2X = ${PATCHES}/u3-r2x.pat
U3PAT_R3 = ${PATCHES}/u3-r3.pat
U3PAT_R3X = ${PATCHES}/u3-r3x.pat
U3PAT_UT = ${PATCHES}/u3-ut.pat
U3PAT_UTX = ${PATCHES}/u3-utx.pat
U3PAT_U16 = ${PATCHES}/u3-u16.pat

# patch save dir
U2_SAVE_DIR = PLAYER.U2

all: package

clean:
	${RM} ${U2PAT} ${U3PAT} ${U5PAT}

### patch build targets ###

patch: ${U2PAT} ${U3PAT} ${U5PAT}

patch_u2: ${U2PAT_UTA} ${U2PAT_UTX} ${U2PAT_U16} ${U2PAT_UC} ${U2PAT_MAP} ${U2PAT_GOG} \
	${U2PAT_V11} ${U2PAT_V12} ${U2PAT}

patch_u3: ${U3PAT_R1X} ${U3PAT_R2} ${U3PAT_R2X} ${U3PAT_R3} ${U3PAT_R3X} \
	${U3PAT_UT} ${U3PAT_UTX} ${U3PAT_U16} ${U3PAT}

patch_u5: ${U5PAT}

# --- Ultima 2 Patches ---

${U2PAT_UTA}:
	${RM} ${U2PAT_UTA}
	# contains an alternate xor key & mask for copy protection routine
	# otherwise the game is identical
	${DIFF} -od ${U2UT} -nd ${U2UTA} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_UTA}

${U2PAT_UTX}:
	${RM} ${U2PAT_UTX}
	# patch out floppy copy protection
	${DIFF} -od ${U2UT} -nd ${U2UTX} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_UTX}

${U2PAT_U16}:
	# the UT-to-U16 patch applies only to the Program Master
	${RM} ${U2PAT_U16}
	${DIFF} -od ${U2UT} -nd ${U2U16} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_U16}
	# replace galactic files with earth files from player master
	for i in 10 15 20 30 32 40 41 45; do \
		${DIFF} -od ${U2UT} -nd ${U2U16} -o MAPX$${i} -n MAPX$${i} -p ${U2PAT_U16}; \
		${DIFF} -od ${U2UT} -nd ${U2U16} -o MONX$${i} -n MONX$${i} -p ${U2PAT_U16}; \
	done
	for i in 32 41; do \
		${DIFF} -od ${U2UT} -nd ${U2U16} -o TLKX$${i} -n TLKX$${i} -p ${U2PAT_U16}; \
	done
	# add earth files exclusive to player master
	for i in 00 03 11 21 22 23 24 25 31 33 34 35; do \
		${DIFF} -a add -nd ${U2U16} -n MAPX$${i} -p ${U2PAT_U16}; \
		${DIFF} -a add -nd ${U2U16} -n MONX$${i} -p ${U2PAT_U16}; \
	done
	for i in 03 11 21 22 23 31 33; do \
		${DIFF} -a add -nd ${U2U16} -n TLKX$${i} -p ${U2PAT_U16}; \
	done
	# add monsters file
	${DIFF} -a add -nd ${U2U16} -n MONSTERS -p ${U2PAT_U16}

${U2PAT_UC}:
	${RM} ${U2PAT_UC}
	# UC just has speed fix
	${DIFF} -od ${U2U16} -nd ${U2UC} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_UC}

${U2PAT_MAP}:
	${RM} ${U2PAT_MAP}
	# patch binary with galactic map patch
	${DIFF} -od ${U2UC} -nd ${U2MAP} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_MAP}
	# patch greenland dungeon
	${DIFF} -od ${U2UC} -nd ${U2MAP} -o MAPX10 -n MAPX10 -p ${U2PAT_MAP}
	${DIFF} -od ${U2UC} -nd ${U2MAP} -o MAPX15 -n MAPX15 -p ${U2PAT_MAP}
	# rename existing galactic map & monster files
	for i in 44 50 60 61 70 71 80 81 82 85 90 92 93; do \
		${DIFF} -a move -od ${U2UC} -nd ${U2MAP} -o MAPX$${i} -n MAPG$${i} -p ${U2PAT_MAP}; \
		${DIFF} -a move -od ${U2UC} -nd ${U2MAP} -o MONX$${i} -n MONG$${i} -p ${U2PAT_MAP}; \
	done
	# rename existing galactic talk files
	for i in 61 71 81 82 92 93; do \
		${DIFF} -a move -od ${U2UC} -nd ${U2MAP} -o TLKX$${i} -n TLKG$${i} -p ${U2PAT_MAP}; \
	done
	# add missing galactic map & monster files
	for i in 10 15 20 30 32 40 41 45; do \
		${DIFF} -a add -nd ${U2MAP} -n MAPG$${i} -p ${U2PAT_MAP}; \
		${DIFF} -a add -nd ${U2MAP} -n MONG$${i} -p ${U2PAT_MAP}; \
	done
	# add missing galactic talk files
	for i in 32 41; do \
		${DIFF} -a add -nd ${U2MAP} -n TLKG$${i} -p ${U2PAT_MAP}; \
	done

${U2PAT_GOG}:
	${RM} ${U2PAT_GOG}
	# GOG has galactic mon files truncated to 256
	for i in 10 15 30 40 45; do \
		${DIFF} -od ${U2MAP} -nd ${U2GOG} -o MONG$${i} -n MONG$${i} -p ${U2PAT_GOG}; \
	done
	# GOG has the upgrade's earth & galactic talk files with lowercase content
	for i in X03 X11 X21 X22 X23 X31 X32 X33 X41 G32 G41 G61 G71 G81 G82 G92 G93; do \
		${DIFF} -od ${U2MAP} -nd ${U2GOG} -o TLK$${i} -n TLK$${i} -p ${U2PAT_GOG}; \
	done

${U2PAT_V11}:
	${RM} ${U2PAT_V11}
	${DIFF} -a copy -od ${U2GOG} -nd ${U2UP_V11} -o ULTIMAII.EXE -n U2EGA.EXE -p ${U2PAT_V11}
	${DIFF} -od ${U2GOG} -nd ${U2UP_V11} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_V11}

${U2PAT_V12}:
	${RM} ${U2PAT_V12}
	${DIFF} -od ${U2GOG} -nd ${U2UP_V12} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT_V12}

${U2PAT}:
	${RM} ${U2PAT}
	${DIFF} -od ${U2MAP} -nd ${U2UPGRADE} -o ULTIMAII.EXE -n ULTIMAII.EXE -p ${U2PAT}
	# patch lower-case content to earth & galactic talk files
	for i in X03 X11 X21 X22 X23 X31 X32 X33 X41 G32 G41 G61 G71 G81 G82 G92 G93; do \
		${DIFF} -od ${U2MAP} -nd ${U2UPGRADE} -o TLK$${i} -n TLK$${i} -p ${U2PAT}; \
	done

${U2PAT_SAVE}:
	# TODO: we plan to remove this, but leaving in a separate target for now until we make u2up-2.2
	# replace PLAYER and all overworld map/mon with master copies, backing up saves to PLAYER.U2
	${DIFF} -a replace -nd ${U2UPGRADE} -n PLAYER -o ${U2_SAVE_DIR}/PLAYER -p ${U2PAT_SAVE}; \
	for i in X00 X10 X20 X30 X40 G10 G20 G30 G40 G50 G60 G70 G80 G90; do \
		${DIFF} -a replace -nd ${U2UPGRADE} -n MAP$${i} -o ${U2_SAVE_DIR}/MAP$${i} -p ${U2PAT_SAVE}; \
		${DIFF} -a replace -nd ${U2UPGRADE} -n MON$${i} -o ${U2_SAVE_DIR}/MON$${i} -p ${U2PAT_SAVE}; \
	done

# --- Ultima 3 Patches ---

${U3PAT_R1X}:
	# May 22, 1984
	${RM} ${U3PAT_R1X}
	# patch out floppy copy protection
	${DIFF} -od ${U3R1} -nd ${U3R1X} -o COMMAND.COM -n COMMAND.COM -p ${U3PAT_R1X}
	${DIFF} -od ${U3R1} -nd ${U3R1X} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_R1X}
	# add other binaries for checksum verification
	${DIFF} -a verify -od ${U3R1} -nd ${U3R1X} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_R1X}
	${DIFF} -a verify -od ${U3R1} -nd ${U3R1X} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_R1X}

${U3PAT_R2}:
	# Jan 22, 1985
	${RM} ${U3PAT_R2}
	# patch bugfixes in game binary
	${DIFF} -od ${U3R1} -nd ${U3R2} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_R2}
	# add other binaries for checksum verification
	${DIFF} -a verify -od ${U3R1} -nd ${U3R2} -o COMMAND.COM -n COMMAND.COM -p ${U3PAT_R2}
	${DIFF} -a verify -od ${U3R1} -nd ${U3R2} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_R2}
	${DIFF} -a verify -od ${U3R1} -nd ${U3R2} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_R2}

${U3PAT_R2X}:
	# Jan 22, 1985
	${RM} ${U3PAT_R2X}
	# patch out floppy copy protection
	${DIFF} -od ${U3R2} -nd ${U3R2X} -o COMMAND.COM -n COMMAND.COM -p ${U3PAT_R2X}
	${DIFF} -od ${U3R2} -nd ${U3R2X} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_R2X}
	# add other binaries for checksum verification
	${DIFF} -a verify -od ${U3R2} -nd ${U3R2X} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_R2X}
	${DIFF} -a verify -od ${U3R2} -nd ${U3R2X} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_R2X}

${U3PAT_R3}:
	# Mar 8, 1985
	${RM} ${U3PAT_R3}
	# patch all binaries
	${DIFF} -od ${U3R2} -nd ${U3R3} -o COMMAND.COM -n COMMAND.COM -p ${U3PAT_R3}
	${DIFF} -od ${U3R2} -nd ${U3R3} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_R3}
	${DIFF} -od ${U3R2} -nd ${U3R3} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_R3}
	${DIFF} -od ${U3R2} -nd ${U3R3} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_R3}

${U3PAT_R3X}:
	# Mar 8, 1985
	${RM} ${U3PAT_R3X}
	# patch out floppy copy protection
	${DIFF} -od ${U3R3} -nd ${U3R3X} -o COMMAND.COM -n COMMAND.COM -p ${U3PAT_R3X}
	${DIFF} -od ${U3R3} -nd ${U3R3X} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_R3X}
	# add other binaries for checksum verification
	${DIFF} -a verify -od ${U3R3} -nd ${U3R3X} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_R3X}
	${DIFF} -a verify -od ${U3R3} -nd ${U3R3X} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_R3X}

${U3PAT_UT}:
	# Mar 3, 1987
	${RM} ${U3PAT_UT}
	# patch main binary & rename
	${DIFF} -a move -od ${U3R3} -nd ${U3UT} -o COMMAND.COM -n ULTIMA.COM -p ${U3PAT_UT}
	# patch other binary files
	${DIFF} -od ${U3R3} -nd ${U3UT} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_UT}
	${DIFF} -od ${U3R3} -nd ${U3UT} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_UT}
	${DIFF} -od ${U3R3} -nd ${U3UT} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_UT}
	# add padding to name.dat
	${DIFF} -od ${U3R3} -nd ${U3UT} -o NAME.DAT -n NAME.DAT -p ${U3PAT_UT}

${U3PAT_UTX}:
	# Mar 3, 1987
	${RM} ${U3PAT_UTX}
	# patch out floppy copy protection
	${DIFF} -od ${U3UT} -nd ${U3UTX} -o ULTIMA.COM -n ULTIMA.COM -p ${U3PAT_UTX}
	${DIFF} -od ${U3UT} -nd ${U3UTX} -o BOOTUP.COM -n BOOTUP.COM -p ${U3PAT_UTX}
	# add other binaries for checksum verification
	${DIFF} -a verify -od ${U3UT} -nd ${U3UTX} -o EXODUS.COM -n EXODUS.COM -p ${U3PAT_UTX}
	${DIFF} -a verify -od ${U3UT} -nd ${U3UTX} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_UTX}

${U3PAT_U16}:
	# Sep 30, 1991
	${RM} ${U3PAT_U16}
	# patch main binary
	${DIFF} -od ${U3UT} -nd ${U3U16} -o ULTIMA.COM -n ULTIMA.COM -p ${U3PAT_U16}
	# patch other binary files & rename to .bin and
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o BOOTUP.COM -n BOOTUP.BIN -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o EXODUS.COM -n EXODUS.BIN -p ${U3PAT_U16}
	# add other binaries for checksum verification
	${DIFF} -a verify -od ${U3UT} -nd ${U3U16} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT_U16}
	# rename filenames with dashes to underscores
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o MONTOR-E.ULT -n MONTOR_E.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o MONTOR-W.ULT -n MONTOR_W.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-A.ULT -n CNFLCT_A.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-B.ULT -n CNFLCT_B.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-C.ULT -n CNFLCT_C.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-F.ULT -n CNFLCT_F.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-G.ULT -n CNFLCT_G.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-M.ULT -n CNFLCT_M.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-Q.ULT -n CNFLCT_Q.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-R.ULT -n CNFLCT_R.ULT -p ${U3PAT_U16}
	${DIFF} -a move -od ${U3UT} -nd ${U3U16} -o CNFLCT-S.ULT -n CNFLCT_S.ULT -p ${U3PAT_U16}

${U3PAT}:
	${RM} ${U3PAT}
	${DIFF} -od ${U3ORIGINAL} -nd ${U3UPGRADE} -o ULTIMA.COM -n ULTIMA.COM -p ${U3PAT}
	${DIFF} -od ${U3ORIGINAL} -nd ${U3UPGRADE} -o BOOTUP.BIN -n BOOTUP.BIN -p ${U3PAT}
	${DIFF} -od ${U3ORIGINAL} -nd ${U3UPGRADE} -o EXODUS.BIN -n EXODUS.BIN -p ${U3PAT}
	${DIFF} -od ${U3ORIGINAL} -nd ${U3UPGRADE} -o DUNGEON.DAT -n DUNGEON.DAT -p ${U3PAT}

# --- Ultima 5 Patches ---

${U5PAT}:
	${RM} ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o ULTIMA.EXE -n ULTIMA.EXE -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o INTRO.OVL -n INTRO.OVL -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o MAINOUT.OVL -n MAINOUT.OVL -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o TOWN.OVL -n TOWN.OVL -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o DUNGEON.OVL -n DUNGEON.OVL -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o ENDGAME.OVL -n ENDGAME.OVL -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o FONT.OVL -n FONT.OVL -p ${U5PAT}
	${DIFF} -od ${U5ORIGINAL} -nd ${U5UPGRADE} -o DATA.OVL -n DATA.OVL -p ${U5PAT}

### package build targets ###

package: package_u2 package_u3 package_u5

package_u2: ${U2PAT}
	echo "Packaging Patches for U2"
	${CP} ${U2PAT_UTA} ${U2PKG}
	${CP} ${U2PAT_UTX} ${U2PKG}
	${CP} ${U2PAT_U16} ${U2PKG}
	${CP} ${U2PAT_UC} ${U2PKG}
	${CP} ${U2PAT_MAP} ${U2PKG}
	${CP} ${U2PAT_GOG} ${U2PKG}
	${CP} ${U2PAT_V11} ${U2PKG}
	${CP} ${U2PAT_V12} ${U2PKG}
	${CP} ${U2PAT} ${U2PKG}

package_u3: ${U3PAT}
	echo "Packaging Patches for U3"
	${MKDIR} ${U3PKG_PATCHES}
	${CP} ${U3PAT_R1X} ${U3PKG_PATCHES}
	${CP} ${U3PAT_R2} ${U3PKG_PATCHES}
	${CP} ${U3PAT_R2X} ${U3PKG_PATCHES}
	${CP} ${U3PAT_R3} ${U3PKG_PATCHES}
	${CP} ${U3PAT_R3X} ${U3PKG_PATCHES}
	${CP} ${U3PAT_UT} ${U3PKG_PATCHES}
	${CP} ${U3PAT_UTX} ${U3PKG_PATCHES}
	${CP} ${U3PAT_U16} ${U3PKG_PATCHES}
	${CP} ${U3PAT} ${U3PKG_PATCHES}

package_u5: ${U5PAT}
	echo "Packaging Patches for U5"
	${CP} ${U5PAT} ${U5PKG}


### apply patch targets ###

apply_patch: apply_patch_u2 apply_patch_u3 apply_patch_u5

apply_patch_u2:
	${PATCH} -d ${U2UPGRADE} ${U2PAT}

apply_patch_u3:
	${PATCH} -d ${U3UPGRADE} ${U3PAT}

apply_patch_u5:
	${PATCH} -d ${U5UPGRADE} ${U5PAT}
