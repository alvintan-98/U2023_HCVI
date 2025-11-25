include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

# copy XDB register definition files to unison_addons
COPY_SRC_DIR := /vobs/idrivers/XDB/Phoenix/derived/registers
COPY_DEST_DIR := /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/adriver/
3PDI_SRC := $(COPY_SRC_DIR)/PHX_RF32_ADAPTER.h $(COPY_SRC_DIR)/PHX_VIPER_TOPHAT.h 
3PDI_CP:= $(patsubst $(COPY_SRC_DIR)/%.h,$(COPY_DEST_DIR)/include/%.h,$(3PDI_SRC))



BOARD_NAME := PHX_VIPER
#REG_TEST_FILE := $(BOARD_NAME)_RegTest.h


#Dont Generate UNA File because compile fails whwen creating viper una files
NO_UNA_GEN := $TRUE

UTSO := libviper_dcv_lib.so

CPPSOURCES := \
    $(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp) \

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
    -I/vobs/idrivers/config \
    -I/vobs/testscape/Source/Idrivers/ \
    -I/vobs/lc-comp/core/testerbus \
    -I/$(ARCH_DEST)/$(LIB) \
    -I/$(ARCH_DEST)/plugins/generic/optional/viper/$(VIPER_REVISION) \
	-I/$(ARCH_DEST)/plugins/diagnostics/required/tailor/viper/$(VIPER_REVISION)/include \
	-I/vobs/source/plugins/tailor_3p_instruments/viper/diag/include \
	-I/vobs/source/plugins/tailor_3p_instruments/viper/adriver/ \

LIBPATHS := \
    -L/vobs/release/$(ARCH_NAME)/plugins/generic/required/viper/$(VIPER_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../generic/required/viper/$(VIPER_REVISION) \

LIBS := \
    -lDcvApi \
    -lDiagCommonSupport \
    -lpthread \
    -lTesterBus \
    -lInstrGeneric \
    -lDCVDatalog \
	-lviper \

INSTDIR := viper
DIAGNOSTICS_REVISION := $(VIPER_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk




COPY_DEST := $(XML_INSTALL_DIR)/$(INSTDIR)/$(VIPER_REVISION)

#prebuild:: /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/diag/include/PHX_VIPER.h

#/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/diag/include/PHX_VIPER.h: /vobs/idrivers/XDB/Phoenix/derived/registers/PHX_VIPER.h
	#$(copy-file)



#XML_REGTEST_GEN := /vobs/diags/common/scripts/xml_to_regTest.pl

prebuild:: $(COPY_DEST)/$(REG_TEST_FILE)

$(COPY_DEST)/$(REG_TEST_FILE): $(REG_TEST_FILE)
	$(copy-file)

#$(REG_TEST_FILE):
#	$(RM) -f $@
#	$(PERL) $(XML_REGTEST_GEN) $(BOARD_NAME) -3pdi

#clean::
#	$(RM) -f $(COPY_DEST)/include/$(REG_TEST_FILE)
#	$(RM) -f $(REG_TEST_FILE)







