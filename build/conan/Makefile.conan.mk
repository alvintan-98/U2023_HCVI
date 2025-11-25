include /vobs/lc-comp/cosmos/environment/make/base.mk

CONAN_EXE := /user/tools/linux/Development/conan/2.0/conan
CMAKE_EXE := /user/tools/linux/Development/cmake/3.27.0/bin/cmake
PACKAGES_DIR := /vobs/build/packages

export PATH := ${PYTHON3_DIR}/bin:/user/tools/linux/Development/cmake:$(PATH)

DT_PACKAGES_DIR := build_packages
BUILD_DIR := ${DT_PACKAGES_DIR}/build/Release

ifeq "$(OS_NAME)" "CentOS_7.9.2009" # for building uxi2evxa on CentOS
PRESET := C79_gcc11
else
PRESET := default
endif

PACKAGES := $(wildcard packages/*.cmake packages/*.mk.in)

${BUILD_DIR}: conanfile.py symlink_deploy.py ${PACKAGES}
	mkdir -p ${WORKING_DEST}/conan_packages/conan
	rm -fr ${DT_PACKAGES_DIR} home/p
	ln -s ${WORKING_DEST}/conan_packages ${DT_PACKAGES_DIR}
	ln -s ${WORKING_DEST}/conan_packages/conan home/p
	rm -f CMakeUserPresets.json
	rm -fr ${BUILD_DIR} ${PACKAGES_DIR} ${DT_PACKAGES_DIR}/install.json
	env CONAN_HOME=$(shell pwd)/home ${CONAN_EXE} install . -pr:a ${PRESET} --deployer-folder=${PACKAGES_DIR} -d symlink_deploy -of ${DT_PACKAGES_DIR} --format=json > ${DT_PACKAGES_DIR}/install.json
	${CMAKE_EXE} --preset conan-release -DPACKAGES_DIR:STRING=${PACKAGES_DIR}
	mkdir -p ${PACKAGES_DIR}
	${CMAKE_EXE} --build --preset conan-release
	touch $@

packages.mk: ${BUILD_DIR} packages.py
	./packages.py

.NO_CONFIG_REC: ${BUILD_DIR}

.NO_WINK_IN: packages.mk

prebuild:: packages.mk ${BUILD_DIR}
