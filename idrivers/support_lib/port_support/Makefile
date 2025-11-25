include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos/ \

TARGET:= port_support

LIBS:= -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

