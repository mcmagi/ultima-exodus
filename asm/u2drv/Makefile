ROOT=../..
include ${ROOT}/Makefile.include

compile: ${U2BIN}/cga.drv ${U2BIN}/cgacomp.drv ${U2BIN}/ega.drv

VIDDEPS=vidjmp.asm ../common/vidfile.asm vidfar.asm ../common/loadfile.asm \
    ../common/memory.asm ../common/video/cga.asm ../common/video/vga.asm \
	../common/video/cgacomp.asm ../common/video/palette.asm

${U2BIN}/cga.drv: cga.asm cgacore.asm ${VIDDEPS} | ${U2BIN}
	${ASM} cga.asm ${U2BIN}/cga.drv

${U2BIN}/cgacomp.drv: cgacomp.asm cgacore.asm ${VIDDEPS} | ${U2BIN}
	${ASM} cgacomp.asm ${U2BIN}/cgacomp.drv

${U2BIN}/ega.drv: ega.asm ${VIDDEPS} | ${U2BIN}
	${ASM} ega.asm ${U2BIN}/ega.drv

clean:
	${RM} ${U2BIN}/cga.drv
	${RM} ${U2BIN}/cgacomp.drv
	${RM} ${U2BIN}/ega.drv

package: package_u2

package_u2:
	${CP} ${U2BIN}/cga.drv ${U2PKG}
	${CP} ${U2BIN}/cgacomp.drv ${U2PKG}
	${CP} ${U2BIN}/ega.drv ${U2PKG}
