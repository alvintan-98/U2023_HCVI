include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *SUT.cpp)

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include/vis72 \
	-I/vobs/idrivers/config/phx_vis72 \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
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
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/vis72/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/vis72/$(IDRIVERS_REVISION) \

LIBS := -lLTXC_PHX_PMVIx -lInstrGeneric

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk

# These cal files should be removed prior to running the SUT, to prevent test
# failures due to reading in obsolete cal files at unit test startup.  The SUT
# will create new, fresh cal files.  It is preferable to delete them during
# buildtest (as opposed to runtest), so we can be assured that parallel builds
# will always delete the cal files before running the SUT.
TEMP_CAL_FILES := $(wildcard $(LOCAL_DEST)/LTXC_PHX_VIS72*.xml) \
	$(wildcard $(LOCAL_DEST)/ICalSim*.xml) \
	$(wildcard $(TEST_DEST)/LTXC_PHX_VIS72*.xml) \
	$(wildcard $(TEST_DEST)/ICalSim*.xml) \

buildtest:: remove_cal_files

# FORCE forces the remove to be run every time.  It is defined in
# e_or_sut.mk
remove_cal_files: FORCE
	$(RM) -f $(TEMP_CAL_FILES)

