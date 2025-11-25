include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := TestRFMacrosFunctionsEUT.cpp 
UTSO_SOURCES := TestRFMacrosFunctionsLibEUT.cpp 

COPY_FILES := \
	TestRFMacrosFunctionsEUT.utso \
	TestRFMacrosFunctions.uno \

CPPDEFS := -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DEXCLUDE_DATACORE -DPHASE_EXEC_LIB -DUNISON

CPPINCS := \
	-I$(GPIB_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/sys/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/diags \
	-I/vobs/diags/common/support \
	-I/vobs/diags/include \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
    -I/vobs/ltx_libs/include \
	-I/vobs/dmd/system/include \
    -I/vobs/diags/common/support \
    -I/vobs/ltx_sys/fftw \
	-I/vobs/idrivers/system/diag \
	-I/vobs/lc-comp/core \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-isystem $(BOOST_DIR)/include \
	-I/user/tools/linux/Development/gsl/v1.9/2.6.32/i686/include \
	-I/vobs/idrivers/support_lib/rf \
	-I/vobs/objects \
	-I/vobs/vars \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/lib64 \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	
WOPTIONS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \
	-Wno-error \
	-Wwrite-strings \
	-Wreturn-type \
	-Werror

LIBS := \
	-lUTLSupport \
	-lDMDServices \
	-lrfsupport \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
