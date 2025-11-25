include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
ADDON:= wdsp_dig

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/$(ADDON)/$(RF_REVISION)
TARGET:= WDSPDIGSupport

CPPDEFS := #-DC_PLUSPLUS -DWDSP_ENABLE_REGION_TIMER_USAGE

CPPINCS := \
  -I/vobs/idrivers \
  -I/vobs/idrivers/include \
  -I/vobs/lc-comp \
  -I/vobs/lc-comp/core \
  -I/vobs/lc-comp/cosmos \
  -I/vobs/ltx_mtp \
  -I/vobs/ltx_ui \
  -I/vobs/src \
  -I/vobs/src/include \
  -I/vobs/sys/include \
  -I/vobs/objects/include/dev \

LIBPATHS += \
  -Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS += \
  -lCosmLib \
  -lCoreLib \
  -lTesterBus \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
