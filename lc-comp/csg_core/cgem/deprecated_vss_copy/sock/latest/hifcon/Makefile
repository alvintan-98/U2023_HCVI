# Linux makefile for hifcon application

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

PROGRAM = hifcon

SOURCES = \
    ./hifcon.cpp \
    ./utils.cpp \

INCLUDES = \
	./ \
    ../csc_cgem_hif \
    ../common \
	../common/secs2 \
    ../amcl_100 \

CFLAGS_ALL = \
	-c -Wall -MD \

LFLAGS = \
	-lpthread -lcsc_cgem_hif -lamcl -lsecsapi -lhsms2 -L$(OUTPUT_PROG_DIR)\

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

