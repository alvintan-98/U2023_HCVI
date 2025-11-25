include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := FXHVMiscTestEUT.cpp
UTSO_SOURCES := FXHVMiscTestLIB.cpp
COPY_FILES   := FXHVMiscTestEUT.err FXHVMiscTestEUT.uno

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{idrivers,objects,sys,vars}/include/dev \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/cosmos/{cosmlib,cap,stdf/lib/include} \
	-I/vobs/lc-comp/core/{corelib,testerbus} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I$(ARCH_DEST)/working/i686_linux_2.6.9/Stage1/customer/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/digital/fxhv_digital \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/ltx_drivers \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
