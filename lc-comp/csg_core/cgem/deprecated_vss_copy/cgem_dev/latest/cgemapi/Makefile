# Linux makefile for cgem application

ifeq "$(CFG)" "release"
# Specify CFG=release to turn make release version of LIB
	CFLAGS = -DNDEBUG 
	OUTPUT_DIR = ./bin
	OUTPUT_PROG_DIR = ../bin
else
# Specify CFG=debug to turn make debug version of LIB
# This is a default paramater, 
# if make was called without specifying CGF=debug or CGF=release
	CFLAGS = -g -D_DEBUG
	OUTPUT_DIR = ./debug
	OUTPUT_PROG_DIR = ../debug
endif

CC = g++

LIB = libcgem.a

SOURCES = \
    ALCfgItem.cpp \
    CECfgItem.cpp \
    CfgNVM.cpp \
    ControlSM.cpp \
    DrvCfgItem.cpp \
    DVCfgItem.cpp \
    ECCfgItem.cpp \
    EquipCfg.cpp \
    EquipCntl.cpp \
    EquipDrvMgr.cpp \
    EstabCommSM.cpp \
    ../common/FileQueue.cpp \
    GemUtil.cpp \
    ../common/Logger.cpp \
    ../common/MsgParam.cpp \
    RC2Equip.cpp \
    ../common/SECSHelper.cpp \
    SECSPrmHandlers.cpp \
    SECSSecHandlers.cpp \
    SpoolSM.cpp \
    ../common/strMisc.cpp \
    SVCfgItem.cpp \
    ../common/Threads.cpp \
    TimeMaterialize.cpp \
    VarCfgItem.cpp \
    VarHelper.cpp \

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
	-lpthread -L$(OUTPUT_PROG_DIR) -lhsms -lsecsapi \

$(OUTPUT_PROG_DIR)/$(LIB): $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Linking...
#generating output
	ar cr $(OUTPUT_PROG_DIR)/$(LIB) $^
	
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
	rm -f $(OUTPUT_DIR)/*.o $(OUTPUT_DIR)/*.d $(OUTPUT_PROG_DIR)/$(LIB)

