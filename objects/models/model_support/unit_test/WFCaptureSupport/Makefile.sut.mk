include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := \
	WFCaptureSupportSUT.cpp

TEST_EXES	:=		WFCaptureSupportSUT.ut

CPPINCS := \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include/FX1 \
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
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \


LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \

LIBS := \
	-ldigital


CPPDEFS := -DFORCE -DPHASE_EXEC_LIB

COPY_FILES := \
	WFCaptureSupportSUT.una \
	WFCaptureSupportSUT.err \
	Pat_DR1111_1.uno \
	Pat_DR1111_2.uno \
	Pat_DR1122_1.uno \
	Pat_DR1122_2.uno \
	Pat_DR1122_3.uno \
	Pat_DR1122_4.uno \
	Pat_DR1122_5.uno \
	Pat_DR2211_1.uno \
	Pat_DR2288_1.uno \
	Pat_DR2288_2.uno \
	Pat_CENDLOOP.uno \
	unison_config \


.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
