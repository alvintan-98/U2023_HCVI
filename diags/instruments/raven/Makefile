include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := RAVEN.utso

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
# HBDIG_REGTEST := HBDIG_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp ) \

CPPINCS := \
	-I/vobs/bifs\
	-I/vobs/bifs/include\
	-I/vobs/bifs/include/dev \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/rf/raven \
	-I/vobs/idrivers/rf/diag \
	-I/vobs/lc-comp/ \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core/testerbus\
	-I/vobs/objects\
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source\
	-I/vobs/source/include\
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
        -I/vobs/source/plugins/rf_apps_support/adriver/include \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/vars\
	-I/vobs/vars/include\
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/diags/common/support \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/diags/instruments/raven \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/config/systems/phx_system/configurator  \
	-I/vobs/testscape\
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/testscape/Source/Core/StiUtil\
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I/vobs/testscape/Source/Core/DataCore\
	-I/vobs/idrivers/support_lib \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/system/diag \
	-I/vobs/vendor \
	-I/vobs/vendor/rohde-schwarz/SGS/InstrumentDriver \
    -isystem $(BOOST_DIR)/include \

LIBS :=	-lDiagCommonSupport \
	-lrfsupport \



DIAGNOSTICS_REVISION := $(RF_REVISION)
UNAFILES := raven_cal.una raven_cal_source_functions.una  raven_ck.una  raven_util.una  raven_vrf.una

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \


LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../support/rf/$(RF_REVISION) \



WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

# $(LOCAL_DEST)/check/DIGHBCheckRegister.o: $(HBDIG_REGTEST)

# $(HBDIG_REGTEST):
#	$(RM) -f $@
#	$(PERL) $(XML_REGTEST_GEN) HBDIG -o $@

CSV_DEST := \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, RAVENCalibration_RFCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, DEFAULT_RAVENCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, SERVICE_RAVENCALCFG.csv) \


$(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/%.csv: %.csv
	$(copy-file)	

INSTR_SPEC_XML_DIR := $(ARCH_DEST)/plugins/diagnostics/smcplus/raven/$(RF_REVISION)

INSTR_XML_FILES := \
	LTXC_RAVEN_BRICK.xml \

INSTR_XML_FILES_DEST := \
    $(addprefix $(INSTR_SPEC_XML_DIR)/, $(INSTR_XML_FILES))

$(INSTR_SPEC_XML_DIR)/%.xml: InstrSpecOptXML/%.xml
	$(copy-file)

prebuild:: $(CSV_DEST) $(INSTR_XML_FILES_DEST)
# prebuild:: $(HBDIG_REGTEST)

clean::
	$(RM) -df $(CSV_DEST)
	$(RM) -df $(INSTR_XML_FILES_DEST)
#	$(RM) -f $(HBDIG_REGTEST)

