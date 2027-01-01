# directories
ROOT = ..
include ${ROOT}/Makefile.include

all: package

### package build targets ###

package: package_u2 package_u3 package_u5

package_u2: ${U2PKG} | ${U2PKG}
	echo "Packaging Data for U2"
	${CP} ${DATA}/u2up.ini ${U2PKG}
	cp -fR ${DATA}/u2gfx/* ${U2PKG}
	#${CP} ${DATA}/u2tlk/* ${U2PKG}
	#${CP} ${DATA}/u2gal/* ${U2PKG}

package_u3: ${U3PKG} ${U3PKG_UPGRADE} ${U3PKG_MIDI} | ${U3PKG}
	echo "Packaging Data for U3"
	${CP} ${DATA}/u3up.ini ${U3PKG_UPGRADE}/U3UP.INI
	cp -fR ${DATA}/u3gfx/* ${U3PKG_UPGRADE}
	${CP} ${DATA}/u3midi/* ${U3PKG_MIDI}
	cp -fR ${DATA}/u3mod/* ${U3PKG_UPGRADE}

package_u5: ${U5PKG} | ${U5PKG}
	echo "Packaging Data for U5"
	${CP} ${DATA}/u5midi/* ${U5PKG}

${U3PKG_UPGRADE}:
	${MKDIR} ${U3PKG_UPGRADE}

${U3PKG_MIDI}:
	${MKDIR} ${U3PKG_MIDI}
