include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	GXScanSetupTestSUT.cpp

LIBS:= $(LIBS) -lgx_digital_support

COPY_FILES := \
	unison_config \
	GXScanSetupTestSUT.una

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
