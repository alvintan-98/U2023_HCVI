include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := \
	DeviceSafeStateCheckSUT.cpp \

TEST_EXES := \
	DeviceSafeStateCheckSUT.ut \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/cbit/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/vi/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/dsp/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/tmu/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/serdes/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/cbit/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/vi/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/dsp/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/tmu/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/serdes/apps/$(IDRIVERS_REVISION) \

LIBS := \
	-ldigital \
	-lcbit \
	-lvi \
	-ldsp \
	-ltmu \
	-lserdes \

COPY_FILES := \
	$(wildcard *.una) \
	$(wildcard *.err) \
	unison_config \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk

