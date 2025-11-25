# Linux makefile for csc_cgem_hif library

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

LIB = libcsc_cgem_hif.so

SOURCES = \
    ./csc_cgem_hif.cpp \
    ./HSMSHostImp.cpp \
    ../common/secs2/MsgSECS2Def.cpp \

INCLUDES = \
	../amcl_100\
    ../hsmslib2\
    ../common\
    ../common/secs2\

CFLAGS_ALL = \
	-c -Wall -MD \
    
LFLAGS = \
	-lpthread -lamcl -lhsms2 -L$(OUTPUT_PROG_DIR)\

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

