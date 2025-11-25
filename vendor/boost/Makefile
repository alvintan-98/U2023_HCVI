include $(dt)/UTL_CM.mk

ifdef LTX_CCXX_COMPILER
GCC := $(LTX_CCXX_COMPILER)
else
GCC := g++4
endif

BOOST_VERSION ?= 1.42.0

GCC_VERSION = $(shell $(GCC) --version | head -1 | cut -d ' ' -f 3)

SYSTEM_TYPE = $(shell uname)
KERNEL_REV = $(shell uname -r)
TARBALL_DIR = /vobs/vendor/boost/precompiled_tarballs/
INSTALL_DIR = /vobs/vendor/boost/install/


TARBALL_NAME = boost-$(BOOST_VERSION)_gcc-$(GCC_VERSION)_$(SYSTEM_TYPE)-$(KERNEL_REV).tar.bz2
TARBALL_PATH = $(TARBALL_DIR)/$(TARBALL_NAME)


lib1: $(INSTALL_DIR)/file_list


$(INSTALL_DIR)/file_list: $(TARBALL_PATH)
	$(untar)
	ls -lR $(@D) > $@

install_lib1: lib1


# Do nothing for other rules
%:: ;

define untar
	-rm -rf $(@D)
	mkdir $(@D)
	tar -xjf $< -C $(@D)
endef
