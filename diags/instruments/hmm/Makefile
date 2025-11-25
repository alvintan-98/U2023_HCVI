include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := HMM.utso

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
#HMM_REGTEST := HMM_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp dev/*.cpp util/*.cpp) \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/rf/hmm \
	-I/vobs/idrivers/rf/diag \
	-I/vobs/diags/common/support \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs/include \
    -I/vobs/diags/include/dev \
	-I/vobs/diags/instruments/hmm \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/config/systems{,/phx_system} \
	-I/vobs/idrivers/config/systems/phx_system/configurator  \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/testscape/Source/Core/StiUtil\
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I$(RSSGS_DIR)/InstrumentDriver \
	-I/vobs/vendor \

LIBS := \
	-lDiagCommonSupport \
	-lnrp \

DIAGNOSTICS_REVISION := $(RF_REVISION)
LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

#$(LOCAL_DEST)/check/HMMCheckRegister.o: $(HMM_REGTEST)

#$(HMM_REGTEST):
#	$(RM) -f $@
#	$(PERL) $(XML_REGTEST_GEN) HMM -o $@

CSV_DEST := \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, HMMCalibration_HMMCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, DEFAULT_HMMCALCFG.csv) \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/, SERVICE_HMMCALCFG.csv) \


$(XML_INSTALL_DIR)/$(INSTDIR)/$(RF_REVISION)/%.csv: %.csv
	$(copy-file)	

INSTR_SPEC_XML_DIR := $(ARCH_DEST)/plugins/diagnostics/smcplus/hmm/$(RF_REVISION)

INSTR_XML_FILES := \
	LTXC_RF32_HMM.xml \

INSTR_XML_FILES_DEST := \
    $(addprefix $(INSTR_SPEC_XML_DIR)/, $(INSTR_XML_FILES))

$(INSTR_SPEC_XML_DIR)/%.xml: InstrSpecOptXML/%.xml
	$(copy-file)

prebuild:: $(CSV_DEST) $(INSTR_XML_FILES_DEST)
#prebuild:: $(HMM_REGTEST)

clean::
	$(RM) -d $(CSV_DEST)
	$(RM) -d $(INSTR_XML_FILES_DEST)
#	$(RM) -f $(HMM_REGTEST)

