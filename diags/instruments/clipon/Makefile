include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := clipon_DCV.so

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl

CLIPON_REGTEST := PHX_CLIPON_RegTest.h

CPPSOURCES := $(wildcard *.cpp check/*.cpp)

CPPINCS := \
	-I/vobs/diags/include \

LIBS := \
	-lInstrGeneric \
	-lDiagCommonSupport \
	-lDcvApi \
#	-lLTXC_PHX_MAINSTREET \

DIAGNOSTICS_REVISION := $(CLIPON_REVISION)
UNAFILES := clipon_ck.una
LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/CLIPON_RegisterTest.o: $(CLIPON_REGTEST)

$(CLIPON_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) PHX_CLIPON

clean::
	$(RM) -f $(CLIPON_REGTEST)

