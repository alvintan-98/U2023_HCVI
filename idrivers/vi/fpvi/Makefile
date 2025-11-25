include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/idrivers/optional/vi/fpvi/$(IDRIVERS_REVISION)

CPPDEFS:= 
CPPINCS:= \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/optional/matrix/fpvi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../matrix/fpvi/$(IDRIVERS_REVISION) \

LIBS:= -lTesterBus -lfpvi_mtx -lqfvi_g

COPY_SOURCES:= $(wildcard *.xml)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk # for inhouse
