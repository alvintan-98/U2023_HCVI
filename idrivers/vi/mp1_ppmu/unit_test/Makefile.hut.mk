include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES :=  viMp1PpmuHUT.cpp viMp1PpmuGlitchNoLoad.cpp viMp1PpmuGlitchWithLoad.cpp viMp1MultiSitesHUT.cpp
UTSO_SOURCES := viMp1PpmuHUTLIB.cpp viMp1PpmuGlitchNoLoadLIB.cpp viMp1PpmuGlitchWithLoadLIB.cpp viMp1MultiSitesHUTLIB.cpp
COPY_FILES := viMp1PpmuHUT.qfc viMp1PpmuHUT.una viMp1PpmuGlitchNoLoad.una viMp1PpmuGlitchWithLoad.una viMp1MultiSitesHUT.una README.txt

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DPHASE_EXEC_TOOLS -DDIAMOND_LINUX

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/source/{bifsinclude \
	-I/vobs/source/idriversinclude \
	-I/vobs/source/objectsinclude \
	-I/vobs/source/sysinclude \
	-I/vobs/source/vars}/include \
	-I/vobs/source/include/user \
	-I/vobs/source/{bifsinclude/user \
	-I/vobs/source/idriversinclude/user \
	-I/vobs/source/objectsinclude/user \
	-I/vobs/source/sysinclude/user \
	-I/vobs/source/vars}/include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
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
	-I/vobs/dmd/system/include/RFClient \
	-I/vobs/dmd/system/include/analog/dmsiacp/dmsacpInstType/dmsacpInstTypeSub \
	-I/vobs/dmd/system/include/analog/dmsiawg/dmsawgInstType/dmsawgInstTypeSub \
	-I/vobs/dmd/distribution/qa_tools/XMLWriter/include \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/distribution/PciAccess/include \
	-I/vobs/dmd/distribution/PciAccess/samples/shared \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/methods/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \

UTSO_LIBS := -lxerces-c

include /vobs/lc-comp/cosmos/environment/make/hut.mk
