# directories
ROOT = ..
include ${ROOT}/Makefile.include

DMKIT_ZIP = ${EXT}/dmkit-1.50.zip
ULTIMORE_AWD_ZIP = ${EXT}/UltimoreAWorldDivided1.2.zip
ULTIMORE_E_ZIP = ${EXT}/UltimoreEgypt1.0.zip

all: package

### package build targets ###

package: package_u2 package_u3 package_u5

package_u2:
	### No DMKit for U2

package_u3: ${DMKIT} ${ULTIMORE_AWD} ${ULTIMORE_E}
	### Packaging DMKit for U3
	${MKDIR} ${U3PKG_MIDPAK}
	${CP} ${DMKIT}/*.ADV ${DMKIT}/*.ADD ${DMKIT}/*MIDPAK.COM ${DMKIT}/SETM.EXE ${DMKIT}/SETM.XMI ${DMKIT}/FAT.OPL ${U3PKG_MIDPAK}
	### Select General MIDI driver by default
	${CP} ${DMKIT}/GENMID.ADV ${U3PKG_MIDPAK}/MIDPAK.ADV
	${CP} ${DMKIT}/CMIDPAK.COM ${U3PKG_MIDPAK}/MIDPAK.COM
	${CP} ${DMKIT}/FAT.OPL ${U3PKG_MIDPAK}/MIDPAK.AD
	### Packaging Ultimore Mods for U3
	${MKDIR} ${U3PKG_ULTIMORE_AWD} ${U3PKG_DOCS}
	${CP} ${ULTIMORE_AWD}/*.ULT ${ULTIMORE_AWD}/*.pdf ${U3PKG_ULTIMORE_AWD}
	${CP} ${ULTIMORE_AWD}/*.pdf ${U3PKG_DOCS}
	${MKDIR} ${U3PKG_ULTIMORE_E}
	${CP} ${ULTIMORE_E}/*.ULT ${U3PKG_ULTIMORE_E}

package_u5: ${DMKIT}
	### Packaging DMKit for U5
	${CP} ${DMKIT}/*.ADV ${DMKIT}/*.ADD ${DMKIT}/*MIDPAK.COM ${DMKIT}/SETM.EXE ${DMKIT}/SETM.XMI ${DMKIT}/FAT.OPL ${U5PKG}
	### Select General MIDI driver by default
	${CP} ${DMKIT}/GENMID.ADV ${U5PKG}/MIDPAK.ADV
	${CP} ${DMKIT}/CMIDPAK.COM ${U5PKG}/MIDPAK.COM
	${CP} ${DMKIT}/FAT.OPL ${U5PKG}/MIDPAK.AD

${DMKIT}: ${DMKIT_ZIP}
	${MKDIR} ${DMKIT}
	${UNZIP} ${DMKIT_ZIP} -d ${DMKIT}

${ULTIMORE_AWD}: ${ULTIMORE_AWD_ZIP}
	${MKDIR} ${ULTIMORE_AWD}
	${UNZIP} ${ULTIMORE_AWD_ZIP} -d ${ULTIMORE_AWD}

${ULTIMORE_E}: ${ULTIMORE_E_ZIP}
	${MKDIR} ${ULTIMORE_E}
	${UNZIP} ${ULTIMORE_E_ZIP} -d ${ULTIMORE_E}

