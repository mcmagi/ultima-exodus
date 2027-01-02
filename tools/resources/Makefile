ROOT=../..
include ${ROOT}/Makefile.include

compile: ${RES}/config.res ${RES}/upgrade.res

${RES}:
	${MKDIR} ${RES}

# transform svgs into icons
${RES}/config.ico: config.svg | ${RES}
	$(call magick, ${RES}/config.ico, config.svg)

${RES}/upgrade.ico: upgrade.svg | ${RES}
	$(call magick, ${RES}/upgrade.ico, upgrade.svg)

# resource files: includes icons for linkage
${RES}/config.res: config.rc ${RES}/config.ico | ${RES}
	$(call res-compile, ${RES}/config.res, config.rc)

${RES}/upgrade.res: upgrade.rc ${RES}/upgrade.ico | ${RES}
	$(call res-compile, ${RES}/upgrade.res, upgrade.rc)

clean:
	${RM} ${RES}/config.res ${RES}/upgrade.res
	${RM} ${RES}/config.ico ${RES}/upgrade.ico
