include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

BOARD_NAME := PHX_UCST
REG_TEST_FILE := $(BOARD_NAME)_RegTest.h

UTSO := libucst_dcv_lib.so

UNAFILES:= ucst_ck.una

CPPSOURCES := \
    $(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp) \

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
    -I/vobs/idrivers/config \
    -I/vobs/objects \
    -I/vobs/lc-comp/core/testerbus \
    -I/$(ARCH_DEST)/$(LIB) \
    -I/$(ARCH_DEST)/plugins/generic/optional/ucst/$(UCST_REVISION) \
	-I/$(ARCH_DEST)/plugins/diagnostics/required/tailor/ucst/$(UCST_REVISION)/include \
	-I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/diag/include \
	-I/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/adriver/ \

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/generic/required/ucst/$(UCST_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../generic/required/ucst/$(UCST_REVISION) \

LIBS := \
    -lDcvApi \
    -lDiagCommonSupport \
    -lpthread \
    -lTesterBus \
    -lInstrGeneric \
    -lDCVDatalog \
    -lucst \
    -lgx_digital_support \
    -lGX1DiagPatternLoader \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

INSTDIR := ucst
DIAGNOSTICS_REVISION := $(UCST_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

COPY_DEST := $(XML_INSTALL_DIR)/$(INSTDIR)/$(UCST_REVISION)

prebuild:: /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/diag/include/PHX_UCST.h

/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/diag/include/PHX_UCST.h: /vobs/idrivers/XDB/Phoenix/derived/registers/PHX_UCST.h
	$(copy-file)



XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl

prebuild:: $(COPY_DEST)/$(REG_TEST_FILE)

$(COPY_DEST)/$(REG_TEST_FILE): $(REG_TEST_FILE)
	$(copy-file)

$(REG_TEST_FILE):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) $(BOARD_NAME) -3pdi

clean::
	$(RM) -f $(COPY_DEST)/include/$(REG_TEST_FILE)
	$(RM) -f $(REG_TEST_FILE)



