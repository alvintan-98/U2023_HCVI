include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/idrivers/optional/cbit/rfdi/$(RF_REVISION)

CPPINCS := \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/idrivers \
    -I/vobs/idrivers/include/user \
    -I/vobs/objects/include/user \
    -I/vobs/vars/include/user \
    -I/vobs/source/include/user \
    -I/vobs/bifs/include/user \
    -I/vobs/idrivers/include \
    -I/vobs/objects/include \
    -I/vobs/vars/include \
    -I/vobs/source/include \
    -I/vobs/idrivers/include/dev \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp \
    -I/vobs/src/include \
    -I/vobs/ltx_mtp \
    -I/vobs/src \

LIBS     := -lXseriesInfrastruc
LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
