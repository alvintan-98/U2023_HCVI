include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := \
	PatSetupSupportTest.cpp \
	LevelsSupportTest.cpp \
	UTLEventStateTest.cpp \
	UTLMTDPatAllocatorTest.cpp \
	UDSDiagSupportSUT.cpp \
	TestProgramSection.cpp \
	BurstLoaderSupportTest.cpp \
	UTLModelSupportLicensingTest.cpp

TEST_EXES	:= \
	PatSetupSupportTest.ut \
	TestProgramSection.ut \
	UTLEventStateTest.ut \
	UTLMTDPatAllocatorTest.ut \
	LevelsSupportTest.ut  \
	UDSDiagSupportSUT.ut \
	BurstLoaderSupportTest.ut \
	UTLModelSupportLicensingTest.ut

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


CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB

UTSO_SOURCES := UDSDiagSupportLib.cpp

COPY_FILES := $(wildcard *.err *.uno *.uno.gz *.una) unison_config 


LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \

LIBS := \
	-ldigital

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
