ROOT=../..
include ${ROOT}/Makefile.include

compile: ${U3BIN}/ultima3.mod ${U3BIN}/sosaria.mod ${U3BIN}/umorea.mod ${U3BIN}/umoree.mod

${U3BIN}/ultima3.mod: ultima3.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} ultima3.asm ${U3BIN}/ultima3.mod

${U3BIN}/sosaria.mod: sosaria.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} sosaria.asm ${U3BIN}/sosaria.mod

${U3BIN}/umorea.mod: umorea.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} umorea.asm ${U3BIN}/umorea.mod

${U3BIN}/umoree.mod: umoree.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} umoree.asm ${U3BIN}/umoree.mod

clean:
	${RM} ${U3BIN}/ultima3.mod
	${RM} ${U3BIN}/sosaria.mod
	${RM} ${U3BIN}/umorea.mod
	${RM} ${U3BIN}/umoree.mod

package: package_u3

package_u3:
	${CP} ${U3BIN}/ultima3.mod ${U3PKG_UPGRADE}/ULTIMA3.MOD
	${CP} ${U3BIN}/sosaria.mod ${U3PKG_UPGRADE}/SOSARIA.MOD
	${CP} ${U3BIN}/umorea.mod ${U3PKG_UPGRADE}/UMOREA.MOD
	${CP} ${U3BIN}/umoree.mod ${U3PKG_UPGRADE}/UMOREE.MOD
