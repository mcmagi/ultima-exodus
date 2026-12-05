ROOT=../..
include ${ROOT}/Makefile.include

compile: ${U3BIN}/cga.drv ${U3BIN}/cgacomp.drv ${U3BIN}/ega.drv ${U3BIN}/vga.drv \
        ${U3BIN}/midpak.drv ${U3BIN}/nomidi.drv ${U3BIN}/sfx.drv ${U3BIN}/sfxtimed.drv ${U3BIN}/sfxtest.com

VIDDEPS=vidjmp.asm ../common/vidfile.asm vidfar.asm ../common/loadfile.asm \
    ../common/xchgs.asm ../common/memory.asm ../common/video/palette.asm ../common/video/cgacomp.asm \
	../common/video/cga.asm ../common/video/vga.asm

${U3BIN}/cga.drv: cga.asm cgacore.asm ${VIDDEPS} | ${U3BIN}
	${ASM} cga.asm ${U3BIN}/cga.drv

${U3BIN}/cgacomp.drv: cgacomp.asm cgacore.asm ${VIDDEPS} | ${U3BIN}
	${ASM} cgacomp.asm ${U3BIN}/cgacomp.drv

${U3BIN}/ega.drv: ega.asm ${VIDDEPS} | ${U3BIN}
	${ASM} ega.asm ${U3BIN}/ega.drv

${U3BIN}/vga.drv: vga.asm ${VIDDEPS} | ${U3BIN}
	${ASM} vga.asm ${U3BIN}/vga.drv

${U3BIN}/midpak.drv: midpak.asm | ${U3BIN}
	${ASM} midpak.asm ${U3BIN}/midpak.drv

${U3BIN}/nomidi.drv: nomidi.asm | ${U3BIN}
	${ASM} nomidi.asm ${U3BIN}/nomidi.drv

${U3BIN}/sfx.drv: sfx.asm sfxfar.asm sfxjmp.asm | ${U3BIN}
	${ASM} sfx.asm ${U3BIN}/sfx.drv

${U3BIN}/sfxtimed.drv: sfxtimed.asm sfxfar.asm sfxjmp.asm | ${U3BIN}
	${ASM} sfxtimed.asm ${U3BIN}/sfxtimed.drv

${U3BIN}/sfxtest.com: sfxtest.asm ../common/loadfile.asm ../common/xchgs.asm ../common/memory.asm ../launcher/timer.asm ../launcher/vector.asm | ${U3BIN}
	${ASM} sfxtest.asm ${U3BIN}/sfxtest.com

clean:
	rm -f ${U3BIN}/cga.drv
	rm -f ${U3BIN}/cgacomp.drv
	rm -f ${U3BIN}/ega.drv
	rm -f ${U3BIN}/vga.drv
	rm -f ${U3BIN}/midpak.drv
	rm -f ${U3BIN}/nomidi.drv
	rm -f ${U3BIN}/sfx.drv
	rm -f ${U3BIN}/sfxtimed.drv
	rm -f ${U3BIN}/sfxtest.com

package: package_u3

package_u3:
	cp -f ${U3BIN}/cga.drv ${U3PKG_UPGRADE}/CGA.DRV
	cp -f ${U3BIN}/cgacomp.drv ${U3PKG_UPGRADE}/CGACOMP.DRV
	cp -f ${U3BIN}/ega.drv ${U3PKG_UPGRADE}/EGA.DRV
	cp -f ${U3BIN}/vga.drv ${U3PKG_UPGRADE}/VGA.DRV
	cp -f ${U3BIN}/nomidi.drv ${U3PKG_UPGRADE}/NOMIDI.DRV
	cp -f ${U3BIN}/midpak.drv ${U3PKG_UPGRADE}/MIDPAK.DRV
	cp -f ${U3BIN}/sfx.drv ${U3PKG_UPGRADE}/SFX.DRV
	cp -f ${U3BIN}/sfxtimed.drv ${U3PKG_UPGRADE}/SFXTIMED.DRV
