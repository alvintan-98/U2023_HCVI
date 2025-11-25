include /vobs/lc-comp/cosmos/environment/make/base.mk

SUB_DIRS := unit_test

GSL := /usr/lib64

GSLINC := /usr/include/gsl

TARGET := DiagCommonSupport

FFTW := /vobs/ltx_sys/fftw
   
CPPINCS := \
	-I/vobs/ltx_sys/fftw/include \
	-I/vobs/ltx_sys/fftw/include \
	-I../../../testscape/AppsLib/MathUtilLib \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers/AwgHsb \
	-I/vobs/testscape/Extm \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/DataCore \
    -I/vobs/idrivers/rf/diag \
    -I/vobs/diags \
    -I/vobs/diags/include \
    -I/vobs/src/diags/reporting\
    -I/vobs/idrivers/rf/raven\
	-I/vobs/diags/include \
	-I/vobs/idrivers/support_lib/rf \
	-I/vobs/src \
	-I$(GSLINC) \
    

#EXTRALINLIBS := $(FFTW)/lib/libfftw.a $(FFTW)/lib/librfftw.a

WOPTIONS := -Wno-parentheses -Wno-sign-compare \
		-Wno-switch -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := DiagCommonSupport.h \
		arrayManipulationSV.h \
		GNUplotSV.h           \
		signalGenerationSV.h \
		arrayMetricsSV.h     \
		dspFiltersSV.h       \
		integerMathSV.h      \
		complexMathSV.h      \
		dspFunctionsSV.h     \
		modDemodFunctionsSV.h \
		dataSequenceMathSV.h  \
		dspMeasurementSV.h    \
		modulationStandardsSV.h \
		scalarFunctionsSV.h\
		Unison_SXP.h\
		sxp.h \
        RFMacrosFunctions.h \
        RFConnectFunctions.h \
        RFAwgModFunctions.h \
        RFNoiseFunctions.h \
        RFVector1PortFunctions.h \
        RFVector2PortFunctions.h \
        RFCalTestIDRegistry.h \
        RFCheckTestIDRegistry.h \
        RFMeasureFunctions.h \
        RFVerifyTestIDRegistry.h \
        RFInventoryFunctions.h \
        RFLoadboardFunctions.h \
        RFCommonFunctions.h \
        RFInitializeFunctions.h \
        RFSourceFunctions.h\


LIBS := \
    -lltxfftw \
	-Wl,--start-group -lgsl -lgslcblas -Wl,--end-group\

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/lib64 \
	-L/vobs/release/$(ARCH_NAME)/lib64/vendor \
	-Wl,-rpath='$$ORIGIN' \
	-Wl,-rpath='$$ORIGIN/vendor' \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

COPY_DEST    := $(ARCH_DEST)/unison/dcv/include

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
