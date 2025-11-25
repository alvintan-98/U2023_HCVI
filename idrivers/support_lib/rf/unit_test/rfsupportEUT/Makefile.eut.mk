include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard RF*EUT*.cpp)
UTSO_SOURCES := TestRFSupportLibEUT.cpp

COPY_FILES   := \
	TestRFSupportLibEUT.utso \
	$(wildcard RF*EUT*.uno) \
	$(wildcard RF*EUT*.err.*) \

CPPDEFS :=
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/release/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \

LIBS := \
	-lrfsupport \
	-lsystem	\

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
