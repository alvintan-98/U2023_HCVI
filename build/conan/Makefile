include /vobs/lc-comp/cosmos/environment/make/base.mk
CONAN_EXE := /user/tools/linux/Development/conan/2.0/conan
CMAKE_EXE := /user/tools/linux/Development/cmake/3.27.0/bin/cmake
PACKAGES_DIR := /vobs/build/packages

PACKAGES := $(wildcard packages/*.cmake packages/*.mk.in)
ifeq "$(OS_NAME)" "CentOS_7.9.2009" # for building uxi2evxa on CentOS
export CONAN_PROFILE := C79_gcc11
export PATH := $(PYTHON3_DIR)/bin:/user/tools/linux/Development/cmake:/user/tools/linux/Development/nodejs/node-v18/bin:/user/tools/linux/Development/cern-slc/devtoolset-11/root/usr/bin:$(PATH)
else
export CONAN_PROFILE := default
export PATH := $(PYTHON3_DIR)/bin:/user/tools/linux/Development/cmake:$(PATH)
endif

$(PACKAGES_DIR)/done: static_cache/cache.sqlite3 conanfile.py symlink_deploy.py $(PACKAGES)
	$(CT) lspriv -do -other -invob $(VOBS)/build | grep $(VOBS)/build/conan/home/p | xargs rm -fr
	mkdir -p $(PACKAGES_DIR)
	cp static_cache/cache.sqlite3 home/p/cache.sqlite3
	chmod 755 home/p/cache.sqlite3
	env CONAN_HOME=$(shell pwd)/home $(CONAN_EXE) install . -pr:a $(CONAN_PROFILE) --deployer-folder=$(PACKAGES_DIR) -d symlink_deploy --format=json > install.json
	rm -fr build/Release/CMakeCache.txt
	$(CMAKE_EXE) --preset conan-release -DPACKAGES_DIR:STRING=$(PACKAGES_DIR) -DCONAN_PROFILE:STRING=$(CONAN_PROFILE)
	mkdir -p $(PACKAGES_DIR)
	$(CMAKE_EXE) --build --preset conan-release
	$(CMAKE_EXE) --install build/Release --component vobs
	touch $@

.PHONY: install_into_build
install_into_build: $(PACKAGES_DIR)/done CMakeLists.txt $(PACKAGES)
	$(CMAKE_EXE) --install build/Release --component build_arch_dest --prefix $(ARCH_DEST)
	$(CMAKE_EXE) --install build/Release --component build_target_dest --prefix $(TARGET_DEST)

prebuild:: install_into_build

.NO_CONFIG_REC: install_into_build
