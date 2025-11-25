# Linux makefile for libcgemD10 library

# -----------------------------------------------------------------------------
# Model Definitions
# -----------------------------------------------------------------------------

include $(DMD)/builder/makedefs.models

ifeq "$(CFG)" "release"
# Specify CFG=release to turn make release version of LIB
	CFLAGS = -DNDEBUG 
	OUTPUT_DIR = ./bin
	OUTPUT_PROG_DIR = ../../../bin
    FLAVOR_DEBUG =
    FLAVOR_UPPERCASE = RELEASE
else
# Specify CFG=debug to turn make debug version of LIB
# This is a default paramater, 
# if make was called without specifying CGF=debug or CGF=release
	CFLAGS = -g -D_DEBUG
	OUTPUT_DIR = ./debug
	OUTPUT_PROG_DIR = ../../../debug
    FLAVOR_DEBUG = d
    FLAVOR_UPPERCASE = DEBUG
endif

CC = g++

LIB = libcgemD10.so

SOURCES = \
    ./libcgemD10.cpp \
    ./cgemD10PP.cpp \
    ./cgemD10Cfg.cpp \
    ./cgemD10Frm.cpp \
    ./cgemD10OptDlg.cpp \
    ./D10Ctrl.cpp \
    ./D10RemInHandler.cpp \
    ./../../TSEMProcessState.cpp \
    ./../../../common/strMisc.cpp \
    ./../../../common/LogCollector.cpp \

INCLUDES = \
	./ \
    ../../common \
    ../../../common \
    ../../../amcl_threads \
    ../../../secsapi \

CFLAGS_ALL = \
	-c -Wall -MD \
	`xml2-config --cflags` \
	`wx-config --cflags` \
	-fPIC \
    
LFLAGS = \
	-lpthread -L$(OUTPUT_PROG_DIR) -lsecsapi -lamcl_threads\
	$(LIB_SEARCH_PATHS) \
	-l$(LIB_REMOTE_INTERFACE_BASENAME) \
	-l$(LIB_CSCDATALOG_BASENAME) \
	-l$(LIB_CMD_DATA_BASENAME) \
	
all: create_dirs \
	 $(OUTPUT_PROG_DIR)/$(LIB)
	 
create_dirs: 
	@mkdir -p $(OUTPUT_DIR)

$(OUTPUT_PROG_DIR)/$(LIB): $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Linking $(LIB)...
#generating output
	@$(CC) -shared -Wl,-soname,$(LIB) -o $(OUTPUT_PROG_DIR)/$(LIB) -lc $^ $(LFLAGS)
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
	rm -f $(OUTPUT_DIR)/*.o $(OUTPUT_DIR)/*.d $(OUTPUT_PROG_DIR)/$(LIB)
	rm -fr $(OUTPUT_DIR)

