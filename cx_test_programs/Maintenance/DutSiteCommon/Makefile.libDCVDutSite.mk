include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET	:= DCVDutSite

CPPSOURCES := \
	$(wildcard *.cpp) \

CPPINCS=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/src/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/ltx_mtp \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects/include\
	-I/vobs/diags\
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/ltx_libs \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I/vobs/release/$(ARCH_NAME)/idrivers \

LIBPATHS:=\
        -L/vobs/release/$(ARCH_NAME)/extm/ovi/lib \

LIBS	:=\
	-lovi_g\
	-lhvvi_g\
	-ldsphr_g\
	-lawghsb_g\
	-ldighsb_g\
	-lhcovi_g\
	-lddp_g\
	-loem_g\
	-lDCVDatalog\
	-ldiags\

CPPDEFS := \
	-DSOLARIS\
	-DIDRIVERS_EXPORTS\
	-DEXCLUDE_DATACORE\
	-Dunix\
	-DLinux\

CPPFLAGS += \
	-fno-builtin \

WOPTIONS := -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
