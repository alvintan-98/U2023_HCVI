# Linux Makefile for creating the secsapi library

	ifeq "$(CFG)" "release"
		# Specify CFG=release to turn make release version of program
		CFLAGS = -DNDEBUG
		OUTPUT_DIR = ./bin
		OUTPUT_LIB_DIR = ../bin
	else
		# Specify CFG=debug to turn make debug version of program
		# This is a default parameter, 
		# if make was called without specifying CGF=debug or CGF=release
		CFLAGS = -g
		OUTPUT_DIR = ./debug
		OUTPUT_LIB_DIR = ../debug
	endif


CC = g++

PROGRAM = secsapi
LIBRARY = lib$(PROGRAM).a

SOURCES = \
	./strMisc.cpp \
	./secsapi.cpp \
	./SMLMsg.cpp \

INCLUDES = \
	./ \
    ../include \
    
POST_INCLUDE = \
    ../include \

CFLAGS_ALL = \
	-c -Wall -MD \
    
LFLAGS = \

$(LIBRARY): $(OUTPUT_DIR) Librarian

Librarian: $(addprefix $(OUTPUT_DIR)/, $(notdir $(patsubst %.cpp, %.o, $(SOURCES))))
	@echo Generating output
	ar cr $(OUTPUT_LIB_DIR)/$(LIBRARY) $^

#post build step goes here
	@echo Performing post build commands...
	cp $(patsubst %.cpp, %.h, $(SOURCES)) $(POST_INCLUDE)
	
VPATH := $(INCLUDES)

$(OUTPUT_DIR):
	@echo 	Creating $(OUTPUT_DIR) directory if it does not exist.
	if [ ! -d $(OUTPUT_DIR) ]; then mkdir $(OUTPUT_DIR); fi

$(addprefix $(OUTPUT_DIR)/, %.o): %.cpp
	@echo Compiling $(notdir $<)
	$(CC) $(CFLAGS) $(CFLAGS_ALL) $(addprefix -I, $(INCLUDES)) $< \
	-o $(addsuffix .o, $(addprefix $(OUTPUT_DIR)/, $*))

#if we compile sources the first time, there are no dependency files exist,
#but this is not an error, actually dependency files required for object and header
#files dependency later, when some *.h file is changed to recompile appropriate .c or .cpp

	@echo include d-file $(wildcard $(addprefix $(OUTPUT_DIR)/, *.d))
include $(wildcard $(addprefix $(OUTPUT_DIR)/, *.d))

clean:
	rm -f $(OUTPUT_DIR)/*.o $(OUTPUT_DIR)/*.d $(OUTPUT_LIB_DIR)/$(LIBRARY)	


