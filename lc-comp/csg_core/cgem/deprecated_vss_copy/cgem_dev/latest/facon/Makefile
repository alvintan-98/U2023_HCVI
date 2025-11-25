# Linux makefile for facon application

ifeq "$(CFG)" "release"
# Specify CFG=release to turn make release version of program
	CFLAGS = -DNDEBUG
	OUTPUT_DIR = ./bin
	OUTPUT_PROG_DIR = ./../bin
else
# Specify CFG=debug to turn make debug version of program
	CFLAGS = -g
	OUTPUT_DIR = ./debug
	OUTPUT_PROG_DIR = ./../debug
endif


CC = g++

PROGRAM = facon

SOURCES = \
    ../common/ConLogger.cpp \
    main.cpp \
    HDrvMsg.cpp \
    HDrvCon.cpp \
    

INCLUDES = \
	./ \
	../fahapi \
	../common \
    ../secsapi \

CFLAGS_ALL = \
	-c -Wall -MD \
	`xml2-config --cflags` \

LFLAGS = \
	`xml2-config --libs` \
	-lpthread -L$(OUTPUT_PROG_DIR) -lfah -lhsms -lsecsapi \

$(OUTPUT_PROG_DIR)/$(PROGRAM): $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Linking...
	@$(CC) $^ -o $@ $(LFLAGS)
	
VPATH := $(INCLUDES)

$(addprefix $(OUTPUT_DIR)/, %.o): %.cpp
	@echo $(notdir $<)
	@$(CC) $(CFLAGS) $(CFLAGS_ALL) $(addprefix -I, $(INCLUDES)) $< \
	-o $(addsuffix .o, $(addprefix $(OUTPUT_DIR)/, $*))

#if we compile sources the first time, there are no dependency files exist,
#but this is not an error

include $(wildcard $(addprefix $(OUTPUT_DIR)/, *.d))

clean:
	rm -f $(OUTPUT_DIR)/*.o $(OUTPUT_DIR)/*.d $(OUTPUT_PROG_DIR)/$(PROGRAM)


