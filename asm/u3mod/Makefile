ROOT=../..
include ${ROOT}/Makefile.include

compile: ${U3BIN}/ultima3.mod ${U3BIN}/sosaria.mod ${U3BIN}/umawd.mod ${U3BIN}/ume.mod

${U3BIN}/ultima3.mod: ultima3.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} ultima3.asm ${U3BIN}/ultima3.mod

${U3BIN}/sosaria.mod: sosaria.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} sosaria.asm ${U3BIN}/sosaria.mod

${U3BIN}/umawd.mod: umawd.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} umawd.asm ${U3BIN}/umawd.mod

${U3BIN}/ume.mod: ume.asm modcore.asm modfar.asm modjmp.asm | ${U3BIN}
	${ASM} ume.asm ${U3BIN}/ume.mod

clean:
	rm -f ${U3BIN}/ultima3.mod
	rm -f ${U3BIN}/sosaria.mod
	rm -f ${U3BIN}/umawd.mod
	rm -f ${U3BIN}/ume.mod

package: package_u3

package_u3:
	cp -f ${U3BIN}/ultima3.mod ${U3PKG_UPGRADE}/ULTIMA3.MOD
	cp -f ${U3BIN}/sosaria.mod ${U3PKG_UPGRADE}/SOSARIA.MOD
	cp -f ${U3BIN}/umawd.mod ${U3PKG_UPGRADE}/UMAWD.MOD
	cp -f ${U3BIN}/ume.mod ${U3PKG_UPGRADE}/UME.MOD
