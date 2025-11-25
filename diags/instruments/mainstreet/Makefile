include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := mainstreet_DCV.so

CPPSOURCES := $(wildcard *.cpp */*.cpp)

CPPINCS := \
    -I/vobs/diags/libdiags/DcvUtils \
	-I/user/tools/linux/Development/gsl/v1.9/2.6.32/i686/include \
	-I/vobs/diags/instruments/mainstreet \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../config/optional/PHX/lbrd_mainstreet/$(IDRIVERS_REVISION) \


LIBS := \
	-lInstrGeneric \
	-lDiagCommonSupport \
	-lLTXC_PHX_MAINSTREET 

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk
