include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp *GangLIB.cpp)
COPY_FILES   := $(wildcard *.qfc *.una) README.txt device.uno

#CPPDEFS := -DC_PLUSPLUS=1
CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS=1 -DFORCE -DPHASE_EXEC_LIB=1 -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I/vobs/ltx_drivers \

LIBS:= -lTesterBus
include /vobs/lc-comp/cosmos/environment/make/hut.mk
