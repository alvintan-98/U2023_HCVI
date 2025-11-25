
# LINUX Makefile for HSMS Library

# By default we'll have debug version with Trace On
ifeq "$(TRACE)" "OFF"
# Specify TRACE=OFF to turn off any logging
	TRACEFL = -DTRACEOFF
else
# Specify TRACE=ON to turn on any logging
	TRACEFL = -DTRACEON
endif
# By default we'll have debug version with Diagnostic On
ifeq "$(DIAG)" "OFF"
# Specify DAIG=OFF to turn off diagnostic logging
	DIAGFL = -DDIAGOFF
else
# Specify DIAG=ON to turn on diagnostic logging
	DIAGFL = -DDIAGON
endif

# Compiler flags go here.
ifeq "$(CFG)" "release"
# Specify CFG=release to turn make release version of program/library
	CFLAGS = -Wall $(TRACEFL) $(DIAGFL) -DNDEBUG -I../common
	OUTPUT_DIR = ./bin
	OUTPUT_LIB_DIR = ../bin
else
# Specify CFG=debug to turn make debug version of program/library
	CFLAGS = -Wall $(TRACEFL) $(DIAGFL) -g -I../common
	OUTPUT_DIR = ./debug
	OUTPUT_LIB_DIR = ../debug
endif

# use "g++" to compile source files.
CC = g++
# the linker is "g++". It might be something else with other compilers.
LD = g++
# use this command to erase files
RM = /bin/rm -f
# list of generated object files for library
OBJSAR = $(OUTPUT_DIR)/HSMSDevice.o $(OUTPUT_DIR)/ControlState.o

# library generated for test_client program
LIB = $(OUTPUT_LIB_DIR)/libhsms.a

# top-level rule, to compile everything
build: mkd $(LIB)

# rule, to recompile everything
rebuild: clean build

# rule to make an archive(library)
$(LIB): $(OBJSAR)
	ar cr $(LIB) $(OBJSAR)
# post build steps

# rule for file "HSMSDevice.cpp"
$(OUTPUT_DIR)/HSMSDevice.o: HSMSDevice.cpp HSMSDevice.h ControlState.h ../common/drvmgr.h
	$(CC) -c $(CFLAGS) -o $(OUTPUT_DIR)/HSMSDevice.o HSMSDevice.cpp

# rule to make an object files of  ControlState.cpp
$(OUTPUT_DIR)/ControlState.o: ControlState.cpp ControlState.h
	$(CC) -c $(CFLAGS) -o $(OUTPUT_DIR)/ControlState.o ControlState.cpp

# rule for cleaning re-compilable files.
.PHONY: clean mkd build
clean:
	$(RM)  $(OUTPUT_DIR)/*.o $(LIB)

mkd:
	@if [ ! -d $(OUTPUT_DIR) ]; then mkdir $(OUTPUT_DIR) ; fi
	@if [ ! -d $(OUTPUT_LIB_DIR) ]; then mkdir $(OUTPUT_LIB_DIR) ; fi
