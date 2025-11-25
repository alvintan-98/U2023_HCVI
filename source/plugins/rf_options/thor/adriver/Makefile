include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

CPPDEFS := -DC_PLUSPLUS=1
CPPINCS := \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/diags/include \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
    -I/vobs/testscape \
    -I/vobs/bifs/include/user \
    -I/vobs/lc-comp \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/idrivers \
    -I/vobs/idrivers/include \
    -I/vobs/idrivers/include/dev \
    -I/vobs/idrivers/include/user \
    -I/vobs/idrivers/support_lib/rf \
    -I/vobs/objects/include \
    -I/vobs/objects/include/dev \
    -I/vobs/objects/include/user \
    -I/vobs/source/include \
    -I/vobs/source/include/user \
    -I/vobs/testscape/Source/Core/MathLib \
    -I/vobs/testscape/Source/IDrivers \
    -I/vobs/testscape/Source/IDrivers/Inventory \
    -I/vobs/testscape/Source/IDrivers/Rf16 \
    -I/vobs/src/include \
    -I/vobs/vars/include \
    -I/vobs/vars/include/dev \
    -I/vobs/vars/include/user \
    -I/vobs/vendor \
    -I/vobs/vendor/rohde-schwarz/SGS/InstrumentDriver \
    -I/vobs/source/plugins/rf_options/thor/adriver \

TARGET:= thor
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/generic/required/thor/$(THOR_REVISION)

CPPSOURCES := $(wildcard \
    thor_driver/Ecbits/*.cpp \
    thor_driver/NRP/*.cpp \
    thor_driver/SOLTMath/*.cpp \
    thor_driver/Support/HPRF*.cpp \
    thor_driver/Thor/*.cpp \
    *.cpp)

LIBS:= \
	-lnrp \
	-lCosmLib \
	-lInstrGeneric \
	-lTesterBus \
	-loem_g \
	-lexec \
	-lidrivers \
	-lvars \
	-lbifs \
	-lobjects \
	-lrfsupport \

LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../../$(LIB)/vendor \
    -L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../support/rf/$(RF_REVISION) \

LDFLAGS += 


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild:: $(ARCH_DEST)/plugins/generic/required/thor/$(THOR_REVISION)/include/HPRF_AppSupport.h

$(ARCH_DEST)/plugins/generic/required/thor/$(THOR_REVISION)/include/HPRF_AppSupport.h: thor_driver/Support/HPRF_AppSupport.h
	$(copy-file-without-doxygen)

export PROJECT_NAME := ThorRF
# VOB_PATH is obsolete / unnecessary.
export INPUT := ../doc ./include
export IMAGE_PATH := $(INPUT) ../doc/img


DOC_REVISION := $(THOR_REVISION)
include /vobs/lc-comp/cosmos/environment/make/driver_doc.mk

#------------------------------------------------------------------------------
# Rules to clean up.
#------------------------------------------------------------------------------

clean::
	$(RM) -rf $(DOC_DEST) $(LIB_DEST)

