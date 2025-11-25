include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dsp/awgnh/$(RF_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\

CPPINCS := \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/infrastructures \
	-I/vobs/idrivers/support_lib \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/bifs/include/user \
	-I/vobs/source/idrivers/include \
	-I/vobs/source/idrivers/include/user \
	-I/vobs/source/objects/include/user \
	-I/vobs/source/sys/include/user \
	-I/vobs/source/vars/include/user \
	-I/vobs/idrivers \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/bifs \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


# 3rd party section:

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)
REVISION := $(shell cat /vobs/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString  | sed '/^$$/d')

ifeq "$(REVISION)" ""
REVISION := Rev1
endif

DSPNH_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/idrivers/dsp/
AWGNH_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/idrivers/dsp/awgnh

AWGNH_SOURCES := $(wildcard *.h *.cpp)

AWGNH_SOURCES_DEST := $(addprefix $(AWGNH_DEST)/,$(AWGNH_SOURCES))

3pdi:: \
	$(DSPNH_DEST)/Makefile \
	$(AWGNH_DEST)/Makefile \
	$(AWGNH_SOURCES_DEST)    \


$(DSPNH_DEST)/Makefile: Makefile.dsp.3pdi
	$(copy-file)

$(AWGNH_DEST)/Makefile: Makefile.awgnh.3pdi
	$(copy-file)

$(AWGNH_DEST)/%: %
	$(copy-file)

	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) ARCH_NAME=$(ARCH_NAME) --directory=$(AWGNH_DEST) all


