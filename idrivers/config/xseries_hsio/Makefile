include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= Xseries
TARGET:= LTXC_HSIO
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/hsio/$(IDRIVERS_REVISION)

LIBS:= -lXseriesInfrastruc -lXseriesInit

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
