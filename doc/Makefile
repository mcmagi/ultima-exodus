# directories
ROOT = ..
include ${ROOT}/Makefile.include

all: package

### package build targets ###

package: package_u2 package_u3 package_u5

package_u2: FORCE
	echo "Packaging Documentation for U2"
	${CPDIR} ${DOC}/u2notes/* ${U2PKG}

package_u3: FORCE
	echo "Packaging Documentation for U3"
	${CPDIR} ${DOC}/u3notes/* ${U3PKG}

package_u5: FORCE
	echo "Packaging Documentation for U5"
	${CPDIR} ${DOC}/u5notes/* ${U5PKG}

FORCE: ;
