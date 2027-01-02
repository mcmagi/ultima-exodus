ROOT=../..
include ${ROOT}/Makefile.include

compile: ${UTILBIN}/u2cfg.sh ${UTILBIN}/u3cfg.sh ${UTILBIN}/u5cfg.sh \
	${UTILBIN}/u2up.sh ${UTILBIN}/u3up.sh ${UTILBIN}/u5up.sh

${UTILBIN}/u2cfg.sh: template.sh | ${UTILBIN}
	$(call replace, __TOOL__, u2cfg, template.sh, ${UTILBIN}/u2cfg.sh)
	$(call dos2unix, ${UTILBIN}/u2cfg.sh)

${UTILBIN}/u3cfg.sh: template.sh | ${UTILBIN}
	$(call replace, __TOOL__, u3cfg, template.sh, ${UTILBIN}/u3cfg.sh)
	$(call dos2unix, ${UTILBIN}/u3cfg.sh)

${UTILBIN}/u5cfg.sh: template.sh | ${UTILBIN}
	$(call replace, __TOOL__, u5cfg, template.sh, ${UTILBIN}/u5cfg.sh)
	$(call dos2unix, ${UTILBIN}/u5cfg.sh)

${UTILBIN}/u2up.sh: template.sh | ${UTILBIN}
	$(call replace, __TOOL__, u2up, template.sh, ${UTILBIN}/u2up.sh)
	$(call dos2unix, ${UTILBIN}/u2up.sh)

${UTILBIN}/u3up.sh: template.sh | ${UTILBIN}
	$(call replace, __TOOL__, u3up, template.sh, ${UTILBIN}/u3up.sh)
	$(call dos2unix, ${UTILBIN}/u3up.sh)

${UTILBIN}/u5up.sh: template.sh | ${UTILBIN}
	$(call replace, __TOOL__, u5up, template.sh, ${UTILBIN}/u5up.sh)
	$(call dos2unix, ${UTILBIN}/u5up.sh)

clean:
	${RM} ${UTILBIN}/u2cfg.sh
	${RM} ${UTILBIN}/u3cfg.sh
	${RM} ${UTILBIN}/u5cfg.sh
	${RM} ${UTILBIN}/u2up.sh
	${RM} ${UTILBIN}/u3up.sh
	${RM} ${UTILBIN}/u5up.sh

package: package_u2 package_u3 package_u5

package_u2: ${UTILBIN}/u2cfg.sh ${UTILBIN}/u2up.sh
	${CP} ${UTILBIN}/u2cfg.sh ${U2PKG}/u2cfg.sh
	${CP} ${UTILBIN}/u2up.sh ${U2PKG}/u2up.sh

package_u3: ${UTILBIN}/u3cfg.sh ${UTILBIN}/u3up.sh
	${CP} ${UTILBIN}/u3cfg.sh ${U3PKG}/u3cfg.sh
	${CP} ${UTILBIN}/u3up.sh ${U3PKG}/u3up.sh

package_u5: ${UTILBIN}/u5cfg.sh ${UTILBIN}/u5up.sh
	${CP} ${UTILBIN}/u5cfg.sh ${U5PKG}/u5cfg.sh
	${CP} ${UTILBIN}/u5up.sh ${U5PKG}/u5up.sh
