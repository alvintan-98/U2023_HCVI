include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *SUT.cpp)
UTSO_SOURCES :=

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/d96 \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

CPPDEFS := -DSTAGE=3 -DDIAMOND_LINUX

LIBPATHS := \
        -L/vobs/release/$(ARCH_NAME)/idrivers/digital/apps \
        -Wl,-rpath=/vobs/release/$(ARCH_NAME)/idrivers/digital/apps \
        -L/vobs/release/$(ARCH_NAME)/$(LIB) \
        -Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
        -L$(XERCES_DIR)/$(LIB) \
        -Wl,-rpath=$(XERCES_DIR)/$(LIB) \


LIBS := -ld96_digital_support -lutl_digital -lxerces-c


COPY_FILES :=

include /vobs/lc-comp/cosmos/environment/make/sut.mk

