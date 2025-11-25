#------------------------------------------------------------------------------
# Overridable defaults.
#------------------------------------------------------------------------------

# Library type has no default.

LIB_TYPE := idrivers

# Driver name has no default.

LOAD_TYPE := required

# Family type has no default

FAMILY := vi

# Instrument type has no default

INSTRUMENT := vi_example

# Library name has no default.

LIB_NAME := vi_example

# The relative destination defaults to .., but we have an extra level.

REL_DEST := ../..

# CXX specifies which C++ compiler to use.
# If not specified, then it defaults to g++.
# Uncomment this line to specify.

#CXX :=

# CPPSOURCES specifies which C++ source files to compile.
# If not specified, then it defaults to all source files.
# Uncomment this line to specify.

#CPPSOURCES :=

# BUILD_TYPE specifies whether to do a debug or an optimized build.
# If can be set to either "opt" or "dbg".
# If not specified, then it defaults to "opt" for an optimized build.

#BUILD_TYPE :=

# Customer dir specifies where Unison has been installed.
# If not specified, then it defaults to /opt/ltx/ltx_os.

#CUSTOMER_DIR :=

#------------------------------------------------------------------------------
# Now include the main makefile.
#------------------------------------------------------------------------------

include $(CUSTOMER_DIR)/../3pdi/make/common.mk

