include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := TestDighsb_ClockHUT.cpp
UTSO_SOURCES := TestDighsb_ClockLibHUT.cpp

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g

COPY_FILES := TestDighsb_ClockLibHUT.utso TestDighsb_ClockHUT.qfc README.txt TestDighsb_Clock.una

CPPDEFS := \
	\
	\
	-DC_PLUSPLUS \
	-DENVISION_TC \
	-DFORCE \
	-DPHASE_EXEC_LIB \
	-DEXCLUDE_DATACORE

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/source/{bifsinclude \
	-I/vobs/source/idriversinclude \
	-I/vobs/source/objectsinclude \
	-I/vobs/source/sysinclude \
	-I/vobs/source/vars}/include \
	-I/vobs/source/include/user \
	-I/vobs/source/{bifsinclude/user \
	-I/vobs/source/idriversinclude/user \
	-I/vobs/source/objectsinclude/user \
	-I/vobs/source/sysinclude/user \
	-I/vobs/source/vars}/include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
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
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/methods/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
