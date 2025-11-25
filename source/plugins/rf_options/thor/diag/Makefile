include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := THOR_RF.utso

UNAFILES:= 

CPPSOURCES := \
	$(wildcard \
	*.cpp \
    ThorDCV/*.cpp \
    ThorDCVAuto/*.cpp \
	)

CPPINCS := \
	-I/vobs/testscape \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers/support_lib/rf \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/IDrivers/Rf16 \
	-I/vobs/source/plugins/rf_options/thor/adriver \
	-I/vobs/ltx_sys/fftw \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/generic/required/thor/$(THOR_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/generic/required/thor/$(THOR_REVISION) \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/support/rf/$(RF_REVISION) \

LIBS :=	-lDiagCommonSupport \
	-lboost_unison_filesystem \
	-lCosmLib \
	-lCap \
	-lTesterBus \
	-lDCVDatalog \
	-loem_g \
	-lexec \
	-lxs_diags \
	-lrfsupport \
	-lobjects \
	-lidrivers \
	-lbifs \
	-lthor \
	-lstgcore_comm_utils \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

NO_UNA_GEN := 0

INSTDIR := thor
DIAGNOSTICS_REVISION := $(THOR_REVISION)
include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

CSV_DEST := \
	$(addprefix $(XML_INSTALL_DIR)/$(INSTDIR)/$(THOR_REVISION)/, THOR_CALCFG.csv) \

$(XML_INSTALL_DIR)/$(INSTDIR)/$(THOR_REVISION)/%.csv: %.csv
	$(copy-file)

prebuild:: $(CSV_DEST)

clean::
	$(RM) -df $(CSV_DEST)

