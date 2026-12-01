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
	mkdir -p ${U3PKG_MIDPAK}
	cp -f ${DMKIT}/*.ADV ${DMKIT}/*.ADD ${DMKIT}/*MIDPAK.COM ${DMKIT}/SETM.EXE ${DMKIT}/SETM.XMI ${DMKIT}/FAT.OPL ${U3PKG_MIDPAK}
	### Select General MIDI driver by default
	cp -f ${DMKIT}/GENMID.ADV ${U3PKG_MIDPAK}/MIDPAK.ADV
	cp -f ${DMKIT}/CMIDPAK.COM ${U3PKG_MIDPAK}/MIDPAK.COM
	cp -f ${DMKIT}/FAT.OPL ${U3PKG_MIDPAK}/MIDPAK.AD
	### Packaging Ultimore Mods for U3
	mkdir -p ${U3PKG_ULTIMORE_AWD}
	cp -f ${ULTIMORE_AWD}/*.ULT ${ULTIMORE_AWD}/*.txt ${U3PKG_ULTIMORE_AWD}
	mkdir -p ${U3PKG_ULTIMORE_E}
	cp -f ${ULTIMORE_E}/*.ULT ${ULTIMORE_E}/*.txt ${U3PKG_ULTIMORE_E}

package_u5: ${DMKIT}
	### Packaging DMKit for U5
	cp -f ${DMKIT}/*.ADV ${DMKIT}/*.ADD ${DMKIT}/*MIDPAK.COM ${DMKIT}/SETM.EXE ${DMKIT}/SETM.XMI ${DMKIT}/FAT.OPL ${U5PKG}
	### Select General MIDI driver by default
	cp -f ${DMKIT}/GENMID.ADV ${U5PKG}/MIDPAK.ADV
	cp -f ${DMKIT}/CMIDPAK.COM ${U5PKG}/MIDPAK.COM
	cp -f ${DMKIT}/FAT.OPL ${U5PKG}/MIDPAK.AD

${DMKIT}: ${DMKIT_ZIP}
	mkdir -p ${DMKIT}
	${UNZIP} ${DMKIT_ZIP} -d ${DMKIT}

${ULTIMORE_AWD}: ${ULTIMORE_AWD_ZIP}
	mkdir -p ${ULTIMORE_AWD}
	${UNZIP} ${ULTIMORE_AWD_ZIP} -d ${ULTIMORE_AWD}

${ULTIMORE_E}: ${ULTIMORE_E_ZIP}
	mkdir -p ${ULTIMORE_E}
	${UNZIP} ${ULTIMORE_E_ZIP} -d ${ULTIMORE_E}

