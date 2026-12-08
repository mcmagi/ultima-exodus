ROOT=../..
include ${ROOT}/Makefile.include

DEPS=core.asm interrupts.asm timer.asm vector.asm ../common/loadfile.asm \
    ../common/strcpy.asm

compile: ${U2BIN}/ultima2.com ${U3BIN}/u3launch.com ${U5BIN}/ultima5.com

${U2BIN}/ultima2.com: ultima2.asm ${DEPS} | ${U2BIN}
	${ASM} ultima2.asm ${U2BIN}/ultima2.com

${U3BIN}/u3launch.com: ultima3.asm ${DEPS} | ${U3BIN}
	${ASM} ultima3.asm ${U3BIN}/u3launch.com

${U5BIN}/ultima5.com: ultima5.asm | ${U5BIN}
	${ASM} ultima5.asm ${U5BIN}/ultima5.com

clean:
	${RM} ${U2BIN}/ultima2.com
	${RM} ${U3BIN}/u3launch.com
	${RM} ${U5BIN}/ultima5.com

package: package_u3

package_u2:
	${CP} ${U2BIN}/ultima2.com ${U2PKG}

package_u3:
	${CP} ${U3BIN}/u3launch.com ${U3PKG}/UPGRADE/U3LAUNCH.COM

package_u5:
	${CP} ${U5BIN}/ultima5.com ${U5PKG}
