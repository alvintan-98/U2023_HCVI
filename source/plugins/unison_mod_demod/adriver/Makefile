include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk


CPPDEFS := -DC_PLUSPLUS=1
CPPINCS := \
    -I./include \
    -I./user_api \
    -I./mod_calibration \
    -I./rf_measurements \
    -I../idriver \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \
    -I/vobs/source/include/user/ \
    -I/vobs/vars/include/user/ \
    -I/vobs/idrivers/include/user/ \
    -I/vobs/bifs/include/user \
    -I/vobs/idrivers \
    -I/vobs/idrivers/include \
    -I/vobs/idrivers/include/dev \
    -I/vobs/idrivers/include/user \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/ltx_mtp \
    -I/vobs/ltx_ui \
    -I/vobs/objects/include \
    -I/vobs/objects/include/dev \
    -I/vobs/objects/include/user \
    -I/vobs/source/include \
    -I/vobs/source/include/user \
    -I/vobs/src/include \
    -I/vobs/vars/include \
    -I/vobs/vars/include/dev \
    -I/vobs/vars/include/user \
    -I/vobs/source/plugins/include \
    -I/vobs/ltx_libs/ \

TARGET:= unison_mod_demod
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/generic/required/unison_mod_demod/$(MDMOD_REVISION)
#STRIP_LD_FLAGS := --strip-debug
CPPSOURCES := $(wildcard user_api/*.cpp mod_calibration/*.cpp rf_measurements/*.cpp)
COPY_SOURCES := $(wildcard include/*.h)
COPY_DEST := $(ARCH_DEST)/plugins/generic/required/unison_mod_demod/$(MDMOD_REVISION)
AR_LIBS := $(wildcard /vobs/source/plugins/unison_mod_demod/adriver/lib/*.a)

$(COPY_DEST): $(COPY_SOURCES)
	$(copy-file-without-doxygen)

$(PLUGIN_LIB_DEST)/lib$(TARGET).so: $(AR_LIBS)


LIBS:= \
    -ldatabuffer \
    $(AR_LIBS) \
    -lltxfftw \
    -lltxrfftw \
    -lplugins \

LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

INTEL_MKL_PATH := /user/tools/LINUX/Development/intel-2019.5.281/compilers_and_libraries_2019.5.281/linux/mkl/lib/intel64/

LIBS += \
    -Wl,--start-group $(INTEL_MKL_PATH)/libmkl_intel_lp64.a $(INTEL_MKL_PATH)/libmkl_gnu_thread.a $(INTEL_MKL_PATH)/libmkl_core.a $(INTEL_MKL_PATH)/libmkl_blacs_intelmpi_lp64.a -Wl,--end-group \
    -Wl,--exclude-libs,libmkl_intel_lp64.a:libmkl_gnu_thread.a:libmkl_core.a:libmkl_blacs_intelmpi_lp64.a \
    -lgomp  -lpthread -lm -ldl


LDFLAGS +=

CPPDEFS += -DUNISON -DUSE_NS -DUSEDSPFILTERTYPE

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

export PROJECT_NAME := ModDemod RF Library
# VOB_PATH is obsolete / unnecessary.
export INPUT := ../doc ./include
export IMAGE_PATH := $(INPUT) ../doc/img


DOC_REVISION := $(MDMOD_REVISION)

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/driver_doc.mk

#------------------------------------------------------------------------------
# Rules to clean up.
#------------------------------------------------------------------------------

clean::
	$(RM) -rf $(DOC_DEST) $(LIB_DEST)

