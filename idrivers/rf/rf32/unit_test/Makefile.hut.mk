include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := RF32TestDMDxHUT.cpp RF32TestXsHUT.cpp RF32TestDualDMDxHUT.cpp HMMTestXsHUT.cpp
UTSO_SOURCES := RF32TestLibHUT.cpp  RF32TestDualLibHUT.cpp HMMTestLibHUT.cpp

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g

COPY_FILES := $(wildcard *.uno *DMDxHUT.make *DMDxHUT.qfc *DMDxHUT.una *TestXsHUT.make *TestXsHUT.una *TestXsHUT.qfc) README.txt RF_29.s2p RF_31.s2p

CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/methods/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/release/include \

TPRA_FILE := RF32TestXsHUT.tpra

include /vobs/lc-comp/cosmos/environment/make/hut.mk
