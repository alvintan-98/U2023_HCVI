# Linux makefile for Console application

ifeq "$(CFG)" "release"
# Specify CFG=release to turn make release version of program
	CFLAGS = -DNDEBUG
	OUTPUT_DIR = ./bin
	OUTPUT_PROG_DIR = ../bin
else
# Specify CFG=debug to turn make debug version of program
# This is a default parameter, 
# if make was called without specifying CGF=debug or CGF=release
	CFLAGS = -g
	OUTPUT_DIR = ./debug
	OUTPUT_PROG_DIR = ../debug
endif


CC = g++

PROGRAM = secsapi_test

SOURCES = \
    ./secsapi_test.cpp \

INCLUDES = \
	./ \
    ../include \

CFLAGS_ALL = \
	-c -Wall -MD \
	
##	`xml2-config --cflags` \
    
LFLAGS = \
	-L$(OUTPUT_PROG_DIR) -lsecsapi\

##	`xml2-config --libs` \
##	-lpthread -L$(OUTPUT_PROG_DIR) -lhsms -l$(OUTPUT_PROG_DIR)secsapi\

##$(OUTPUT_PROG_DIR)/$(PROGRAM): $(OUTPUT_DIR) $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))

$(OUTPUT_PROG_DIR)/$(PROGRAM): $(OUTPUT_DIR) Linking

Linking: $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Linking...
	@echo  $(OUTPUT_PROG_DIR)/$(PROGRAM): $^
#generating output
	@echo @$(CC) $^ -o $(OUTPUT_PROG_DIR)/$(PROGRAM) $(LFLAGS)
	$(CC) $^ -o $(OUTPUT_PROG_DIR)/$(PROGRAM) $(LFLAGS)

#post build step goes here
	@echo Performing post build commands...
	
VPATH := $(INCLUDES)

$(OUTPUT_DIR):
	@echo 	Creating $(OUTPUT_DIR) directory if it does not exist.
	if [ ! -d $(OUTPUT_DIR) ]; then mkdir $(OUTPUT_DIR); fi

$(addprefix $(OUTPUT_DIR)/, %.o): %.cpp
	@echo Compiling $(notdir $<)
	@$(CC) $(CFLAGS) $(CFLAGS_ALL) $(addprefix -I, $(INCLUDES)) $< \
	-o $(addsuffix .o, $(addprefix $(OUTPUT_DIR)/, $*))

#if we compile sources the first time, there are no dependency files exist,
#but this is not an error, actually dependency files required for object and header
#files dependency later, when some *.h file is changed to recompile appropriate .c or .cpp

	@echo include d-file $(wildcard $(addprefix $(OUTPUT_DIR)/, *.d))
include $(wildcard $(addprefix $(OUTPUT_DIR)/, *.d))

clean:
	rm -f $(OUTPUT_DIR)/*.o $(OUTPUT_DIR)/*.d $(OUTPUT_PROG_DIR)/$(PROGRAM)

