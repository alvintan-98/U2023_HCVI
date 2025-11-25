include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := extm_g

CPPSOURCES := extm_shared.cpp
CSOURCES :=

CPPDEFS := \
	-DWS6 \
	-DHOME_COMPILE \
	-DCX_WRAPPER \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	-DUNIX \
	-Dlinux \

CPPINCS := \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape \
	-I/vobs/testscape/Extm \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/ltx_sys \
	-I/vobs/src/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/diags/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \

LIBS := \
	-lovi_g \
	-lhvvi_g \
	-ldsphr_g \
	-lhcovi_g \
	-ldighsb_g \
	-lawghsb_g \
	-lltxrfftw \
	-lltxfftw \
	-lqtmu_g \
	-lqfvi_g \
	-ldctm_g \
	-lddp_g \
	-loem_g \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-lltxgpib \
	-lm \
	-lpthread \
	-lnsl \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
