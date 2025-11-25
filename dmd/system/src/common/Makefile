include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := DMDcscCommon
AR_TARGET := DMDcscCommon

JAVA := /vobs/bldtools/sun/jdk/1.4.2/aws3.0/bin/java 

GEN_SOURCES := \
	CSCEnvLexer.cpp \
	CSCEnvParser.cpp

GEN_HEADERS := \
	CSCEnvLexer.hpp \
	CSCEnvTokenTypes.hpp \
	CSCEnvParser.hpp \
	CSCEnvParserTokenTypes.hpp

GEN_TEXT := \
	CSCEnvTokenTypes.txt \
	CSCEnvParserTokenTypes.txt

CPPSOURCES := \
	$(GEN_SOURCES) \
	CSCEnvParser.cpp \
	CSCEnvLexer.cpp \
	CSCApgResLinkBase.cpp \
	CSCApgSteeringBase.cpp \
	CSCAPGCounterGroupBase.cpp \
	CSCAPGVarLocation.cpp \
	CSCAPGDataGenInMuxBase.cpp \
	CSCAPGDataGenRamBase.cpp \
	CSCAPGScrambleRamBase.cpp \
	CSCAPGScramTopoInMuxBase.cpp \
	CSCAPGScramTopoOutMuxBase.cpp \
	CSCAPGTopoRamBase.cpp \
	CErrorException.cpp \
	CException.cpp \
	CSCFormatNumber.cpp \
	CFatalException.cpp \
	CSCAPIs.cpp \
	CSCBitmapFileArray.cpp \
	CSCchangePriority.cpp \
	CSCCommunicationUtils.cpp \
	CSCConsoleHandler.cpp \
	CSCEnv.cpp \
	CSCErrorCheck.cpp \
	CSCFileHandler.cpp \
	CSCFICMImpl.cpp \
	CSCFICMTblCmp.cpp \
	CSCFICMTblForce.cpp \
	CSCFICMTblDont.cpp \
	CSCFICMTblTrans.cpp \
	CSCHostInfo.cpp \
	CSCInstrumentTypes.cpp \
	CSCIteResourceLock.cpp \
	CSCOutputHandler.cpp \
	CSCPauseOnAPIInterface.cpp \
	CSCProfileHandler.cpp \
	CSCSFWVersion.cpp \
	CSCStreamHandler.cpp \
	CSCStreamServer.cpp \
	CSCStreamSocket.cpp \
	CSCTesterResourceLock.cpp \
	CSCTestMethod.cpp \
	CSCTimer.cpp \
	CSCTracer.cpp \
	CSCVersionCommon.cpp \
	CSCVersion.cpp \
	CWarningException.cpp \
	CSCWaveSchemeCycleCollection.cpp \
	CSCWaveSchemePerCycle.cpp \
	CSCWaveSchemePerElemental.cpp \
	CSCWaveSchemePerEvent.cpp \
	CSCWaveSchemePerSignals.cpp \
	CSCWaveSchemePerSite.cpp \
	CSCWaveSchemeScan.cpp \
	cleanPath.cpp \
	dmdKill.cpp \
	getopts.cpp \
	idTranslations.cpp \
	OutputImpl.cpp \
	Util.cpp \
	CSCSpaceMode.cpp \
	XMLSerializer.cpp \
	CRCCalc.cpp \
	CSCRtomVersion.cpp \
	UtilImpl.cpp \
	CSCTimerOnOffImpl.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/CalManager \
	-I/vobs/dmd/system/include/services \
	-I$(XERCES_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib/time \

CPPDEFS := \
	-DCODEMAN \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-pthread

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

WOPTIONS := -Wno-sign-compare -Wno-maybe-uninitialized -Wno-unused-but-set-variable

LIBPATHS := \
	-L/vobs/dmd/system/lib_rhel4 \
	-L$(XERCES_DIR)/lib \

LIBS := \
	-lantlr \
	-lxerces-c \
	-lCosmLib \
	-lpthread \
	-lrt \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild:: $(GEN_SOURCES) $(GEN_HEADERS)

CSCEnvLexer.cpp CSCEnvLexer.hpp CSCEnvTokenTypes.hpp CSCEnvTokenTypes.txt: envLexer.g
	$(RM) -f CSCEnvLexer.cpp CSCEnvLexer.hpp CSCEnvTokenTypes.hpp CSCEnvTokenTypes.txt
	$(JAVA) -cp /usr/share/java:$(ANTLR_DIR)/share/antlr-2.7.2/antlr.jar antlr.Tool $^

CSCEnvParser.cpp CSCEnvParser.hpp CSCEnvParserTokenTypes.hpp CSCEnvParserTokenTypes.txt: envParser.g CSCEnvTokenTypes.txt
	$(RM) -f CSCEnvParser.cpp CSCEnvParser.hpp CSCEnvParserTokenTypes.hpp CSCEnvParserTokenTypes.txt
	$(JAVA) -cp /usr/share/java:$(ANTLR_DIR)/share/antlr-2.7.2/antlr.jar antlr.Tool envParser.g

clean::
	$(RM) -rf $(GEN_SOURCES) $(GEN_HEADERS) $(GEN_TEXT)

.NOTPARALLEL:
