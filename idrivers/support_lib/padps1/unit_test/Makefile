include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES:= $(wildcard *SUT.cpp)

CPPINCS:= \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/padps1/$(PADPS1_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/padps1/$(PADPS1_REVISION) \

LIBS:= -lCosmLib -lTesterBus -lpadps1Support -lInstrGeneric -lCapWorker

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk

# These cal files should be removed prior to running the SUT, to prevent test
# failures due to reading in obsolete cal files at unit test startup.  The SUT
# will create new, fresh cal files.  It is preferable to delete them during
# buildtest (as opposed to runtest), so we can be assured that parallel builds
# will always delete the cal files before running the SUT.
TEMP_CAL_FILES:= \
	$(wildcard $(LOCAL_DEST)/LTXC_PADPS1*.xml) \
	$(wildcard $(LOCAL_DEST)/ICalSim*.xml) \
	$(wildcard $(TEST_DEST)/LTXC_PADPS1*.xml) \
	$(wildcard $(TEST_DEST)/ICalSim*.xml) \

buildtest:: remove_cal_files

# FORCE forces the remove to be run every time.  It is defined in
# e_or_sut.mk
remove_cal_files: FORCE
	$(RM) -f $(TEMP_CAL_FILES)
