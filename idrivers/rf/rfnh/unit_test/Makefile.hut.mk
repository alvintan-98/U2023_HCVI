include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := TestRFNHHUT.cpp
UTSO_SOURCES := TestRFNHLibHUT.cpp
COPY_FILES   := $(wildcard *.qfc *.una) README.txt

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g


CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DVX6 -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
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
