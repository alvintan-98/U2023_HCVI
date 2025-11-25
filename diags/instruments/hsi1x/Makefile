include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

include /vobs/build/make/revisions.mk

UTSO := hsi1x_DCV.so

UNAFILES := hsi1x_cal.una  hsi1x_ck.una  hsi1x_vrf.una

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl

SD1_REGTEST := PHX_HSI2x_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp cal/*.cpp check/*.cpp common/*.cpp verify/*.cpp) \

CPPINCS := \
	-I/vobs/diags/include \
	-I/vobs/diags/instruments/hsi1x \
	-I/vobs/diags/libdiags/DcvUtils \
	-I$(GPIB_DIR) \
	-I /vobs/lc-comp/core \
	-I/vobs/release/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/hsix/$(HSI1X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/helios_sv3/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/helios_sv3/$(HSI1X_REVISION) \

LIBS := \
	-lInstrGeneric \
	-lDiagCommonSupport \
	-lHsixResourceConverter \
	-lHeliosSv3Support \
	-lHsixCalData \
	-lHsixCalDumper \
	-lGpibWrapper \
	-lusb-1.0 \
	-ldcv_optionscfg \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:=hsi1x

DIAGNOSTICS_REVISION := $(HSI1X_REVISION)

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/SD1_RegisterTest.o: $(SD1_REGTEST)

$(SD1_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) PHX_HSI2x

COPY_SOURCES := HSI1x_skew.set

COPY_DEST := $(ARCH_DEST)/unison/dcv/misc/hsi1x/$(HSI1X_REVISION)/$(COPY_SOURCES)

COPY_SOURCES_2 := HSI2x_PreEmphasis_Params.csv

COPY_DEST_2 := $(ARCH_DEST)/plugins/diagnostics/tasks/$(INSTDIR)/$(HSI1X_REVISION)/$(COPY_SOURCES_2)

prebuild:: $(COPY_DEST) $(COPY_DEST_2)

$(COPY_DEST): $(COPY_SOURCES)
	$(copy-file)

$(COPY_DEST_2): $(COPY_SOURCES_2)
	$(copy-file)

clean::
	$(RM) -f $(SD1_REGTEST)
