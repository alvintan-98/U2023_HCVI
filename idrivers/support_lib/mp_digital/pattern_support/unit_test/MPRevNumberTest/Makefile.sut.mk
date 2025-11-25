include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

.NOTPARALLEL: %.buildtest

COPY_FILES := $(wildcard *.err *.uno *.una unison_config *.gold*)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX -DUNIT_TEST
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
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
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/mp_digital/burst_support \
	-I/vobs/idrivers/support_lib/mp_digital/pattern_support \
	-I/vobs/idrivers/support_lib/mp_digital/waveform_compiler_support \
	-I/vobs/idrivers/digital/global_phx_digital \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

LIBS := \
	-ldigital -lmp_digital_support -lutl_digital -lLTXC_PHX_MP1


include /vobs/lc-comp/cosmos/environment/make/sut.mk






