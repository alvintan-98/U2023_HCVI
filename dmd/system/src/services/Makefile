include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDServices

CPPSOURCES := \
	BPMI2cInterfaceImp.cpp \
	BPMSpiInterfaceImp.cpp \
	BPMSpiRegCache.cpp \
	BpmSetupInterface.cpp \
	BpmVer1Setup.cpp \
	BpmVer2OneBucketSetup.cpp \
	BpmVer2NoThmbSetup.cpp \
	CSCOddBoardIdEeprom.cpp \
	CardImpBase.cpp \
	CBits.cpp \
	CSCDM_ChanData.cpp \
	CSCDM_CycData.cpp \
	CSCDM_DeltaData.cpp \
	CSCFPGAVersion.cpp \
	CInstrumentInfo.cpp \
	CInstrumentType.cpp \
	CSCFixtureCalTypes.cpp \
	CPPmuManager.cpp \
	CSCBitScramble.cpp \
	CSCBitScrambleRec.cpp \
	DPIN96CardImp.cpp \
	DPIN96FixtureCalLoader.cpp \
	DPIN96DCMScramble.cpp \
	DPIN96PlanetATE.cpp \
	DPIN96TGImpl.cpp \
	DPIN96TGFmtLogRam.cpp \
	DPIN96TGFsRam.cpp \
	DPIN96TGPerRam.cpp \
	DPIN96TGTsetRam.cpp \
	DPIN96Type.cpp \
	DPIN96VPM.cpp \
	DPIN96TempSensors.cpp \
	CSCRM_ServicesResMapInterfaceImpl.cpp \
	CInstrumentManager.cpp \
	DPS16Type.cpp \
	DPS16TypeHelper.cpp \
	DPS16CardImp.cpp \
	CSCDps16Eeprom.cpp \
	CSCDps16CalContainer.cpp \
	DIBUType.cpp \
	DIBUCardImp.cpp \
	DPSManager.cpp \
	CSCVFM.cpp \
	CSCVFMData.cpp \
	CSCVFMManager.cpp \
	CDPIN96Nvm.cpp \
	ResourceMapUtil.cpp \
	CSCVersionServices.cpp \
	CSCCP_CaptureManager.cpp \
	CSCCP_CaptureData.cpp \
	CSCCP_CaptureWriter.cpp \
	CSCCP_DigCaptureData.cpp \
	CSCCP_DrvData.cpp \
	CSCCP_DrvData_Chan.cpp \
	CSCCP_DrvData_Edge.cpp \
	CSCCP_DrvDataCol.cpp \
	CSCCP_RestData.cpp \
	CSCCP_VecData.cpp \
	CSCCP_VecDataCol.cpp \
	CSCCP_VecFactory.cpp \
	CSCCP_VecLoop.cpp \
	CSCCP_VecRec.cpp \
	CSCCP_VecRepeat.cpp \
	CSCCP_VecScan.cpp \
	CSCDF_FailData.cpp \
	CSCDF_FailDataCol.cpp \
	CSCDPIN96DRAMField.cpp \
	PagedNvramBufferInterface.cpp \
	VISWaveformImpl.cpp \
	VISWaveformMgr.cpp \
	CSCRT_DPIN96RT.cpp \
	CSCRT_DPIN96TimingGeneratorRT.cpp \
	CSCRT_DPIN96PatternGeneratorRT.cpp \
	CSCRT_DPIN96PGCounterRT.cpp \
	CSCRT_DPIN96PGDataGeneratorRT.cpp \
	CSCRT_DPIN96PGScramRT.cpp \
	CSCRT_DPIN96PGTopoRT.cpp \
	CSCRT_DPIN96ReaderWriterRT.cpp \
	CSCRT_DPIN96HistoryRamRT.cpp \
	CSCRT_DPIN96MiscServicesRT.cpp \
	CSCRT_DPIN96PGChanMuxRT.cpp \
	CSCRT_DPIN96VirtualPinmapRT.cpp \
	CSCRT_DPIN96PGCommRamRT.cpp \
	CSCRT_SearchBase.cpp \
	CSCDPIN96TdrEngine.cpp \
	CFactory.cpp \
	CSCSV_DigiCaptureManager.cpp \
	CSCFirmwareRevision.cpp \
	CSCDPIN96PVB.cpp \
	CSCDPIN96SVB.cpp \
	DPIN96VecBlkTrnsp_RevC.cpp \
	CSCPT_OmniID.cpp \
	CSCPT_OmniSeqBuf.cpp \
	CSCPT_SeqBuf.cpp \
	CSCPT_SeqBufAPGDPIN96.cpp \
	CSCPT_SeqBufDPIN96.cpp \
	CSCPT_SeqBufInstructionAPGDPIN96.cpp \
	CSCPT_SeqBufInstructionDPIN96.cpp \
	CSCFormatLogic.cpp \
	CSCFormatLogicRAM.cpp \
	CSCFormatLogicManager.cpp \
	CSCEvent.cpp \
	CSCEventTypeUtils.cpp \
	CSCDPIN96Features.cpp \
	ServicesCalLoader.cpp \
	TgEdgeNameToEnumMap.cpp \
	THMBInterfaceImp.cpp \
	CSCHDVICardImpl.cpp \
	CSCHDVIType.cpp \
	PhxUtils.cpp \
	DPIN96InterposerData.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/src/multiWaveEight/type \
	-I/vobs/dmd/system/src/multiWaveEight/card \
	-I/vobs/dmd/system/src/multiWaveEight/independent \
	-I/vobs/dmd/system/src/multiWaveEight/registerLogicSimulation \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/device/regsim \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services \
	-I$(XERCES_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/ltx_mtp/ \
	-I/vobs/ltx_ui \
	-I/vobs/src/include/ \
	-I/vobs/objects/include \
	-I/vobs/lc-comp/cosmos/cosmlib/time \

CPPDEFS := \
	-D__WXGTK__ \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DVISDEBUG=1 \
	-DCS_OS_LINUX \
	-DRHEL4

CPPFLAGS += -Werror

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := \
	-lDMDcscRT \
	-lDMDacCalManager \
	-lDMDcscCommon \
	-lDMDDevice \
	-lDMDEEPROM \
	-lDMDServicesMultiWave \
	-lDMDIndependentMultiWave \
	-lInstrGeneric \
	-lTesterBus \
	-lInfrastrucSupport \
	-lCoreLib \
	-lCapWorker \
	-lCap \
	-lCosmLib

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
