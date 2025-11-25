# Linux makefile for cgemGUI application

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

PROGRAM = cgemGUI

SOURCES = \
    ./cgemGUIApp.cpp \
    ./cgemGUIFrm.cpp \
    ./DateTimeDlg.cpp \
    ./PPDlg.cpp \
    ./PPEditDlg.cpp \
    ./DSDlg.cpp \
    ./DBDlg.cpp \
    ./TextDlg.cpp \
    ./SheetARAMSDlg.cpp \
    ./SheetOpt.cpp \
    ./ARAMSStateDlg.cpp \
    ./AboutDlg.cpp \
    ./../common/LogCollector.cpp \
    ./EquipAPIMsg.cpp \
    ./TSEMApi.cpp \
    ./EquipCtrl.cpp \
    ./ARAMSCtrlTSEM.cpp \
    ./TableDlg.cpp \
    ./ARAMSSubstRD.cpp \
    ./ARAMSSympRD.cpp \
    ./../common/strMisc.cpp \
    ./../common/SECSHelper.cpp \
    ./wxprec.cpp \

INCLUDES = \
	./ \
	../equipLib/common \
	../common \
	../amcl_threads \
	../secsapi \
	../cgemapi2 \

CFLAGS_ALL = \
	-c -Wall -MD \
	`xml2-config --cflags` \
	`wx-config --cflags` \
    
LFLAGS = \
	`xml2-config --libs` \
	`wx-config --libs std stc` \
	-lpthread -L$(OUTPUT_PROG_DIR) -lsecsapi -lcgem2 -lamcl_threads\
	
all: create_dirs \
	 $(OUTPUT_PROG_DIR)/$(PROGRAM)
	 
create_dirs: 
	@mkdir -p $(OUTPUT_DIR)

$(OUTPUT_PROG_DIR)/$(PROGRAM): $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Linking $(PROGRAM)...
#generating output
	@$(CC) $^ -o $@ $(LFLAGS)
	@echo ---------------------- Done ----------------------
	@echo
	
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
	rm -fr $(OUTPUT_DIR)

