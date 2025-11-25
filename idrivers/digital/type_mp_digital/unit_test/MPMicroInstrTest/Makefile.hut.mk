include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lmp_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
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
	-I/vobs/idrivers/support_lib/mp_digital \
	-I/vobs/idrivers/support_lib/mp_digital/burst_support \
	-I/vobs/idrivers/support_lib/mp_digital/pattern_support \
	-I/vobs/idrivers/support_lib/mp_digital/waveform_compiler_support \
	-I/vobs/idrivers/digital/global_phx_digital \


COPY_FILES := $(wildcard *LIB.err *.make *.qfc *.uno *.una) README.txt

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
