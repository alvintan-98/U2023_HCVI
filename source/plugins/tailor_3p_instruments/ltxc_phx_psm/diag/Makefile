include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := libpsm_dcv_lib.so

UNAFILES:= 

CPPSOURCES := \
    $(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp) \

CPPINCS := \
    -I/vobs/diags/instruments/pd1 \
    -I/vobs/diags \
    -I/vobs/idrivers \
    -I/vobs/idrivers/config \
    -I/vobs/lc-comp \
    -I/vobs/lc-comp/core/testerbus \
	-I/$(ARCH_DEST)/$(LIB) \
	-I/$(ARCH_DEST)/plugins/generic/required/psm/$(PSM_REVISION)/include \
    -I/vobs/objects \
	-I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_psm/adriver \
    -I/vobs/sys \
    -I/vobs/vars

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/generic/required/psm/$(PSM_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../generic/required/psm/$(PSM_REVISION) \


LIBS := \
    -lDcvApi \
    -lDiagCommonSupport \
    -lpthread \
    -lTesterBus \
    -lInstrGeneric \
    -lDCVDatalog \
    -lpsm \
    -lPhxTailorInfra \
    -lgx_digital_support \
    -lGX1DiagPatternLoader \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

NO_UNA_GEN := 0

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

INSTDIR := psm
DIAGNOSTICS_REVISION := $(PSM_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

CSV_DEST := \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(PSM_REVISION)/, DDIF_POGO_ring_pinout.csv) \

$(XML_INSTALL_DIR)/$(INSTDIR)/$(PSM_REVISION)/%.csv: %.csv
	$(copy-file)

prebuild:: $(CSV_DEST)

clean::
	$(RM) -df $(CSV_DEST)
