include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/vi/hvvi/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-DEXCLUDE_DATACORE\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/ \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/config \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus/ \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/matrix/hvvi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../idrivers/required/matrix/hvvi/$(IDRIVERS_REVISION) \

LIBS := -lhvvi_g -loem_g -lhvvi_mtx

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
