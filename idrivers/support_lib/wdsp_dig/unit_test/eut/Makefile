include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := WDSPConfigSupportEUT.cpp WDSPDDSSupportEUT.cpp WDSPSupportEUT.cpp WDSPJESDSupportEUT.cpp WDSPADCSupportEUT.cpp

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS=1 -DDEBUG_BUILD -DPHASE_EXEC_TOOLS=1

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/source/bifs/include \
	-I/vobs/source/idrivers/include \
	-I/vobs/source/objects/include \
	-I/vobs/source/sys/include \
	-I/vobs/source/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/source/bifs/include/user \
	-I/vobs/source/idrivers/include/user \
	-I/vobs/source/objects/include/user \
	-I/vobs/source/sys/include/user \
	-I/vobs/source/vars/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cap \
	-I/vobs/lc-comp/stdf/lib/include \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
    -isystem $(BOOST_DIR)/include \

LIBPATHS += \
  -L$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/wdsp_dig/$(RF_REVISION) \

LIBS += \
  -lWDSPDIGSupport \
	-lInstrGeneric \

include /vobs/lc-comp/cosmos/environment/make/eut.mk

# These cal files should be removed prior to running the EUT, to prevent test
# failures due to reading in obsolete cal files at unit test startup.  The EUT
# will create new, fresh cal files.  It is preferable to delete them during
# buildtest (as opposed to runtest), so we can be assured that parallel builds
# will always delete the cal files before running the EUT.
TEMP_CAL_FILES := $(wildcard $(LOCAL_DEST)/LTXC_WDSP_SN0_Slot21.xml) \
	$(wildcard $(TEST_DEST)/LTXC_WDSP_SN0_Slot22.xml) \

buildtest:: remove_cal_files

# FORCE forces the remove to be run every time.  It is defined in
# e_or_sut.mk
remove_cal_files: FORCE
	$(RM) -f $(TEMP_CAL_FILES)

