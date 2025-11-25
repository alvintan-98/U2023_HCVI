include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *SUT.cpp)

CPPINCS := \
	-I/vobs/idrivers \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/at1x/$(AT1X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/at1x/$(AT1X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \

LIBS := \
	-lLTXC_PHX_AT1x \
	-lAT1xConfigSupport \
	-lInstrGeneric \
	-lCapWorker \

include /vobs/lc-comp/cosmos/environment/make/sut.mk

# These cal files should be removed prior to running the SUT, to prevent test
# failures due to reading in obsolete cal files at unit test startup.  The SUT
# will create new, fresh cal files.  It is preferable to delete them during
# buildtest (as opposed to runtest), so we can be assured that parallel builds
# will always delete the cal files before running the SUT.
TEMP_CAL_FILES := \
	$(wildcard $(LOCAL_DEST)/LTXC_PHX_AT1x*.xml) \
	$(wildcard $(LOCAL_DEST)/ICalSim*.xml) \
	$(wildcard $(TEST_DEST)/LTXC_PHX_AT1x*.xml) \
	$(wildcard $(TEST_DEST)/ICalSim*.xml) \

buildtest:: remove_cal_files

# FORCE forces the remove to be run every time.  It is defined in
# e_or_sut.mk
remove_cal_files: FORCE
	$(RM) -f $(TEMP_CAL_FILES)
