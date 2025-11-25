#------------------------------------------------------------------------------
# Include this makefile in subdirectories of /vobs/diags/instruments 
#------------------------------------------------------------------------------

CPPDEFS := \
	$(CPPDEFS) \
	-DC_PLUSPLUS \
	-DPHASE_EXEC_LIB \

CPPINCS := \
	$(CPPINCS) \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/system/diag \
	-I/vobs/src \

# The big long $(notdir... finds all header files that
# are in the same directories as all the CPPSOURCES

CPPINC_FILES := $(notdir $(wildcard $(addsuffix *.h*,$(sort $(dir $(CPPSOURCES))))))

PWD := $(shell pwd)

ifndef INSTDIR
	INSTDIR := $(notdir $(PWD))
endif

ifndef DIAGNOSTICS_REVISION
include /vobs/build/make/revisions.mk
endif

ifndef UTSO_INSTALL_DIR
	UTSO_INSTALL_DIR := $(ARCH_DEST)/plugins/diagnostics/tasklibs/$(INSTDIR)/$(DIAGNOSTICS_REVISION)
endif

ifndef XML_INSTALL_DIR
	XML_INSTALL_DIR := $(ARCH_DEST)/plugins/diagnostics/tasks/
endif

ifndef UNA_INSTALL_DIR
	UNA_INSTALL_DIR := $(ARCH_DEST)/plugins/diagnostics/una/
endif

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

ifeq ($(origin XMLFILES), undefined)
	XMLFILES := $(filter-out calibration_revisions.xml, $(wildcard *.xml))
endif

ifeq ($(origin UNOFILES), undefined)
	UNOFILES := $(filter-out calibration_revisions_library.uno, $(wildcard *.uno))
endif

ifndef NO_UNA_GEN
ifeq ($(origin UNAFILES), undefined)
	UNAFILES := $(XMLFILES:%.xml=%.una)
endif
endif

ifeq ($(origin LIBRARYUNOFILES), undefined)
	LIBRARYUNOFILES := $(XMLFILES:%.xml=%_library.uno)
endif

# SPR 139858 - UTSO_VOBS are under LTXC_DIAG_PATH (/vobs/diags/instruments/$INSTDIR)
# HSIO libraries go in the same place so that '$$ORIGIN' finds them
RELEASE_LIB_DEST := /vobs/diags/instruments/$(INSTDIR)/$(ARCH_NAME)/$(subst $(ARCH_DEST)/,,$(UTSO_INSTALL_DIR))

ifeq ($(origin UTSO), undefined)
	UTSO := $(INSTDIR).utso
endif

# Check to see if UTSO has a non-empty value.  If so, define the following
# three macros.  If UTSO is undefined, a library with the default name will be
# created (see above ifeq).  If UTSO is defined but empty, no library will be
# created.
ifdef UTSO
  UTSO_DEST := $(UTSO_INSTALL_DIR)/$(UTSO)
endif

# In this context, $$ORIGIN is relative to UTSO_INSTALL_DIR $(ARCH_DEST)/unison/dcv/tasklibs/$(INSTDIR)
LIBPATHS := \
	$(LIBPATHS) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB)/vendor \

LIBS := \
	$(LIBS) \
	-ldebug_vars \
	-lvars \
	-ldiags \

LDFLAGS := \
	$(LDFLAGS) \
	-shared \

XML_UNA_GEN := /vobs/diags/common/scripts/xml_to_una.pl
MAKEFILE_UNO_GEN := /vobs/diags/common/scripts/makefile_to_uno.pl

XML_DEST := $(XMLFILES:%=$(XML_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%)
UNO_DEST := $(UNOFILES:%=$(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%)
UNA_DEST := $(UNAFILES:%=$(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%)
LIBRARY_UNO_DEST := $(LIBRARYUNOFILES:%=$(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%)

include /vobs/lc-comp/cosmos/environment/make/diag_compile.mk

$(UTSO_DEST): $(CPPOBJECTS)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LD) $(LDFLAGS) $(LIBPATHS) $(LIBS) -o $@ $^
	$(CHMOD) go-w $@

$(XML_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%.xml: %.xml
	$(copy-file)	

$(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%.uno: %.uno
	$(copy-file)

$(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%.una: %.una
	$(copy-file)

ifndef NO_UNA_GEN
%.una: %.uno %.xml
	$(RM) -f $@
	$(PERL) $(XML_UNA_GEN) $(*).xml -uno $*
endif

CAL_SRC  := $(wildcard calibration_revisions.xml)
CAL_DEST := $(CAL_SRC:%=$(XML_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%)

# The big long $(notdir... finds all header files that
# are in the same directories as all the CPPSOURCES

%_library.uno: Makefile
	echo $(PERL) $(MAKEFILE_UNO_GEN) "$(CPPSOURCES)" "$(CPPINCS)" "$(CPPINC_FILES)" $(*)_library.uno
	$(PERL) $(MAKEFILE_UNO_GEN) "$(CPPSOURCES)" "$(CPPINCS)" "$(CPPINC_FILES)" $(*)_library.uno

dumpy::
	echo $(wildcard $(addsuffix *.h*,$(sort $(dir $(CPPSOURCES)))))

prebuild:: $(UNAFILES) $(LIBRARYUNOFILES) $(UNA_DEST) $(XML_DEST) $(LIBRARY_UNO_DEST) $(UNO_DEST) $(CAL_DEST)
library:: $(UTSO_DEST)
diags:: $(UNAFILES) $(UTSO_DEST)
install_diags:: prebuild library

%/:
	$(MKDIR) -p $@

# Build RegTest.h files.
ifdef REGTEST_TYPE
  RTTYPE := $(REGTEST_TYPE)
else
  RTTYPE := PHX
endif

%_RegTest.h:
	$(RM) -f $@
	$(PERL) /vobs/diags/common/scripts/xml_to_regTest.pl $(subst _RegTest.h,,$(notdir $(@))) $(RTTYPE) -o $@

# For on-fly dependency generation

prebuild::
	echo LIBRARY_DEPENDENCIES $(CURDIR) $(UTSO) $(LIBS) 

clean::
	$(RM) -rf $(UNAFILES) $(UTSO_DEST) $(XML_DEST) $(UNO_DEST) \
	          $(UNA_DEST) $(REGTEST_HEADERS) $(ARCH_NAME) $(CAL_DEST)

