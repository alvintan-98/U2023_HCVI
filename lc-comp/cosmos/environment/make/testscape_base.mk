#------------------------------------------------------------------------------
#
# Include this makefile if you need to include base.mk for testscape.
#
#------------------------------------------------------------------------------

include /vobs/lc-comp/cosmos/environment/make/base.mk

INSTALL := /usr/bin/install

# testscape specific variables.

# The variable is hardcoded because of some problems with release build.
# Should be removed in the future.
DBG_SUFFIX := _g

SOURCE_PATH = /vobs/testscape/Source

IDRIVERS_PATH = $(SOURCE_PATH)/IDrivers
