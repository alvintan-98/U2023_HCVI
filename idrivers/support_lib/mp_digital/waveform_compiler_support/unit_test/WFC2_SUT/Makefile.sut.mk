include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := \
	MP_WFCompilerTest2.cpp

CPPINCS := \
	-I/vobs/idrivers \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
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
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/support_lib \
	-I/vobs/idrivers/support_lib/mp_digital/waveform_compiler_support \

COPY_FILES := $(wildcard *.gold *.una *.uno *.err)

CPPDEFS := -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

LIBS := \
	-lmp_digital_support \
	-lutl_digital \
	-lglobal_phx_digital \
	-lphx_digital_support \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
