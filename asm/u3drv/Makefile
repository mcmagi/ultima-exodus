ROOT=../..
include ${ROOT}/Makefile.include

compile: ${U3BIN}/cga.drv ${U3BIN}/cgacomp.drv ${U3BIN}/ega.drv ${U3BIN}/vga.drv \
        ${U3BIN}/midpak.drv ${U3BIN}/nomidi.drv ${U3BIN}/sfx.drv ${U3BIN}/sfxtimed.drv ${U3BIN}/sfxtest.com \
        ${U3BIN}/egatheme-c64.dat ${U3BIN}/egatheme-u4.dat ${U3BIN}/egatheme-u5.dat

VIDDEPS=vidjmp.asm gfxcore.asm ../common/vidfile.asm vidfar.asm ../common/loadfile.asm \
    ../common/xchgs.asm ../common/memory.asm ../common/video/palette.asm ../common/video/cgacomp.asm \
	../common/video/cga.asm ../common/video/vga.asm

${U3BIN}/cga.drv: cga.asm cgacore.asm ${VIDDEPS} | ${U3BIN}
	${ASM} cga.asm ${U3BIN}/cga.drv

${U3BIN}/cgacomp.drv: cgacomp.asm cgacore.asm ${VIDDEPS} | ${U3BIN}
	${ASM} cgacomp.asm ${U3BIN}/cgacomp.drv

${U3BIN}/ega.drv: ega.asm vgacore.asm ${VIDDEPS} | ${U3BIN}
	${ASM} ega.asm ${U3BIN}/ega.drv

${U3BIN}/vga.drv: vga.asm vgacore.asm ${VIDDEPS} | ${U3BIN}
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

${U3BIN}/egatheme-c64.dat: egatheme-c64.asm | ${U3BIN}
	${ASM} egatheme-c64.asm ${U3BIN}/egatheme-c64.dat

${U3BIN}/egatheme-u4.dat: egatheme-u4.asm | ${U3BIN}
	${ASM} egatheme-u4.asm ${U3BIN}/egatheme-u4.dat

${U3BIN}/egatheme-u5.dat: egatheme-u5.asm | ${U3BIN}
	${ASM} egatheme-u5.asm ${U3BIN}/egatheme-u5.dat

clean:
	${RM} ${U3BIN}/cga.drv
	${RM} ${U3BIN}/cgacomp.drv
	${RM} ${U3BIN}/ega.drv
	${RM} ${U3BIN}/vga.drv
	${RM} ${U3BIN}/midpak.drv
	${RM} ${U3BIN}/nomidi.drv
	${RM} ${U3BIN}/sfx.drv
	${RM} ${U3BIN}/sfxtimed.drv
	${RM} ${U3BIN}/sfxtest.com
	${RM} ${U3BIN}/egatheme-c64.dat
	${RM} ${U3BIN}/egatheme-u4.dat
	${RM} ${U3BIN}/egatheme-u5.dat

package: package_u3

package_u3:
	${CP} ${U3BIN}/cga.drv ${U3PKG_UPGRADE}/CGA.DRV
	${CP} ${U3BIN}/cgacomp.drv ${U3PKG_UPGRADE}/CGACOMP.DRV
	${CP} ${U3BIN}/ega.drv ${U3PKG_UPGRADE}/EGA.DRV
	${CP} ${U3BIN}/vga.drv ${U3PKG_UPGRADE}/VGA.DRV
	${CP} ${U3BIN}/nomidi.drv ${U3PKG_UPGRADE}/NOMIDI.DRV
	${CP} ${U3BIN}/midpak.drv ${U3PKG_UPGRADE}/MIDPAK.DRV
	${CP} ${U3BIN}/sfx.drv ${U3PKG_UPGRADE}/SFX.DRV
	${CP} ${U3BIN}/sfxtimed.drv ${U3PKG_UPGRADE}/SFXTIMED.DRV
	${CP} ${U3BIN}/egatheme-c64.dat ${U3PKG_UPGRADE}/EGATHEME.C64/GFX.DAT
	${CP} ${U3BIN}/egatheme-u4.dat ${U3PKG_UPGRADE}/EGATHEME.U4/GFX.DAT
	${CP} ${U3BIN}/egatheme-u5.dat ${U3PKG_UPGRADE}/EGATHEME.U5/GFX.DAT
