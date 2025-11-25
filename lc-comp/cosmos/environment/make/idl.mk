#------------------------------------------------------------------------------
#
# Include this makefile if you need to generate .cpp and .h files from .idl
# sources
#
# The variables below may be set before including this file to override defaults
#
#------------------------------------------------------------------------------

# Variables.

-include /vobs/build/packages/stgcore_uipc.mk

CXXFLAGS += $(stgcore_uipc_CXXFLAGS)

ifeq ($(origin IDLSOURCES), undefined)
    IDLSOURCES := $(wildcard *.idl)
endif

ifndef GEN_FILES
    GEN_FILES := $(IDLSOURCES:%.idl=%.cpp) $(IDLSOURCES:%.idl=%.h)
endif

# Rules.

%.h %.cpp: %.idl
	$(CPP_IDLC_PATH) $(IDLINCS) $<

prebuild:: $(GEN_FILES);

clean::
	$(RM) -rf $(GEN_FILES);

