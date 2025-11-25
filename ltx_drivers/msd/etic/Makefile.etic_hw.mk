include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := msdETIC_hw

CPPSOURCES := \
	Fx.cpp \
	EVm_PatternLoad.cpp	\
	EVm_PatternExec.cpp	\
	Solaris/EVm_PatternExecEnv.cpp \
	EVm_Param.cpp \
	EVm_Clocks.cpp \
    EVm_TMU.cpp \
	EVm_TimeSet.cpp \
	EVm_Levels.cpp \
	EVm_Control.cpp \
	EVm_Trace.cpp \
	EVm_ETICTemplate.cpp \
	EVm_FailProc.cpp \
	EVm_InstrumentShadow.cpp \
	EVm_Exception.cpp \
	EVm_ChanMap.cpp \
	EVm_Iterator.cpp \
	EVm_Context.cpp \
	Solaris/EVm_Context.cpp \
	EVm_RegSend.cpp \
	EVm_Capture.cpp \
	EVm_SyncBus.cpp \
	EVm_Init.cpp \
	Solaris/EVm_WriteReg.cpp \
	Solaris/EVm_ChanMapImp.cpp \
	Solaris/EVm_ReadReg.cpp \
	Solaris/EVm_SystemReset.cpp \
	Solaris/EVm_BaselineInfo.cpp \
	FXSys/FXPatternMem.cpp \
	FXSys/FXPatSequence.cpp	\
	FXSys/FXCPM.cpp	\
	FXSys/FXDPM.cpp	\
	FXSys/FXPatternLoadData.cpp \
	FXSys/FXRegCache.cpp \
	FXSys/FXInstrumentShadow.cpp \
	FXSys/Solaris/FXDPMImp.cpp	\
	VirtualSlotTable.cpp \
	FXSys/MsdPatternLoader.cpp \
	FXSys/FXPatternShadow.cpp \
	FXSys/FXChannelShadow.cpp \
	FXSys/FXTmuShadow.cpp \
	FXSys/FXPECShadow.cpp \
	FXSys/FXSystemShadow.cpp \
	FXSys/FXRegSend.cpp \
	FXSys/FXCapture.cpp \
	FXSys/FXWaveMem.cpp \
	FXSys/FXWaveMemManager.cpp \
	FXSys/Solaris/FXCPMOverlay.cpp \
	EVm_PatternInterface.cpp \
	EVm_Profile.cpp \
	FXSys/FXPatSeqEntry.cpp \
	EVm_GDT.cpp \
    EVm_MSDI.cpp\
    GDT_FX1TMU.cpp \
	GDT_Hsio.cpp \
	GDT_HsioTx.cpp \
	GDT_HsioRx.cpp \

LIBS := \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \
	-ldl \
	-lovi_g \
	-lhvvi_g \
	-ldsphr_g \
	-lddp_g \
	-lhcovi_g \
	-ldighsb_g \
	-lawghsb_g \
	-lltxrfftw \
	-lltxfftw \
	-lqfvi_g \
	-loem_g \

LIBPATHS := \
	-L/usr/X11R6/lib \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/idrivers/ \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/ltx_drivers/msd/etic/FXSys \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/ltx_drivers/msd/Core/MemoryUtils \
	-I/vobs/ltx_mtp/mtplib \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/ltx_ui/evxa \
	-I/vobs/vars/include \
	-I/vobs/objects/include \
	-I/vobs/idrivers/include \
	-I/vobs/sys/include \
	-I/vobs/bifs \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/vars/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/idrivers/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include/user \
	-I/vobs/source/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-ISolaris \
	-IFXSys/Solaris \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/OemTester \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars  \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-fno-builtin \
	-fmessage-length=0 \
	-fpermissive \
	-fPIC


CPPDEFS := \
	-pthread \
	\
	-DTRIL \
	-DLINUX \
	-DLINUX_TARGET \
	-DENVISION \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB \
	-Dsun4 \
	-DFORCE \
	-DEXCLUDE_DATACORE \
	\
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \


# These XML files needs to be copied 

COPY_SOURCES := \
	FX1_ChannelPE.xml \
	FXHV_ChannelPE.xml \
	FXHS_ChannelPE.xml \
	FX1_PPMU.xml \
	FX_Timing.xml \
	FX1_TMU.xml \

COPY_DEST := $(TARGET_DEST)/common/gdt_support

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk

