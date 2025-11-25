include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON:= mmw_slot

UTSO := $(ADDON)_DCV.so

CPPSOURCES := $(wildcard *.cpp */*.cpp)

LIBS := \
	-lDiagCommonSupport \
	-lpthread \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \

CPPINCS := \
	-I/vobs/idrivers/ \
	-I/vobs/lc-comp/core/ \
	-I/vobs/lc-comp/cosmos/ \

UNAFILES:= \
  $(ADDON)_ck.una \
#  $(ADDON)_cal.una \
#  $(ADDON)_vrf.una \

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk




