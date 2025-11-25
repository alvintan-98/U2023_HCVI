include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/matrix/dctm/$(IDRIVERS_REVISION)

CPPDEFS:= -DGCC -DV3 -DC_PLUSPLUS

CPPINCS:= \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/ \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/support_lib \
	-I/vobs/idrivers/dsp/dctm \
	-I/vobs/idrivers/config \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/ltx_mtp/{,mtplib} \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LIBS:= -lPhxInfrastruc

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
