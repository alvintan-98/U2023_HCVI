include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDServicesMultiWave

CPPSOURCES := $(wildcard ../registerLogicSimulation/*.cpp ../card/*.cpp ../type/*.cpp)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I. \
	-I../card \
	-I../independent \
	-I../registerLogicSimulation \
	-I../type \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \


CPPDEFS := \
	-D__WXGTK__ \
	-DDIAMOND_LINUX \
	-DLINUX \
	-DRHEL4 \
	-DDSIM_SIMULATION

CPPFLAGS += -Werror -Wall

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
