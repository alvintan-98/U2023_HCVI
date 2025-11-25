include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := msdETIC_hw_stub

CPPSOURCES := \
	FX1Stubs/EVm_VXetics.cpp \
	FX1Stubs/EVm_Context.cpp \
	FX1Stubs/EVm_Iterator.cpp \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/idrivers \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/ltx_drivers/msd/etic/FXSys \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/ltx_drivers/msd/Core/MemoryUtils \
	-I/vobs/ltx_mtp/mtplib \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/ltx_ui/evxa \
	-I/vobs/vars/include \
	-I/vobs/objects/include \
	-I/vobs/idrivers/include \
	-I/vobs/sys/include \
	-I/vobs/bifs \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/vars/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/idrivers/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include/user \
	-I/vobs/source/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-ISolaris \
	-IFXSys/Solaris \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/OemTester \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-Wpointer-arith \
	-Wconversion \

CPPDEFS := \
	-pthread \
	\
	-DTRIL \
	-DLINUX \
	-DLINUX_TARGET \
	-DENVISION \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB \
	-Dsun4 \
	-DFORCE \
	-DEXCLUDE_DATACORE \
	\
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

LIBPATHS := \
	-L/usr/X11R6/lib \
	-L/vobs/release/$(ARCH_NAME)/extm/ovi/lib/ \

LIBS := \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \
	-ldl \
	-lovi_g \
	-lhvvi_g \
	-ldsphr_g \
	-lddp_g \
	-lhcovi_g \
	-ldighsb_g \
	-lawghsb_g \
	-lqfvi_g \
	-loem_g \
	-lltxrfftw \
	-lltxfftw \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

