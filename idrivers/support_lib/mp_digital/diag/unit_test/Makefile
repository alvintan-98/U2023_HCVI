include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *SUT.cpp)
EXTRA_FILES := $(wildcard *.pat) $(wildcard *.py)

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \

LDFLAGS += -Wl,--enable-new-dtags -Wl,--no-undefined

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

LIBS := -lMP1DiagPatternParser -lMP1DiagPatternLoader

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk

