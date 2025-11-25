#------------------------------------------------------------------------------
#
# Include this makefile if you need to build .o object from C/C++ sources
#
# The variables below may be set before including this file to override defaults
#
#------------------------------------------------------------------------------

# Variables.

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

ifndef CPPOBJECTS
    CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
endif

ifeq ($(origin CXXSOURCES), undefined)
    CXXSOURCES := $(wildcard *.cxx)
endif

ifndef CXXOBJECTS
    CXXOBJECTS := $(CXXSOURCES:%.cxx=$(LOCAL_DEST)/%.o)
endif

ifeq ($(origin CSOURCES), undefined)
    CSOURCES := $(wildcard *.c)
endif

ifndef COBJECTS
    COBJECTS := $(CSOURCES:%.c=$(LOCAL_DEST)/%.o)
endif

ifndef PCH
    PCH := $(wildcard pch.h)
endif

ifneq "$(PCH)" ""
    PCHINC := -include $(LOCAL_DEST)/$(PCH)
    GCH := $(LOCAL_DEST)/$(PCH).gch
    PCHDIR := $(dir $(GCH))
endif

# Rules.

$(LOCAL_DEST)/%.o:  %.cpp $(GCH)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $(PCHINC) -fPIC -c -o $@ $<

$(LOCAL_DEST)/%.o:  %.cxx $(GCH)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $(PCHINC) -fPIC -c -o $@ $<

$(LOCAL_DEST)/%.o:  %.c
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CC) $(CFLAGS) $(CXXFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -fPIC -c -o $@ $<

$(GCH):	$(PCH)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(CXX) -xc++-header $(CPPFLAGS) $(CXXFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CXX_COVERAGE_OPTIONS) $(CXX_PROFILE_OPTIONS) $(CPPDEFS) $(CPPINCS) -fPIC -o $@ $<

clean::
	$(RM) -rf $(LOCAL_DEST)

