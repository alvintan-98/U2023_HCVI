# Linux makefile for hsim application

ifeq "$(CFG)" "release"
# Specify CFG=release to turn make release version of program
	CFLAGS = -DNDEBUG 
	OUTPUT_DIR = ./bin
	OUTPUT_PROG_DIR = ./../bin
else
# Specify CFG=debug to turn make debug version of program
# This is a default paramater, 
# if make was called without specifying CGF=debug or CGF=release
	CFLAGS = -g -D_DEBUG
	OUTPUT_DIR = ./debug
	OUTPUT_PROG_DIR = ./../debug
endif


CC = g++

PROGRAM = fademo

SOURCES = \
    ./fademoApp.cpp \
    ./fademoFrm.cpp \
    ./LogFiltersDlg.cpp \
    ./SMLSendRecvDlg.cpp \
    ./NoteAlarmReportWX.cpp \
    ./NoteEstabCommWX.cpp \
    ./NoteEventReportWX.cpp \
    ./NoteSendRecvWX.cpp \
    ./NoteTerminalMsgWX.cpp \
    ./NoteS9ErrorWX.cpp \
    ./NoteUpdateUIWX.cpp \
    ./SECSHelper.cpp \
    ./WxCustomLogger.cpp \
    ./WxMsg.cpp \
    ../common/EquipInfo.cpp \
    ../common/DefMsg.cpp \
    ../common/HostApp.cpp \
    ../common/HostCfg.cpp \
    ../common/HostCfgItem.cpp \
    ../common/HostCntl.cpp \
    ../common/HostDrvMgr.cpp \
    ../common/Logger.cpp \
    ../common/MsgParam.cpp \
    ../common/SysCfgItem.cpp \
    ../common/SMLCfg.cpp \
    ../common/SMLCfgItem.cpp \
    ../common/strMisc.cpp \
    ../common/Threads.cpp \
    ../common/UserMsg.cpp \

INCLUDES = \
	./ \
    ../common \
    ../secsapi \
    ../hsmslib \

CFLAGS_ALL = \
	-c -Wall -MD \
	`xml2-config --cflags` \
	`wx-config --cflags` \
    
LFLAGS = \
	`xml2-config --libs` \
	`wx-config --libs` \
	-lpthread -L$(OUTPUT_PROG_DIR) -lhsms -lsecsapi \

$(OUTPUT_PROG_DIR)/$(PROGRAM): $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Linking...
#generating output
	@$(CC) $^ -o $@ $(LFLAGS)
#post build step goes here
	@echo Performing post build commands...
	
VPATH := $(INCLUDES)

$(addprefix $(OUTPUT_DIR)/, %.o): %.cpp
	@echo $(notdir $<)
	@$(CC) $(CFLAGS) $(CFLAGS_ALL) $(addprefix -I, $(INCLUDES)) $< \
	-o $(addsuffix .o, $(addprefix $(OUTPUT_DIR)/, $*))

#if we compile sources the first time, there are no dependency files exist,
#but this is not an error, actually dependency files required for object and header
#files dependency later, when some *.h file is changed to recompile appropriate .c or .cpp

include $(wildcard $(addprefix $(OUTPUT_DIR)/, *.d))

clean:
	rm -f $(OUTPUT_DIR)/*.o $(OUTPUT_DIR)/*.d $(OUTPUT_PROG_DIR)/$(PROGRAM)

