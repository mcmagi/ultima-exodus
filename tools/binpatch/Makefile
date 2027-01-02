ROOT=../..
include ${ROOT}/Makefile.include

HEADERS=${COMMON}/File.h ${COMMON}/DirList.h ${COMMON}/gendefs.h ${COMMON}/option.h \
		${COMMON}/IniCfg.h ${COMMON}/filepath.h ${COMMON}/stringutil.h ${COMMON}/debug.h \
		${COMMON}/List.h patch.h crc32.h
LIBS=${COMMON_LIB}/File.o ${COMMON_LIB}/filepath.o ${COMMON_LIB}/stringutil.o \
		${COMMON_LIB}/List.o ${COMMON_LIB}/debug.o

compile: ${UTILBIN}/bindiff ${UTILBIN}/binpat ${UTILBIN}/binunpat ${UTILBIN}/upgrade

${BINPATCH_LIB}:
	${MKDIR} ${BINPATCH_LIB}

# object files
${BINPATCH_LIB}/bindiff.o: bindiff.c bindiff.h patchadd.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/bindiff.o, bindiff.c)

${BINPATCH_LIB}/binpatch.o: binpatch.c binpatch.h patchapply.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/binpatch.o, binpatch.c)

${BINPATCH_LIB}/binunpatch.o: binunpatch.c binunpatch.h patchunapply.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/binunpatch.o, binunpatch.c)

${BINPATCH_LIB}/patch.o: patch.c patch.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/patch.o, patch.c)

${BINPATCH_LIB}/patchadd.o: patchadd.c patchadd.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/patchadd.o, patchadd.c)

${BINPATCH_LIB}/patchapply.o: patchapply.c patchapply.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/patchapply.o, patchapply.c)

${BINPATCH_LIB}/patchunapply.o: patchunapply.c patchunapply.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/patchunapply.o, patchunapply.c)

${BINPATCH_LIB}/upgrade.o: upgrade.c upgrade.h patch.h patchapply.h patchunapply.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/upgrade.o, upgrade.c)

${BINPATCH_LIB}/crc32.o: crc32.c crc32.h ${HEADERS} | ${BINPATCH_LIB}
	$(call compile, ${BINPATCH_LIB}/crc32.o, crc32.c)

# binary files
# NOTE: Windows 7 requires Admin rights to 'binpatch.exe'. But 'binpat.exe' is okay.  (WTF?!)
${UTILBIN}/binpat: ${LIBS} ${BINPATCH_LIB}/binpatch.o ${BINPATCH_LIB}/patch.o \
		${BINPATCH_LIB}/patchapply.o ${BINPATCH_LIB}/crc32.o | ${UTILBIN}
	$(call link, ${UTILBIN}/binpat, ${LIBS} ${BINPATCH_LIB}/binpatch.o \
		${BINPATCH_LIB}/patch.o ${BINPATCH_LIB}/patchapply.o ${BINPATCH_LIB}/crc32.o)

${UTILBIN}/binunpat: ${LIBS} ${BINPATCH_LIB}/binunpatch.o ${BINPATCH_LIB}/patch.o \
		${BINPATCH_LIB}/patchunapply.o ${BINPATCH_LIB}/crc32.o | ${UTILBIN}
	$(call link, ${UTILBIN}/binunpat, ${LIBS} ${BINPATCH_LIB}/binunpatch.o \
		${BINPATCH_LIB}/patch.o ${BINPATCH_LIB}/patchunapply.o ${BINPATCH_LIB}/crc32.o)

${UTILBIN}/bindiff: ${LIBS} ${BINPATCH_LIB}/bindiff.o ${BINPATCH_LIB}/patch.o \
		${BINPATCH_LIB}/patchadd.o ${BINPATCH_LIB}/crc32.o | ${UTILBIN}
	$(call link, ${UTILBIN}/bindiff, ${LIBS} ${BINPATCH_LIB}/bindiff.o \
		${BINPATCH_LIB}/patch.o ${BINPATCH_LIB}/patchadd.o ${BINPATCH_LIB}/crc32.o)

${UTILBIN}/upgrade: ${LIBS} ${COMMON_LIB}/DirList.o ${BINPATCH_LIB}/upgrade.o \
		${BINPATCH_LIB}/patch.o ${BINPATCH_LIB}/patchapply.o ${BINPATCH_LIB}/patchunapply.o \
		${BINPATCH_LIB}/crc32.o ${COMMON_LIB}/IniCfg.o ${RES}/upgrade.res | ${UTILBIN}
	$(call link, ${UTILBIN}/upgrade, ${LIBS} ${COMMON_LIB}/DirList.o \
		${COMMON_LIB}/option.o ${COMMON_LIB}/IniCfg.o ${BINPATCH_LIB}/upgrade.o \
		${BINPATCH_LIB}/patch.o ${BINPATCH_LIB}/patchapply.o ${BINPATCH_LIB}/patchunapply.o \
		${BINPATCH_LIB}/crc32.o, ${RES}/upgrade.res)

# clean
clean:
	${RM} ${BINPATCH_LIB}/*.o
	${RM} ${UTILBIN}/bindiff
	${RM} ${UTILBIN}/binpat
	${RM} ${UTILBIN}/binunpat
	${RM} ${UTILBIN}/upgrade

# package
package: package_u2 package_u3 package_u5

package_u2: ${UTILBIN}/upgrade
	${CP} ${UTILBIN}/upgrade ${U2PKG_BIN}/u2up${BINSUFFIX}

package_u3: ${UTILBIN}/upgrade
	${CP} ${UTILBIN}/upgrade ${U3PKG_BIN}/u3up${BINSUFFIX}

package_u5: ${UTILBIN}/upgrade
	${CP} ${UTILBIN}/upgrade ${U5PKG_BIN}/u5up${BINSUFFIX}

${U2PKG_BIN}:
	${MKDIR} ${U2PKG_BIN}

${U3PKG_BIN}:
	${MKDIR} ${U3PKG_BIN}

${U5PKG_BIN}:
	${MKDIR} ${U5PKG_BIN}
