ROOT=../..
include ${ROOT}/Makefile.include

HEADERS=${COMMON}/File.h ${COMMON}/DirList.h ${COMMON}/gendefs.h ${COMMON}/option.h \
		${COMMON}/IniCfg.h ${COMMON}/filepath.h ${COMMON}/stringutil.h \
		${COMMON}/List.h ${COMMON}/menuutil.h ${COMMON}/cloudsave.h \
		${COMMON}/debug.h
CFG_HEADERS=cfg.h status.h MenuOption.h themes.h mods.h video.h

LIBS=${COMMON_LIB}/File.o ${COMMON_LIB}/DirList.o ${COMMON_LIB}/option.o \
		${COMMON_LIB}/IniCfg.o ${COMMON_LIB}/stringutil.o ${COMMON_LIB}/filepath.o \
		${COMMON_LIB}/List.o ${COMMON_LIB}/menuutil.o ${COMMON_LIB}/cloudsave.o \
		${COMMON_LIB}/debug.o
CFG_LIBS=${CFG_LIB}/status.o ${CFG_LIB}/MenuOption.o ${CFG_LIB}/mods.o ${CFG_LIB}/themes.o \
		${CFG_LIB}/video.o

compile: ${U2BIN}/u2cfg ${U3BIN}/u3cfg ${U5BIN}/u5cfg

${CFG_LIB}:
	${MKDIR} ${CFG_LIB}

# object files
${CFG_LIB}/u2cfg.o: u2cfg.c u2cfg.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/u2cfg.o, u2cfg.c)

${CFG_LIB}/u3cfg.o: u3cfg.c u3cfg.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/u3cfg.o, u3cfg.c)

${CFG_LIB}/u5cfg.o: u5cfg.c u5cfg.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/u5cfg.o, u5cfg.c)

${CFG_LIB}/status.o: status.c status.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/status.o, status.c)

${CFG_LIB}/MenuOption.o: MenuOption.c MenuOption.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/MenuOption.o, MenuOption.c)

${CFG_LIB}/themes.o: themes.c themes.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/themes.o, themes.c)

${CFG_LIB}/mods.o: mods.c mods.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/mods.o, mods.c)

${CFG_LIB}/video.o: video.c video.h ${CFG_HEADERS} ${HEADERS} | ${CFG_LIB}
	$(call compile, ${CFG_LIB}/video.o, video.c)

# binary files
${U2BIN}/u2cfg: ${CFG_LIB}/u2cfg.o ${CFG_LIBS} ${LIBS} ${RES}/config.res | ${U2BIN}
	$(call link, ${U2BIN}/u2cfg, ${CFG_LIB}/u2cfg.o ${CFG_LIBS} ${LIBS}, ${RES}/config.res)

${U3BIN}/u3cfg: ${CFG_LIB}/u3cfg.o ${CFG_LIBS} ${LIBS} ${RES}/config.res | ${U3BIN}
	$(call link, ${U3BIN}/u3cfg, ${CFG_LIB}/u3cfg.o ${CFG_LIBS} ${LIBS}, ${RES}/config.res)

${U5BIN}/u5cfg: ${CFG_LIB}/u5cfg.o ${CFG_LIBS} ${LIBS} ${RES}/config.res | ${U5BIN}
	$(call link, ${U5BIN}/u5cfg, ${CFG_LIB}/u5cfg.o ${CFG_LIBS} ${LIBS}, ${RES}/config.res)

# clean
clean:
	${RM} ${CFG_LIB}/*.o
	${RM} ${U2BIN}/u2cfg
	${RM} ${U3BIN}/u3cfg
	${RM} ${U5BIN}/u5cfg

# package
package: package_u2 package_u3 package_u5

package_u2: ${U2BIN}/u2cfg | ${U2PKG_BIN}
	${CP} ${U2BIN}/u2cfg ${U2PKG_BIN}/u2cfg${BINSUFFIX}

package_u3: ${U3BIN}/u3cfg | ${U3PKG_BIN}
	${CP} ${U3BIN}/u3cfg ${U3PKG_BIN}/u3cfg${BINSUFFIX}

package_u5: ${U5BIN}/u5cfg | ${U5PKG_BIN}
	${CP} ${U5BIN}/u5cfg ${U5PKG_BIN}/u5cfg${BINSUFFIX}

${U2PKG_BIN}:
	${MKDIR} ${U2PKG_BIN}

${U3PKG_BIN}:
	${MKDIR} ${U3PKG_BIN}

${U5PKG_BIN}:
	${MKDIR} ${U5PKG_BIN}

# generate default config file
gen_config_u2:
	cd ${U2PKG}; ${U2BIN}/u2cfg --gen-defaults
	
gen_config_u3:
	cd ${U3PKG}; ${U3BIN}/u3cfg --gen-defaults
	
gen_config_u5:
	