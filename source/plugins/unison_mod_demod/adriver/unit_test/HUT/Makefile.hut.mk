include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := ModDemodHWTestHUT.cpp
UTSO_SOURCES := ModDemodHWTestLibHUT.cpp 

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g

COPY_FILES := $(wildcard *.make *.bin *.una waveforms/*.urf) README.txt

CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE -DHUT_CODE
CPPINCS := -I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include -I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user -I/vobs/lc-comp/cosmos,cap,stdf/lib/include} -I/vobs/lc-comp/core -I/vobs/lc-comp/core/{corelib,testerbus}     -I/vobs/src/include -I/vobs/ltx_libs -I/vobs/ltx_libs/include -I/vobs/src/include/FX1 -I/vobs/testscape/Source/IDrivers -I/vobs/testscape/Source/IDrivers/Inventory -I/vobs/testscape/Source/Core/StiUtil -I/vobs/testscape/Source/Core/SolarisPort -I/vobs/testscape/Source \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/plugins/unison_mod_demod/adriver/include

LIBPATHS += \
	-Wl,-rpath='$$ORIGIN'/../../../../../../release/$(ARCH_NAME)/$(LIB64) \

LIBS += \
	-lRfConfig \

include /vobs/lc-comp/cosmos/environment/make/hut.mk

