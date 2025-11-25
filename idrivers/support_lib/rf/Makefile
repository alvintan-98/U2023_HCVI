include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/rf/$(RF_REVISION)
MKL := /user/tools/LINUX/Development/intel-2019.5.281/mkl/

CPPDEFS := \
	-DGCC\
	-DV3\
	-DC_PLUSPLUS=1\
	-DEXCLUDE_DATACORE\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs\
	-I/vobs/bifs/include\
	-I/vobs/bifs/include/{user,dev}\
	-I/vobs/diags/include\
	-I/vobs/idrivers\
	-I/vobs/idrivers/include\
	-I/vobs/idrivers/include/{user,dev}\
	-I/vobs/lc-comp\
	-I/vobs/lc-comp/{core,cosmos}\
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs/include\
	-I/vobs/ltx_mtp\
	-I/vobs/ltx_sys\
	-I/vobs/ltx_sys/fftw\
	-I/vobs/objects/include\
	-I/vobs/objects/include/{user,dev}\
	-I/vobs/source\
	-I/vobs/source/include\
	-I/vobs/source/include/{user,dev}\
	-I/vobs/src\
	-I/vobs/src/include\
	-I/vobs/sys/include\
	-I/vobs/testscape\
	-I/vobs/testscape/Source/Core/{MathLib,StiUtil,SolarisPort}\
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/vars\
	-I/vobs/vars/include\
	-I/vobs/vars/include/{user,dev}\
	-I/vobs/vendor\
	-I/vobs/vendor/rohde-schwarz/SGS/InstrumentDriver\
	-I$(MKL)/include\

CPPFLAGS += -Wno-array-bounds

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB)/vendor \

LIBS := \
	-loem_g \
	-lusb-1.0 \
	-lTesterBus \
	-Wl,--start-group ${MKL}/lib/intel64/libmkl_intel_lp64.a ${MKL}/lib/intel64/libmkl_gnu_thread.a ${MKL}/lib/intel64/libmkl_core.a ${MKL}/lib/intel64/libmkl_blacs_intelmpi_lp64.a -Wl,--end-group\
	-lgomp -lpthread -lm -ldl \

TARGET:= rfsupport

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


