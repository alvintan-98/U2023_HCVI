include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := TestDctmHUT.cpp TestDctmExecuteDCSrcCalHUT.cpp DMDxTestDctmSmartMatrixHUT.cpp
UTSO_SOURCES := TestDctmLibHUT.cpp TestDctmExecuteDCSrcCalLib.cpp DMDxTestDctmSmartMatrixLib.cpp

COPY_FILES := TestDctmExecuteDCSrcCalLib.utso TestDctmLibHUT.utso DMDxTestDctmSmartMatrixLib.utso TestDctmHUT.una TestDctmExecuteDCSrcCalHUT.una DMDxTestDctmSmartMatrixHUT.una README.txt 

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/diags \
    -isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../../$(ARCH_NAME)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath-link=$(ARCH_DEST)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/$(LIB) \

LIBS := -lsystem -ldiags

UTSO_LIBS := -lsystem -ldiags

UTSO_LIBS += -L$(ARCH_DEST)/extm/ovi/lib -loem_g

include /vobs/lc-comp/cosmos/environment/make/hut.mk

