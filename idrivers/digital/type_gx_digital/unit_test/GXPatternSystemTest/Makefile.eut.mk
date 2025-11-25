include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := \
        $(wildcard *EUTLIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB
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
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern_support \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
#	-I/vobs/idrivers/digital/global_phx_digital \

COPY_FILES := $(wildcard *EUT.err *.uno *.una) unison_config

LIBS := -lgx_digital_support
UTSO_LIBS := -lgx_digital_support -lutl_digital

include /vobs/lc-comp/cosmos/environment/make/eut.mk

