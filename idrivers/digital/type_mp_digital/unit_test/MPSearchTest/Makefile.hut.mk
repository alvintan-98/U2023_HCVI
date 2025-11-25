include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lmp_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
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
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/rtom \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/jobParser \
	-I/vobs/dmd/system/src/multiWaveEight/type/ \
	-I/vobs/dmd/system/src/multiWaveEight/card/ \
	-I/vobs/dmd/system/src/multiWaveEight/independent/ \
	-I/vobs/dmd/system/src/multiWaveEight/registerLogicSimulation/ \
	-I/vobs/dmd/system/src/rtom \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/CmdDataModel \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/device/regsim \
	-I/vobs/dmd/system/include/hpmeter \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/distribution/ni-visa/3.3/ni-usb/vxipnp/linux/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/RFClient \
	-I/vobs/dmd/system/include/analog/dmsiacp/dmsacpInstType/dmsacpInstTypeSub \
	-I/vobs/dmd/system/include/analog/dmsiawg/dmsawgInstType/dmsawgInstTypeSub \
	-I/vobs/dmd/distribution/qa_tools/XMLWriter/include \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/distribution/PciAccess/include \
	-I/vobs/dmd/distribution/PciAccess/include \
	-I/vobs/dmd/distribution/PciAccess/samples/shared \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/d96 \
	-I/vobs/idrivers/digital/global_dmd_digital \


COPY_FILES := $(wildcard *HUT.err *HUT.make *.qfc *.uno *HUT.una *.upf *unison_config) README.txt

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/hut.mk


