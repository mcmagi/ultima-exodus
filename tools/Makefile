# directories
DIRS = common cfg tlk binpatch strtable
PACKAGE_DIRS = cfg binpatch

%: FORCE
	# build icon resources
	TARGET=winnt make -C resources $@ || exit 1; \
	# compile both dos and winnt targets
	for i in ${DIRS}; do \
		if [ -d "$$i" ]; then \
			#TARGET=local make -C $$i $@ || exit 1; \
			#TARGET=linux make -C $$i $@ || exit 1; \
			TARGET=dos make -C $$i $@ || exit 1; \
			TARGET=winnt make -C $$i $@ || exit 1; \
		fi \
	done || exit 1

package%: FORCE
	# package only winnt targets
	# (will link in dos as stub)
	for i in ${PACKAGE_DIRS}; do \
		if [ -d "$$i" ]; then \
			TARGET=winnt make -C $$i $@ || exit 1; \
		fi \
	done || exit 1

gen_config%: FORCE
	# run winnt target to generate config file
	TARGET=winnt make -C cfg $@ || exit 1

Makefile: ;
FORCE: ;