#------------------------------------------------------------------------------
#
# Include this makefile if you need to build a library.
#
# The TARGET make variable must be set before # including this file.
#
# The CPPDEFS, CPPINCS and CPPSOURCES variables may be set before including
# this file.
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
    CXXOBJECTS := $(CXXSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
endif

ifeq ($(origin CSOURCES), undefined)
    CSOURCES := $(wildcard *.c)
endif

ifndef COBJECTS
    COBJECTS := $(CSOURCES:%.c=$(LOCAL_DEST)/%.o)
endif

ifndef BIN_DEST
    BIN_DEST := $(ARCH_DEST)/bin
endif

ifeq ($(origin RELEASE_BIN_DEST), undefined)
    RELEASE_BIN_DEST := /vobs/release/$(subst $(TARGET_DEST)/,,$(BIN_DEST))
endif

ifeq ($(origin RELEASE_BIN_OBJMAP_DEST), undefined)
    RELEASE_BIN_OBJMAP_DEST := $(OBJECT_MAPS_DEST)/$(subst $(TARGET_DEST)/,,$(BIN_DEST))
endif

LIBPATHS += \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../$(LIB)/vendor \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \

LDFLAGS  := $(LDFLAGS)

# Rules.

ifneq "$(TARGET)" ""
executable::   $(BIN_DEST)/$(TARGET) $(RELEASE_BIN_OBJMAP_DEST)/$(TARGET).map
endif

$(BIN_DEST)/%: $(RELEASE_BIN_DEST)/%
	$(copy-file)
	$(CHMOD) g-w $@

$(RELEASE_BIN_DEST)/% $(RELEASE_BIN_OBJMAP_DEST)/%.map:	$(CPPOBJECTS) $(CXXOBJECTS) $(COBJECTS)
	$(MKDIR) -p $(dir $(RELEASE_BIN_DEST)/$*) $(dir $(RELEASE_BIN_OBJMAP_DEST)/$*)
	$(PRELD) $(INSTR) $(LD) -Wl,-Map=$(RELEASE_BIN_OBJMAP_DEST)/$*.map $(LDFLAGS) $^ $(LIBPATHS) $(LIBS) $(MALLOC_LIBS) -o $(RELEASE_BIN_DEST)/$*

$(RELEASE_BIN_OBJMAP_DEST)/%.map: $(RELEASE_BIN_DEST)/%

clean::
	$(RM) -f $(BIN_DEST)/$(TARGET) \
	         $(RELEASE_BIN_DEST)/$(TARGET)

