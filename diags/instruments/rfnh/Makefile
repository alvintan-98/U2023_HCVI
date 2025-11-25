include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl
HBDIG_REGTEST := HBDIG_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp dev/*.cpp) \

UNAFILES := rfnh_ck.una

CPPINCS := \
	-I/vobs/idrivers/rf/rfnh \
	-I/vobs/idrivers/rf/diag \
	-I/vobs/diags/common/support \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs/include \
	-I/vobs/diags/instruments/rfnh/ \
	-I/vobs/diags/instruments/rfnh/check \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/config/systems/phx_system/configurator \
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
	-I/vobs/idrivers/system/diag \

LIBS := \
	-lDiagCommonSupport \
	-lrfnh \

DIAGNOSTICS_REVISION := $(RF_REVISION)
LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \
	
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/rfnh_ck.o: $(HBDIG_REGTEST)

$(HBDIG_REGTEST):
	$(RM) -f $@
	$(PERL) $(XML_REGTEST_GEN) HBDIG -o $@

CSV_DEST := \
	$(addprefix $(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/, rfnh_ck.una) \
  
$(XML_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/%.csv: %.csv
	$(copy-file)  --force --remove-destination --preserve=mode 

prebuild:: $(CSV_DEST) 


clean::
	$(RM) -d $(CSV_DEST)
	$(RM) -f $(HBDIG_REGTEST)


# need to build libRFNH_Check.so library (do not use UTSO rule for RFNH_Check as it does not prefix with it "lib")
TARGET := RFNH_Check

INSTDIR := rfnh
UTSO := $(INSTDIR).so
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/diagnostics/tasklibs/$(INSTDIR)/$(DIAGNOSTICS_REVISION)

LIBPATHS:= \
	-L$(PLUGIN_LIB_DEST) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(ARCH_DEST)/plugins/idrivers/required/rf/rfnh/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/rf/rfnh/$(RF_REVISION) \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/library.mk

diags:: $(PLUGIN_LIB_DEST)/lib$(TARGET).so


# 3rd party section:

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)
REVISION := $(shell cat /vobs/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString  | sed '/^$$/d')

ifeq "$(REVISION)" ""
REVISION := Rev1
endif

NH_DIAG_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/diagnostics
NH_DIAG_CHECK_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/diagnostics/check

3pdi:: \
	$(NH_DIAG_DEST)/Makefile \
	$(NH_DIAG_DEST)/rfnh_ck.una \
	$(NH_DIAG_DEST)/rfnh_ck.xml \
	$(NH_DIAG_DEST)/calibration_revisions_xml.txt \
	$(NH_DIAG_CHECK_DEST)/Functions.cpp              \
	$(NH_DIAG_CHECK_DEST)/PlotWrapper.cpp            \
	$(NH_DIAG_CHECK_DEST)/PlotWrapper.h              \
	$(NH_DIAG_CHECK_DEST)/RFNHCheckTestIDRegistry.h  \
	$(NH_DIAG_CHECK_DEST)/RFNH_Check.cpp             \
	$(NH_DIAG_CHECK_DEST)/RFNH_Check.h               \
	$(NH_DIAG_CHECK_DEST)/RFNH_CheckLib.cpp          \
	$(NH_DIAG_CHECK_DEST)/RFPlotterSettings.cpp      \
	$(NH_DIAG_CHECK_DEST)/RFPlotterSettings.h        \
	$(NH_DIAG_CHECK_DEST)/rfnh_ck.cpp                \
	$(NH_DIAG_CHECK_DEST)/rfnh_ck.h                  \

$(NH_DIAG_DEST)/Makefile: Makefile.diagnostics.3pdi
	$(copy-file)

$(NH_DIAG_DEST)/%: %
	$(copy-file)

$(NH_DIAG_CHECK_DEST)/%: %
	$(copy-file)

	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) ARCH_NAME=$(ARCH_NAME) --directory=$(NH_DIAG_DEST) all


