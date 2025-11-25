include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := REDDRAGONTestHUT.cpp RD6TestXsHUT.cpp
UTSO_SOURCES := REDDRAGONTestLibHUT.cpp 

UTSO_LIBS := -L$(ARCH_DEST)/extm/ovi/lib -loem_g

COPY_FILES := $(wildcard *.make *.bin *.una) README.txt BarkerBaseband_100MHz.urf dot11ax_hesu_mcs0_bw20MHz_ltf4x_gi0p8us_fs250MHz_ref1GHz_seed1_90.4us_200us_cp40.urf

CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := -I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include -I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user -I/vobs/lc-comp/cosmos,cap,stdf/lib/include} -I/vobs/lc-comp/core -I/vobs/lc-comp/core/{corelib,testerbus}     -I/vobs/src/include -I/vobs/ltx_libs -I/vobs/ltx_libs/include -I/vobs/src/include/FX1 -I/vobs/testscape/Source/IDrivers -I/vobs/testscape/Source/IDrivers/Inventory -I/vobs/testscape/Source/Core/StiUtil -I/vobs/testscape/Source/Core/SolarisPort -I/vobs/testscape/Source \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/plugins/unison_mod_demod/adriver/include

LIBPATHS += \
	-Wl,-rpath='$$ORIGIN'/../../../../../../release/$(ARCH_NAME)/$(LIB64) \

LIBS += \
	-lRfConfig \

include /vobs/lc-comp/cosmos/environment/make/hut.mk

