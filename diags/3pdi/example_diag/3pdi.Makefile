#------------------------------------------------------------------------------
# Overridable defaults.
#------------------------------------------------------------------------------

# Library type has no default.

LIB_TYPE := diagnostics
FAMILY := tasklib
INSTRUMENT := vi_example
REVISION := 1.0

# Driver name has no default.

LIB_NAME := ExampleVIDiags

REV1_PATH := $(CUSTOMER_DIR)/../3pdi/InstrumentExample/idrivers

INCLUDE_DIRS := -I$(REV1_PATH)/

TASKS_DEST := ../../$(ARCH_NAME)/plugins/$(LIB_TYPE)/tasks/$(INSTRUMENT)/$(REVISION)

LIBPATHS := \
	-L$(CUSTOMER_DIR)/../3pdi/$(ARCH_NAME)/plugins/idrivers/required/vi/vi_example/1.0 \

RPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../idrivers/required/vi/vi_example/1.0/

LIBNAMES := \
	-lvi_example \

# CXX specifies which C++ compiler to use.
# If not specified, then it defaults to /usr/bin/g++4
# Uncomment this line to specify.

#CXX := 

# CPPSOURCES specifies which C++ source files to compile.
# If not specified, then it defaults to all source files.
# Uncomment this line to specify.

#CPPSOURCES :=

# XMLSOURCES specifies which XML source files to copy.
# If not specified, then it defaults to all .xml files.
# Uncomment this line to specify.

#XMLSOURCES :=

# BUILD_TYPE specifies whether to do a debug or an optimized build.
# If can be set to either "opt" or "dbg".
# If not specified, then it defaults to "opt" for an optimized build.

#BUILD_TYPE :=

# Customer dir specifies where Unison has been installed.
# If not specified, then it defaults to /opt/ltx/ltx_os.

#CUSTOMER_DIR :=

# This should always be defined as shown here.
DIAGS := X

#------------------------------------------------------------------------------
# Now include the main makefile.
#------------------------------------------------------------------------------

include $(CUSTOMER_DIR)/../3pdi/make/common.mk

