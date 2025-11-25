include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/clock/nh/$(RF_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/source/bifs/include \
	-I/vobs/source/idrivers/include \
	-I/vobs/source/objects/include \
	-I/vobs/source/sys/include \
	-I/vobs/source/vars/include \
	-I/vobs/source/idrivers/include/dev \
	-I/vobs/source/objects/include/dev \
	-I/vobs/source/sys/include/dev \
	-I/vobs/source/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/source/bifs/include/user \
	-I/vobs/source/idrivers/include/user \
	-I/vobs/source/objects/include/user \
	-I/vobs/source/sys/include/user \
	-I/vobs/source/vars/include/user \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs/include \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/config \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/src/ev_com/include \
	-I/vobs/src/include \
	-I/vobs/bifs/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/sys/include/user \
	-I/vobs/sys/include \
	-I/vobs/bifs \
	-I/vobs/sys/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \

LIBS := -loem_g

WOPTIONS := -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


# 3rd party section:

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)
REVISION := $(shell cat /vobs/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString  | sed '/^$$/d')

ifeq "$(REVISION)" ""
REVISION := Rev1
endif

CLOCK_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/idrivers/clock/
NHCLOCK_DEST  := $(TARGET_DEST)/addons/$(ARCH_NAME)/NIGHTHAWK/$(RELEASE)/$(REVISION)/idrivers/clock/nh_clock

NHCLOCK_SOURCES := $(wildcard *.h *.cpp)

NHCLOCK_SOURCES_DEST := $(addprefix $(NHCLOCK_DEST)/,$(NHCLOCK_SOURCES))

3pdi:: \
	$(CLOCK_DEST)/Makefile \
	$(NHCLOCK_DEST)/Makefile \
	$(NHCLOCK_SOURCES_DEST)    \

$(CLOCK_DEST)/Makefile: Makefile.clock.3pdi
	$(copy-file)

$(NHCLOCK_DEST)/Makefile: Makefile.nh_clock.3pdi
	$(copy-file)

$(NHCLOCK_DEST)/%: %
	$(copy-file)

	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) ARCH_NAME=$(ARCH_NAME) --directory=$(NHCLOCK_DEST) all
