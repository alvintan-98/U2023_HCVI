include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *EUT.err *EUT.uno *xml)

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi100/$(VI100_REVISION)/ \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/vi100/$(VI100_REVISION)/ \

LIBS:= -lVi100ConfigSupport \

include /vobs/lc-comp/cosmos/environment/make/eut.mk

# These cal files should be removed prior to running the EUT, to prevent test
# failures due to reading in obsolete cal files at unit test startup.  The EUT
# will create new, fresh cal files.  It is preferable to delete them during
# buildtest (as opposed to runtest), so we can be assured that parallel builds
# will always delete the cal files before running the EUT.
TEMP_CAL_FILES := $(wildcard $(LOCAL_DEST)/LTXC_PHX_VI100_SN0_Slot3.xml) \
	$(wildcard $(TEST_DEST)/LTXC_PHX_VI100_SN0_Slot3.xml) \

buildtest:: remove_cal_files

# FORCE forces the remove to be run every time.  It is defined in
# e_or_sut.mk
remove_cal_files: FORCE
	$(RM) -f $(TEMP_CAL_FILES)
