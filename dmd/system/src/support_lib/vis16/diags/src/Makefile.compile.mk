include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	CVIS16DiagTools.cpp \
	dcInterface.cpp \
	initVis16Cal.cpp \
	initVis16Diag.cpp \
	initVis16Ver.cpp \
	taskVis16Cal.cpp \
	taskVis16Diag.cpp \
	taskVis16Ver.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-I/vobs/dmd/system/src/support_lib/vis16/diags/include \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/diags \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/hpmeter \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/dmd/system/src/diags/common \
	-I$(XERCES_DIR)/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vars/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/source/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/src/include \
	-I. \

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

WOPTIONS := -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized -Wno-int-in-bool-context

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CPPOBJECTS)

