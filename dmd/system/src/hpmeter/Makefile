include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDDmm

CPPSOURCES := \
	CSCHP34401AMeter.cpp \
	CSCVersionHpmeter.cpp \
	CSCDMMService.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/hpmeter \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/ \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include/ \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/ \
	-I/vobs/source/include/user \
	-I/vobs/source/include/dev \
	-I/vobs/src/include/ \
	-I/vobs/objects/include/ \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/bifs/include/ \
	-I/vobs/bifs/include/user \
	-I/vobs/bifs/include/dev \
	-I/vobs/lc-comp/core/testerbus/manager/


CPPDEFS := -DDIAMOND_LINUX -DDEBUG_MODE
CPPFLAGS += -Werror

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := \
	-lDMDcscCommon \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

