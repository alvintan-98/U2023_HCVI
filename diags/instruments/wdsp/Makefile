include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON:= wdsp

UTSO := $(ADDON)_DCV.so

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
WDSP_REGTEST := check/WDSP_RegTest.h


CPPSOURCES := $(wildcard *.cpp */*.cpp)

LIBPATHS += \
  -L$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \
  -Wl,-rpath='$$ORIGIN'/../../../../support/wdsp_dig/$(RF_REVISION) \

LIBS := \
  -lDiagCommonSupport \
  -lpthread \
  -lTesterBus \
  -lInstrGeneric \
  -lDCVDatalog \
  -lWDSPDIGSupport \
	-lRssgs \

CPPINCS := \
  -I/vobs/diags/ \
  -I/vobs/idrivers/ \
  -I/vobs/lc-comp/core/ \
  -I/vobs/lc-comp/cosmos/ \
  -I/vobs/objects/ \
  -I/vobs/vars/ \
  -I/vobs/sys/ \
  -I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/testscape\
	-I$(RSSGS_DIR)/InstrumentDriver \

UNAFILES:= \
  $(ADDON)_ck.una \
  $(ADDON)_vrf.una \
#  $(ADDON)_cal.una \

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

WOPTIONS := -Wno-sign-compare

DIAGNOSTICS_REVISION := $(RF_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

COPY_SOURCES := \
  WDSP_Cal_FocusedFrequencyFile.csv \
  WDSP_Ver_FocusedFrequencyFile.csv \
  WDSP_CalChk_FocusedFrequencyFile.csv \
  WDSP_Cal_FocusedFrequencyFile_Dmdx.csv \
  WDSP_Ver_FocusedFrequencyFile_Dmdx.csv \
  WDSP_CalChk_FocusedFrequencyFile_Dmdx.csv 

COPY_DEST := \
	$(ARCH_DEST)/plugins/diagnostics/tasks/$(ADDON)/$(RF_REVISION)/

COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES))

prebuild:: $(COPY_DEST_FILES)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

$(LOCAL_DEST)/check/WDSP_RegisterTest.o: $(WDSP_REGTEST)

$(WDSP_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) WDSP_DIG -o $@

clean::
	$(RM) -f $(WDSP_REGTEST)
