include /vobs/lc-comp/cosmos/environment/make/base.mk
include packages.mk

CMAKE_EXE := /user/tools/linux/Development/cmake/3.27.0/bin/cmake
INSTALLED_PACKAGES_DIR := /vobs/release/installed_packages

${INSTALLED_PACKAGES_DIR}/%/version: packages/%.cmake
	rm -f $@
	mkdir -p $(dir $@)
	# Force an install then reinstall to make sure DO's get updated
	# as cmake appears to have no way to force make the files
	test -e build_packages/build/Release/install_manifest_$*.txt || ${CMAKE_EXE} --install build_packages/build/Release --component $*
	- sort -u build_packages/build/Release/install_manifest_$*.txt | xargs rm -f
	${CMAKE_EXE} --install build_packages/build/Release --component $*
	echo "${CONAN_PACKAGE_VERSION_$*}" > $@
	touch $@

PACKAGES_TO_INSTALL := $(patsubst %, ${INSTALLED_PACKAGES_DIR}/%/version, ${ENABLED_PACKAGES})

prebuild:: ${PACKAGES_TO_INSTALL}

