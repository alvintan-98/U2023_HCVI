#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an cx_diag.
#
# Various make variables may be set before including this file including:
# CPPSOURCES, CPPINCS, CPPDEFS, LIBS, LIBPATHS and TARGET
#
#------------------------------------------------------------------------------

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(filter-out StdAfx.cpp, $(wildcard *.cpp))
endif

CPPINCS := $(CPPINCS) \
    -isystem $(BOOST_DIR)/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I/vobs/release/$(ARCH_NAME)/idrivers/system \
	-I/vobs/release/3pdi/include \
    -I/vobs/testscape \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/Core/StiUtil \
    -I/vobs/testscape/Source/Core/SolarisPort \
    -I/vobs/testscape/Source/Core/StepDll \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/cx_test_programs \
    -I/vobs/cx_test_programs/Maintenance/DutSiteCommon \
    -I/vobs/testscape/Source/Core/MathLib \
    -I/vobs/ltx_drivers \
    -I/vobs/ltx_drivers/msd/Core/Include \
    -I/vobs/src/include \
    -I/vobs/src/include/FX1 \
	-I/vobs/objects/include \
    -I/vobs/ltx_mtp \
    -I/vobs/ltx_ui \
    -I/vobs/ltx_libs \
    -I/vobs/diags/include \
	-I/vobs/testscape/Source/Envision/WinInclude/rdbu \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/vars/include/user \
	-I/vobs/src \

CPPDEFS := $(CPPDEFS) \
    -DSOLARIS \
    -DIDRIVERS_EXPORTS \
    -DEXCLUDE_DATACORE \
    -Dunix \
    -DLinux

CPPFLAGS += \
    -fno-builtin \
    -Wall \
    -Wno-non-virtual-dtor \
    -Wno-reorder \

# In this context, ORIGIN is /opt/ltx/releases/$(TARGET_NAME)/$(ARCH_NAME)/extm/cx/lib
LIBPATHS:= \
	$(LIBPATHS) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
    -Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)/vendor \

LIBS := \
    $(LIBS) \
    -lovi_g \
    -lhvvi_g \
    -ldsp_g \
    -ldsphr_g \
    -lawghsb_g \
    -ldighsb_g \
    -lhcovi_g \
    -loem_g \
    -lDCVDatalog \
    -lDCVLoadboard \
    -lltxfftw \
    -lltxrfftw \
    -lTesterBus \

# Tell the linker to report an error if there are any undefined symbols.
# This problem can usually be fixed by adding the appropriate library to the
# $(LIBS) list above, but preferably in the local diag Makefile.
LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

# Optimized version should not use -O2 because
# this may lead to problems and extra warnings

ifeq ($(BUILD_TYPE),dbg)
OPTIMIZATION_OPTIONS := -g -DDEBUG
else
OPTIMIZATION_OPTIONS := -DNDEBUG
endif

ifeq ($(origin TARGET), undefined)
    PWD := $(shell pwd)
    TARGET := $(notdir $(PWD))
endif

ifndef DIAGNOSTICS_REVISION
include /vobs/build/make/revisions.mk
endif

ifndef LIB_DEST
    LIB_DEST := $(ARCH_DEST)/plugins/support/xdiag_support/$(DIAGNOSTICS_REVISION)
endif

include /vobs/lc-comp/cosmos/environment/make/compile.mk

TEST_TARGET := $(LIB_DEST)/$(TARGET)


# Setting NO_VALGRIND in make files prevents this test case
# from running when DO_VALGRIND is set
ifdef DO_VALGRIND
ifdef NO_VALGRIND
NO_RUNTEST := yes
endif
endif

# Setting NO_HELGRIND in make files prevents this test case
# from running when DO_HELGRIND is set
ifdef DO_HELGRIND
ifdef NO_HELGRIND
NO_RUNTEST := yes
endif
endif

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------

library:: $(LIB_DEST)/$(TARGET)

$(LIB_DEST)/$(TARGET): $(CPPOBJECTS)
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(PRELD) $(LD) $(LDFLAGS) $^ $(LIBPATHS) $(LIBS) -shared -o $@
	$(CHMOD) go-w $@


#------------------------------------------------------------------------------
# Patterns.
#------------------------------------------------------------------------------

ifndef PAT_DEST
    PAT_DEST := $(ARCH_DEST)/extm/cx/bin/patterns
endif

ifeq ($(origin RELEASE_PAT_DEST), undefined)
    RELEASE_PAT_DEST := /vobs/release/$(ARCH_NAME)/$(subst $(ARCH_DEST)/,,$(PAT_DEST))
endif

ifndef PAT_SRCS
#    PAT_SRCS := $(wildcard *.ds)
endif PAT_SRCS

ifndef PAT_OBJS
    PAT_OBJS := $(PAT_SRCS:%.ds=$(PAT_DEST)/%.do)
endif

DDAS := /vobs/ltx_drivers/msd/linux/bin/DDas

# Rules.

postbuild:: $(PAT_OBJS)

$(PAT_DEST)/%: $(RELEASE_PAT_DEST)/%
	$(copy-file)

$(RELEASE_PAT_DEST)/%.do: %.ds $(DDAS)
	mkdir -p $(dir $@)
	$(DDAS) $(DIGITAL_TARGET) -o $@ $<

prebuild::
	echo LIBRARY_DEPENDENCIES $(CURDIR) $(LIB_PREFIX)$(TARGET) $(LIBS)

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -rf $(PAT_OBJS)
	$(RM) -rf $(LIB_DEST)/$(TARGET)

