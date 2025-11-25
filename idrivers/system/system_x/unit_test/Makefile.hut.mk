include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	TestSystemXABusHUT.cpp \
	TestSystemXDmmHUT.cpp \
	TestSystemXSeqHUT.cpp \
	TestSystemXSyncRefHUT.cpp \
	TestSystemXSysHUT.cpp \
	TestSystemXSdmlHUT.cpp \
	TestSystemXHUT.cpp \
	TestSystemXSdmlFxhsHUT.cpp \
	TestSystemXHUT.cpp \
	TestSystemXSyncSharedHUT.cpp

UTSO_SOURCES := \
	TestSystemXABusLIB.cpp \
	TestSystemXDmmLibHUT.cpp \
	TestSystemXSeqLibHUT.cpp \
	TestSystemXSyncRefLibHUT.cpp \
	TestSystemXSysLibHUT.cpp \
	TestSystemXSdmlLibHUT.cpp \
	TestSystemXLibHUT.cpp \
	TestSystemXSdmlFxhsLibHUT.cpp \
	TestSystemXLibHUT.cpp \
	TestSystemXSyncSharedLibHUT.cpp

COPY_FILES := $(wildcard *HUT.qfc *.err *HUT.una *HUT.uno *Pattern.uno *.upf) README.txt

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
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
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/methods/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
