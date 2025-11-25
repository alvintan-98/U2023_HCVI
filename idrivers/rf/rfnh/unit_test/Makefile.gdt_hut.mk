include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := TestRFNH_GDT_HUT.cpp
UTSO_SOURCES := TestRFNH_GDT_LibHUT.cpp
COPY_FILES   := $(wildcard *.qfc *.una) README.txt

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DVX6 -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS  := \
	-isystem  $(BOOST_DIR)/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/{corelib,testerbus} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
