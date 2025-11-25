#------------------------------------------------------------------------------
#
# Include this makefile if you need to build a library.
#
# The TARGET make variable must be set before including this file.
#
# The other variables may be set before including this file.
#
#------------------------------------------------------------------------------

# Variables.

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

ifeq ($(origin CPPOBJECTS), undefined)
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

ifndef COBJECTS64
    COBJECTS64 := $(CSOURCES:%.c=$(LOCAL_DEST)_64/%.o)
endif

ifndef LIB_DEST
ifneq ($(origin PLUGIN_LIB_DEST), undefined)
    LIB_DEST := $(PLUGIN_LIB_DEST)
else
    LIB_DEST := $(ARCH_DEST)/$(LIB)
endif
endif

ifndef AR_LIB_DEST
	AR_LIB_DEST := $(LIB_DEST)
endif

ifeq ($(origin RELEASE_LIB_DEST), undefined)
	RELEASE_LIB_DEST := /vobs/release/$(subst $(TARGET_DEST)/,,$(LIB_DEST))
endif

ifeq ($(origin RELEASE_LIB_OBJMAP_DEST), undefined)
    RELEASE_LIB_OBJMAP_DEST := $(OBJECT_MAPS_DEST)/$(subst $(TARGET_DEST)/,,$(LIB_DEST))
endif

ifndef PCH
    PCH := $(wildcard pch.h)
endif

ifneq "$(PCH)" ""
	PCHINC := -include $(LOCAL_DEST)/$(PCH)
    GCH := $(LOCAL_DEST)/$(PCH).gch
endif

LIBPATHS += \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN' \
	-Wl,-rpath='$$ORIGIN/vendor' \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \

ifndef ARFLAGS
    ARFLAGS := -rs
endif

ifndef AR_LIB_SUFFIX
    AR_LIB_SUFFIX := .a
endif

ifeq ($(origin LIB_PREFIX), undefined)
    LIB_PREFIX := lib
endif

# Rules.

ifneq "$(TARGET)" ""
library::   $(LIB_DEST)/$(LIB_PREFIX)$(TARGET).so $(RELEASE_LIB_OBJMAP_DEST)/$(LIB_PREFIX)$(TARGET).so.map
endif

ifneq "$(AR_TARGET)" ""
library::   $(AR_LIB_DEST)/$(LIB_PREFIX)$(AR_TARGET)$(AR_LIB_SUFFIX)
endif

# When PLUGIN_LIB_DEST is set, link directly to the build area avoiding /vobs/release
# so plugin revision directories do not build up in the view and also so that no
# derived objects are created which would potentially blow up VOB DO pools with
# an infinite number of derived objects...ask SETI for details -brinaldo 2019-07-09

ifneq ($(origin PLUGIN_LIB_DEST), undefined)

$(PLUGIN_LIB_DEST)/%.so $(RELEASE_LIB_OBJMAP_DEST)/%.so.map: $(CPPOBJECTS) $(COBJECTS) $(CXXOBJECTS)
	$(RM) -f $(PLUGIN_LIB_DEST)/$*.so $(RELEASE_LIB_OBJMAP_DEST)/$*.so.map
	$(MKDIR) -p $(dir $(PLUGIN_LIB_DEST)/$*.so) $(dir $(RELEASE_LIB_OBJMAP_DEST)/$*.so.map)
	$(PRELD) $(LD) -Wl,-Map=$(RELEASE_LIB_OBJMAP_DEST)/$*.so.map $(LDFLAGS) $^ $(LIBPATHS) $(LIBS) -shared -o $(PLUGIN_LIB_DEST)/$*.so
ifneq ($(origin STRIP_LD_FLAGS), undefined)
	$(GNU_STRIP) $(STRIP_LD_FLAGS) $(PLUGIN_LIB_DEST)/$*.so
endif
	$(CHMOD) go-w $(PLUGIN_LIB_DEST)/$*.so

$(RELEASE_LIB_OBJMAP_DEST)/%.so.map: $(PLUGIN_LIB_DEST)/%.so

else

$(LIB_DEST)/%.so: $(RELEASE_LIB_DEST)/%.so
	$(copy-file)
	$(CHMOD) go-w $@

$(RELEASE_LIB_DEST)/%.so $(RELEASE_LIB_OBJMAP_DEST)/%.so.map: $(CPPOBJECTS) $(COBJECTS) $(CXXOBJECTS)
	$(RM) -f $(RELEASE_LIB_DEST)/$*.so $(RELEASE_LIB_OBJMAP_DEST)/$*.so.map
	$(MKDIR) -p $(dir $(RELEASE_LIB_DEST)/$*.so) $(dir $(RELEASE_LIB_OBJMAP_DEST)/$*.so.map)
	$(PRELD) $(LD) -Wl,-Map=$(RELEASE_LIB_OBJMAP_DEST)/$*.so.map $(LDFLAGS) $^ $(LIBPATHS) $(LIBS) -shared -o $(RELEASE_LIB_DEST)/$*.so
ifneq ($(origin STRIP_LD_FLAGS), undefined)
	$(GNU_STRIP) $(STRIP_LD_FLAGS) $(RELEASE_LIB_DEST)/$*.so
endif

$(RELEASE_LIB_OBJMAP_DEST)/%.so.map: $(RELEASE_LIB_DEST)/%.so

endif


# If LIB_DEST and RELEASE_LIB_DEST are the same, do not copy
# This can be useful if we need to build a static lib that is not copied directly into /vobs/release
ifneq "$(AR_LIB_DEST)" "$(RELEASE_LIB_DEST)"
$(AR_LIB_DEST)/%$(AR_LIB_SUFFIX): $(RELEASE_LIB_DEST)/%$(AR_LIB_SUFFIX)
	$(copy-file)
	$(CHMOD) go-w $@
endif

$(RELEASE_LIB_DEST)/%$(AR_LIB_SUFFIX): $(CPPOBJECTS) $(COBJECTS) $(CXXOBJECTS) $(AROBJECTS)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRELD) $(AR) $(ARFLAGS) $@ $^
ifneq ($(origin STRIP_AR_FLAGS), undefined)
	$(GNU_STRIP) $(STRIP_AR_FLAGS) $@
endif

# For on-fly dependency generation

ifneq "$(TARGET)" ""
prebuild::
	echo LIBRARY_DEPENDENCIES $(CURDIR) $(LIB_PREFIX)$(TARGET) $(LIBS) 
endif

ifneq "$(AR_TARGET)" ""
prebuild::
	echo LIBRARY_DEPENDENCIES $(CURDIR) $(LIB_PREFIX)$(AR_TARGET) $(LIBS) 
endif

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -f  $(LIB_DEST)/$(LIB_PREFIX)$(TARGET).so \
	          $(LIB_DEST)/$(AR_LIB_DEST)$(TARGET)$(AR_LIB_SUFFIX) \
	          $(RELEASE_LIB_DEST)/$(LIB_PREFIX)$(TARGET).so \
	          $(RELEASE_LIB_DEST)/$(AR_LIB_DEST)$(TARGET)$(AR_LIB_SUFFIX) \

