include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDEEPROM

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/device \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib/time \


CPPDEFS := -DDIAMOND_LINUX -DRHEL4
CPPFLAGS += -Werror -Wall -fnon-call-exceptions

LIBS := \
	-lDMDcscCommon \
	-lDMDDevice \
	-lTesterBus \
	-lInstrGeneric \

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
