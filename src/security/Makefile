include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET  	:=
AR_TARGET 	:= stgcore_securityrt
LIB_DEST  	:= $(ARCH_NAME)/$(LIB)

CPPINCS := \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

OPTIMIZATION_LEVEL := -O3

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden
CXXFLAGS += -gsplit-dwarf -Wa,-L -fPIE

CPPSOURCES := Damage.cpp Debugger.cpp RemoteDebugPermissions.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
