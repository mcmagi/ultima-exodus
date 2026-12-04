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
	rm -f ${U3BIN}/ultima3.mod
	rm -f ${U3BIN}/sosaria.mod
	rm -f ${U3BIN}/umorea.mod
	rm -f ${U3BIN}/umoree.mod

package: package_u3

package_u3:
	cp -f ${U3BIN}/ultima3.mod ${U3PKG_UPGRADE}/ULTIMA3.MOD
	cp -f ${U3BIN}/sosaria.mod ${U3PKG_UPGRADE}/SOSARIA.MOD
	cp -f ${U3BIN}/umorea.mod ${U3PKG_UPGRADE}/UMOREA.MOD
	cp -f ${U3BIN}/umoree.mod ${U3PKG_UPGRADE}/UMOREE.MOD
