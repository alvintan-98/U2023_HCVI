include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(GPIB_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/ima/system/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I$(RSSGS_DIR)/InstrumentDriver \
	-I$(RSSGS_DIR)/InstrumentDriver/VisaHeader \

TARGET := PxiConfig
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/required/PXI/$(PXI_REVISION)

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB)/vendor \

LIBS := -lPxiInfrastruc -loem_g -lboost_unison_regex  -lscpi_support

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
