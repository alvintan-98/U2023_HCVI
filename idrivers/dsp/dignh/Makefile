include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dsp/dignh/$(RF_REVISION)

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/config \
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
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


# 3rd party section:

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)
REVISION := $(shell cat /vobs/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString  | sed '/^$$/d')

ifeq "$(REVISION)" ""
REVISION := Rev1
endif

DIGNH_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/idrivers/dsp/dignh

DIGNH_SOURCES := $(wildcard *.h *.cpp)

DIGNH_SOURCES_DEST := $(addprefix $(DIGNH_DEST)/,$(DIGNH_SOURCES))

3pdi:: \
	$(DIGNH_DEST)/Makefile \
	$(DIGNH_SOURCES_DEST)    \

$(DIGNH_DEST)/Makefile: Makefile.dignh.3pdi
	$(copy-file)

$(DIGNH_DEST)/%: %
	$(copy-file)

	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) ARCH_NAME=$(ARCH_NAME) --directory=$(DIGNH_DEST) all

