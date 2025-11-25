include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

TARGET:= LTXC_NIGHTHAWK
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/ICPI/nighthawk/$(RF_REVISION)

LIBS:= -lPhxAdaptXInfra

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-parentheses -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


# 3rd party section:

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)
REVISION := $(shell cat /vobs/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString  | sed '/^$$/d')

ifeq "$(REVISION)" ""
REVISION := Rev1
endif

XDB_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/XDB/Phoenix/derived/registers
CONFIG_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/config
ICPI_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/config/icpi_nighthawk

ICPI_SOURCES := $(wildcard *.h *.cpp *.smash)

ICPI_SOURCES_DEST := $(addprefix $(ICPI_DEST)/,$(ICPI_SOURCES))

3pdi:: \
	$(CONFIG_DEST)/Makefile \
	$(ICPI_DEST)/Makefile \
	$(ICPI_SOURCES_DEST) \
	$(XDB_DEST)/CPIN_ONLY.h \
	$(XDB_DEST)/PHX_XADAPTER.h \

$(CONFIG_DEST)/Makefile: Makefile.config.3pdi
	$(copy-file)

$(ICPI_DEST)/Makefile: Makefile.icpi.3pdi
	$(copy-file)

$(ICPI_DEST)/%: %
	$(copy-file)

$(XDB_DEST)/CPIN_ONLY.h: /vobs/idrivers/XDB/Phoenix/derived/registers/CPIN_ONLY.h
	$(copy-file)

$(XDB_DEST)/PHX_XADAPTER.h: /vobs/idrivers/XDB/Phoenix/derived/registers/PHX_XADAPTER.h
	$(copy-file)

	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) ARCH_NAME=$(ARCH_NAME) --directory=$(ICPI_DEST) all


