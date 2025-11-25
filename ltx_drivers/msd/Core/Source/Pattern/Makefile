include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := MsdPattern

CPPSOURCES := \
	LowSpeedModeData.cpp \
	MatchWord.cpp \
	DDTypes.cpp \
	SourceFile.cpp \
	PatternInfo.cpp \
	ChannelData.cpp \
	Label.cpp \
	PTDI.cpp \
	PTDIList.cpp \
	Pin.cpp \
	PinList.cpp \
	ChannelMap.cpp \
	ChannelMapList.cpp \
	PinState.cpp \
	PinStateList.cpp \
	TimingSet.cpp \
	TimingSetList.cpp \
	CondArg.cpp \
	VectorReference.cpp \
	VectorReferenceList.cpp \
	VectorLabel.cpp \
	VectorLabelList.cpp \
	PatternLabel.cpp \
	ScanLabel.cpp \
	WaveType.cpp \
	WaveTypeList.cpp \
	WaveForm.cpp \
	WaveFormList.cpp \
	PatternHeader.cpp \
	VectorData.cpp \
	DataSendControl.cpp \
	DataAcquireControl.cpp \
	AsyncronousSendControl.cpp \
	ControlFlags.cpp \
	TsetReference.cpp \
	InstTriggerCommand.cpp \
	SyncBusCommand.cpp \
	ModeState.cpp \
	FlagState.cpp \
	WaveTypeControl.cpp \
	WaveFormControl.cpp \
	ExtMicroCode.cpp \
	ExtMicroCodeList.cpp \
	ExtMicroCodeBlock.cpp \
	NumericArg.cpp \
	OpCode.cpp \
	Vector.cpp \
	Sect.cpp \
	VectorBlock.cpp \
	ScanVector.cpp \
	ScanVectorList.cpp \
	ScanPattern.cpp \
	ScanPatternList.cpp \
	Pattern.cpp \
	PatternList.cpp \
	SharedPatternData.cpp \
	DSPSendControl.cpp \
	PatternExecMode.cpp \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/Core/Include \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
	-fno-builtin \

CPPDEFS := \
	-pthread \
	-DHOME_COMPILE \
	-DLINUX_TARGET \
	\

LDFLAGS += \
	-pthread \
	-Wl,-rpath='$$ORIGIN' \

LIBS := \
	-lMsdClassUtils \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
