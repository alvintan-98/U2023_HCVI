include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO := VS1KDiagTask.so 

CPPSOURCES := $(wildcard *.cpp check/*.cpp cal/*.cpp verify/*.cpp linked/*cpp)

CPPDEFS := $(CPPDEFS) -DEXCLUDE_DATACORE  # for Sba.h

UNAFILES := vs1k_cal.una  vs1k_ck.una  vs1k_vrf.una

#FROG Temporary hack until we get linked vs1khdw.h out of diags
CPPDEFS := $(CPPDEFS) -DVS1K_IS_DIAG

CPPINCS := \
	-I/vobs/idrivers/vi/vs1k \
	-I/vobs/idrivers/vi/diag \
	-I/vobs/diags/common/support \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/objects/include/object_access \
	-I/vobs/src/ev_com/include \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/idrivers/system/diag \


LIBS := -lDCVDatalog -lDiagCommonSupport -lDcvApi

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk
