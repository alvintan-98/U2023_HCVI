include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := LTXC_THOR_RF
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/Xseries/lbrd_thor/$(THOR_REVISION)

# Library section
CPPINCS := \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \

LIBS     := -lXseriesInfrastruc \
            -lThorConfigSupport \

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
            -L$(ARCH_DEST)/plugins/support/thor/$(THOR_REVISION) \
            -Wl,-rpath='$$ORIGIN'/../../../../../support/thor/$(THOR_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
