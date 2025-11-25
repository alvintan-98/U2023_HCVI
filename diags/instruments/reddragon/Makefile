include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := REDDRAGON.utso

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
	-I/vobs/idrivers/rf/reddragon \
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
	-I/vobs/diags/instruments/reddragon \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/config/systems/phx_system/configurator  \
	-I/vobs/testscape\
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/testscape/Source/Core/StiUtil\
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I/vobs/testscape/Source/Core/MathLib\
	-I/vobs/idrivers/support_lib \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/system/diag \
	-I/vobs/vendor \
	-I/vobs/vendor/rohde-schwarz/SGS/InstrumentDriver \
    -I/vobs/source/plugins/unison_mod_demod/adriver/include \
    -I/vobs/source/plugins/unison_mod_demod/adriver/mod_calibration \
    -isystem $(BOOST_DIR)/include \
    -I$(RAPIDJSON_DIR) \

LIBS := \
	-lDiagCommonSupport \
	-lrfsupport \
	-lRedDragonSupport \


DIAGNOSTICS_REVISION := $(RF_REVISION)
UNAFILES := reddragon_cal.una reddragon_cal_source_functions.una  reddragon_ck.una  reddragon_util.una  reddragon_vrf.una

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \


LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../support/rf/$(RF_REVISION) \



WOPTIONS := -Wno-maybe-uninitialized -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-value -Wno-unused-variable -Wno-unused-but-set-variable -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

# $(LOCAL_DEST)/check/DIGHBCheckRegister.o: $(HBDIG_REGTEST)

# $(HBDIG_REGTEST):
#	$(RM) -f $@
#	$(PERL) $(XML_REGTEST_GEN) HBDIG -o $@

CSV_DEST := \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, REDDRAGONCalibration_RFCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, DEFAULT_REDDRAGONCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, SERVICE_REDDRAGONCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, INCREMENTAL_REDDRAGONCALCFG.csv) \


$(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/%.csv: %.csv
	$(copy-file)	

INSTR_SPEC_XML_DIR := $(ARCH_DEST)/plugins/diagnostics/smcplus/reddragon/$(RF_REVISION)

INSTR_XML_FILES := \
	LTXC_REDDRAGON_BRICK.xml \

INSTR_XML_FILES_DEST := \
    $(addprefix $(INSTR_SPEC_XML_DIR)/, $(INSTR_XML_FILES))

$(INSTR_SPEC_XML_DIR)/%.xml: InstrSpecOptXML/%.xml
	$(copy-file)

prebuild:: $(CSV_DEST) $(INSTR_XML_FILES_DEST)
# prebuild:: $(HBDIG_REGTEST)

clean::
	$(RM) -d $(CSV_DEST)
	$(RM) -d $(INSTR_XML_FILES_DEST)
#	$(RM) -f $(HBDIG_REGTEST)

