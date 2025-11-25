include /vobs/lc-comp/cosmos/environment/make/base.mk

include /vobs/build/make/revisions.mk

CPPSOURCES   := HSI2xTTRHUT.cpp
UTSO_SOURCES := HSI2xTTRHUTLIB.cpp
COPY_FILES   := HSI2xTTRHUT.una README.txt
UTSO_LIBS    := -lhsi2x
LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \
	-L$(ARCH_DEST)/plugins/support/helios_sv3/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/support/helios_sv3/$(HSI1X_REVISION) \
	-Wl,-rpath=$(LATEST_BUILD)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \
	-Wl,-rpath=$(LATEST_BUILD)/plugins/support/helios_sv3/$(HSI1X_REVISION) \

CPPDEFS := -DC_PLUSPLUS -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{idrivers,objects,sys,vars}/include/dev \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/{cosmos,core} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/serdes/hsi2x \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers \

include /vobs/lc-comp/cosmos/environment/make/hut.mk





