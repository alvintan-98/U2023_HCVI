include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := pd1_DCV.so

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl

PD1_REGTEST := PHX_PD1_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp) \

CPPINCS := \
	-I/vobs/diags/instruments/pd1 \
	-I/vobs/idrivers/config \
	-I/vobs/lc-comp/core/testerbus \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/system/diag \

LIBS := \
	-lDiagCommonSupport \
	-lpthread \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

DIAGNOSTICS_REVISION := $(PIXEL_REVISION)

UNAFILES := pd1_cal.una  pd1_ck.una  pd1_vrf.una

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/PD1_RegisterTest.o: $(PD1_REGTEST)

$(PD1_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) PHX_PD1

clean::
	$(RM) -f $(PD1_REGTEST)
