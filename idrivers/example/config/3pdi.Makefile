#------------------------------------------------------------------------------
# Overridable defaults
#------------------------------------------------------------------------------

#CUSTOMER_DIR	optional, defaults to /opt/ltx/ltx_os
#CXX			optional, defaults to /usr/bin/g++4
#CPPSOURCES		optional, defaults to all sources
#BUILD_TYPE		optional, defaults to optimized (not dbg)

# Library type has no default.

LIB_TYPE := config
LOAD_TYPE := optional
FAMILY  := PHX
INSTRUMENT := vi_example

# Instrument name has no default.

LIB_NAME := LTXC_PHX_EXAMPLE48XX

# 3PDI_PACKAGE_DIR has no default.

3PDI_PACKAGE_DIR := ../..

#------------------------------------------------------------------------------
# Now include the main makefile.
#------------------------------------------------------------------------------

include $(3PDI_PACKAGE_DIR)/make/common.mk

