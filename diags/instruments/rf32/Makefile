include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

UTSO := RF32.utso

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
HBDIG_REGTEST := HBDIG_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp dev/*.cpp) \

UNAFILES := rf32_cal.una  rf32_ck.una  rf32_dev.una  rf32_util.una  rf32_vrf.una

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib \
	-I/vobs/idrivers/rf/rf32 \
	-I/vobs/idrivers/rf/diag \
	-I/vobs/diags/common/support \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs/include \
	-I/vobs/diags/instruments/rf32 \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/config/systems/phx_system/configurator  \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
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
	-I/vobs/objects \
	-I/vobs/source \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/idrivers/system/diag \

LIBS := \
	-lDiagCommonSupport \
	-lrfsupport \


DIAGNOSTICS_REVISION := $(RF_REVISION)
LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../support/rf/$(RF_REVISION) \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/DIGHBCheckRegisters.o: $(HBDIG_REGTEST)

$(HBDIG_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) HBDIG -o $@

CSV_DEST := \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, RF32Calibration_RFCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, DEFAULT_RFCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, SERVICE_RFCALCFG.csv) \

$(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/%.csv: %.csv
	$(copy-file)	

INSTR_SPEC_XML_DIR := $(ARCH_DEST)/plugins/diagnostics/smcplus/rf32/$(RF_REVISION)

INSTR_XML_FILES := \
	LTXC_RF32_BRICK.xml \

INSTR_XML_FILES_DEST := \
    $(addprefix $(INSTR_SPEC_XML_DIR)/, $(INSTR_XML_FILES))

$(INSTR_SPEC_XML_DIR)/%.xml: InstrSpecOptXML/%.xml
	$(copy-file)

prebuild:: $(CSV_DEST) $(INSTR_XML_FILES_DEST)

clean::
	$(RM) -d $(CSV_DEST)
	$(RM) -d $(INSTR_XML_FILES_DEST)
	$(RM) -f $(HBDIG_REGTEST)

