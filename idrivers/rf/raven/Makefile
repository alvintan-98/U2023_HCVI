include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/rf/raven/$(RF_REVISION)

CPPDEFS := \
	-DGCC\
	-DV3\
	-DC_PLUSPLUS=1\
	-DEXCLUDE_DATACORE\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/{user,dev}\
	-I/vobs/diags/include\
	-I/vobs/idrivers\
	-I/vobs/idrivers/include\
	-I/vobs/idrivers/include/{user,dev}\
	-I/vobs/idrivers/config\
	-I/vobs/idrivers/XDB/Xseries/derived\
	-I/vobs/lc-comp/{core,cosmos}\
	-I/vobs/ltx_libs/include\
	-I/vobs/ltx_mtp\
	-I/vobs/ltx_sys\
	-I/vobs/objects/include\
	-I/vobs/objects/include/{user,dev}\
	-I/vobs/source/include\
	-I/vobs/source/include/{user,dev}\
	-I/vobs/src/include\
	-I/vobs/sys/include\
	-I/vobs/testscape\
	-I/vobs/testscape/Source/Core/{MathLib,StiUtil,SolarisPort}\
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/vars\
	-I/vobs/vars/include\
	-I/vobs/vars/include/{user,dev}\
	-I/vobs/vendor\
	-I/vobs/vendor/rohde-schwarz/SGS/InstrumentDriver\
	-I/vobs/idrivers/support_lib/rf\
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/ltx_libs \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/rf/$(RF_REVISION) \

LIBS := \
	-lRssgs	\
	-loem_g \
	-lpthread \
	-lRfCore \
	-lrfsupport \
	-lboost_unison_regex \
	-lscpi_support

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
