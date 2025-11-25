include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS=1
CPPINCS:=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/config \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= RACK
TARGET:= LTXC_HP34461A
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/hp34461/$(IDRIVERS_REVISION)

LIBS:= -lRackInfrastruc

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
