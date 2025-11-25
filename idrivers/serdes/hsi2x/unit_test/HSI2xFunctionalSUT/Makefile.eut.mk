include /vobs/lc-comp/cosmos/environment/make/base.mk

include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard *EUT.err *EUT.uno unison_config.* *.xml)
UTSO_LIBS    := -lhsi2x
LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/optional/serdes/hsi2x/$(HSI1X_REVISION) \

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE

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
#	-I/vobs/idrivers/support_lib/helios_sv3 \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
