include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := UTLSupport

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/utl_support \
	-I$(XERCES_DIR)/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/source/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/lc-comp \
	-I. \


CPPDEFS := -DRHEL4 -DDIAMOND_LINUX -DLINUX -DCS_OS_LINUX

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := -lDMDServices -lDMDDevice

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

