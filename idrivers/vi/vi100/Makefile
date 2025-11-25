include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET :=  vi100_vi
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/vi/vi100/$(VI100_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/vars/include/dev \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi100/$(VI100_REVISION)/ \
	-Wl,-rpath='$$ORIGIN'/../../../../../../plugins/support/vi100/$(VI100_REVISION)/ \

LIBS:= \
	-lTesterBus \
	-lVi100ConfigSupport \
	-levxa \

COPY_SOURCES:= $(wildcard *.xml) $(wildcard *.py)
COPY_DEST:= $(ARCH_DEST)/plugins/idrivers/optional/vi/vi100/$(VI100_REVISION)
include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/idriver.mk
