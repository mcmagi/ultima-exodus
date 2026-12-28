# directories
ROOT = ..
include ${ROOT}/Makefile.include

package_u2: ${U2PKG_SETUP}

package_u3: ${U3PKG_SETUP}

package_u5: ${U5PKG_SETUP}

${U2PKG_SETUP}: u2up.iss ${U2PKG}
	### creating U2 Upgrade setup installer
	$(call setup-compile, ${BUILD}, u2up.iss)

${U3PKG_SETUP}: u3up.iss ${U3PKG}
	### creating U3 Upgrade setup installer
	$(call setup-compile, ${BUILD}, u3up.iss)

${U5PKG_SETUP}: u5up.iss ${U5PKG}
	### creating U5 Upgrade setup installer
	$(call setup-compile, ${BUILD}, u5up.iss)
