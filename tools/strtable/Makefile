ROOT=../..
include ${ROOT}/Makefile.include

LIB_DIR=${TOOLS_LIB}/strtable

COMMON_HEADERS=${COMMON}/File.h ${COMMON}/gendefs.h ${COMMON}/debug.h

COMMON_LIBS=${COMMON_LIB}/File.o ${COMMON_LIB}/debug.o

compile: ${UTILBIN}/strtable

${LIB_DIR}:
	${MKDIR} ${LIB_DIR}

# object files
${LIB_DIR}/strtable.o: strtable.c ${COMMON_HEADERS} | ${LIB_DIR}
	$(call compile, ${LIB_DIR}/strtable.o, strtable.c)

# binary files
${UTILBIN}/strtable: ${LIB_DIR}/strtable.o ${LIB_DIR} ${COMMON_LIBS} | ${UTILBIN}
	$(call link, ${UTILBIN}/strtable, ${LIB_DIR}/strtable.o ${COMMON_LIBS})

# clean
clean:
	${RM} ${LIB_DIR}/*.o
	${RM} ${UTILBIN}/strtable
