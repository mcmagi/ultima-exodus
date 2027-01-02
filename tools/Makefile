# directories
DIRS = common cfg tlk binpatch strtable
PACKAGE_DIRS = cfg binpatch

TARGETS = dos winnt linux linux-arm linux-arm64 macos macos-arm64
PACKAGE_TARGETS = winnt linux linux-arm linux-arm64 macos macos-arm64

%: FORCE
	# build icon resources
	TARGET=winnt make -C resources $@ || exit 1
	# compile dos, winnt, linux, and macos targets
	for i in ${DIRS}; do \
		if [ -d "$$i" ]; then \
		  	for j in ${TARGETS}; do \
				TARGET="$$j" make -C $$i $@ || exit 1; \
			done \
		fi \
	done
	# build shell script wrappers for linux
	TARGET=linux make -C script $@ || exit 1

package%: FORCE
	# package winnt (links dos as stub), linux, and macos targets
	for i in ${PACKAGE_DIRS}; do \
		if [ -d "$$i" ]; then \
		  	for j in ${PACKAGE_TARGETS}; do \
				TARGET="$$j" make -C $$i $@ || exit 1; \
			done \
		fi \
	done
	# install shell script wrappers
	TARGET=linux make -C script $@ || exit 1

gen_config%: FORCE
	# run winnt target to generate config file
	TARGET=winnt make -C cfg $@ || exit 1

Makefile: ;
FORCE: ;