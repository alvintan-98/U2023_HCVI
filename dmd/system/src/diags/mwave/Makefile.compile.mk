include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	CMultiWaveDiagTools.cpp \
	dcInterface.cpp \
	initMultiWaveCal.cpp \
	initMultiWaveDiag.cpp \
	taskMultiWaveACDiag.cpp \
	taskMultiWaveCalibrationDiag.cpp \
	taskMultiWaveDCDiag.cpp \
	taskMultiWaveDiag.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/src/multiWaveEight/type \
	-I/vobs/dmd/system/src/multiWaveEight/card \
	-I/vobs/dmd/system/src/multiWaveEight/independent \
	-I/vobs/dmd/system/include/diags \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/diags/vis16 \
	-I/vobs/dmd/system/include/diags/mwave \
	-I/vobs/dmd/system/include/hpmeter \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/dc \
	-I$(XERCES_DIR)/include \
	-I/vobs/diags/include \
	-I/vobs/diags/libdiags/thctl_DcvPmu \
	-I/vobs/diags/common/DcvPmu \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/src/include \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/diags \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DADC_9_TO_10_5_CHANGE

CPPFLAGS += -Werror

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

WOPTIONS := -Wno-parentheses -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CPPOBJECTS)

