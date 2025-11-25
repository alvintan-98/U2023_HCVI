include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := thor
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/rf/thor/$(THOR_REVISION)
LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/rf/$(RF_REVISION) \

LIBS:= \
	-lrfsupport \

CPPDEFS:=
CPPINCS:= \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/bifs/include/user \
    -I/vobs/idrivers \
    -I/vobs/idrivers/include \
    -I/vobs/idrivers/include/dev \
    -I/vobs/idrivers/include/user \
    -I/vobs/idrivers/support_lib/include \
    -I/vobs/lc-comp/ \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/ltx_mtp \
    -I/vobs/ltx_ui \
    -I/vobs/objects/include \
    -I/vobs/objects/include/dev \
    -I/vobs/objects/include/user \
    -I/vobs/source/include \
    -I/vobs/source/include/user \
    -I/vobs/src/include \
	-I/vobs/testscape/Source/Core/MathLib\
    -I/vobs/vars/include \
    -I/vobs/vars/include/dev \
    -I/vobs/vars/include/user \

WOPTIONS := -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

