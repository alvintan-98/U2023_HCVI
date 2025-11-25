include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := FXHSMiscTestEUT.cpp
UTSO_SOURCES := FXHSMiscTestLIB.cpp
COPY_FILES   := FXHSMiscTestEUT.err FXHSMiscTestEUT.uno

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/{corelib,testerbus} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I$(ARCH_DEST)/working/i686_linux_2.6.9/Stage1/customer/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/digital/fxhs_digital \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/ltx_drivers \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
