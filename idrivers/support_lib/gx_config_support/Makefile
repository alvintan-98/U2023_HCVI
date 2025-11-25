include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos/ \
	-isystem $(BOOST_DIR)/include \

CPPSOURCES:= $(wildcard */*.cpp)

TARGET:= gx_config_support

LIBS:= -lPhxInfrastruc -lCoreLib -lTesterBus -lCosmLib

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
