include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := at1x_mtx
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/matrix/at1x_mtx/$(AT1X_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src \

LIBS:= -lTesterBus -lAT1xSupport 

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

COPY_SOURCES:= $(wildcard *.xml)

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk
