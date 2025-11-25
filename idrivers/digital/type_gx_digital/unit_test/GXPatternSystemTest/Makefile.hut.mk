include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)

CPPINCS := \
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
        -I/vobs/lc-comp/core \
        -I/vobs/ltx_libs \
        -I/vobs/src/include \
        -I/vobs/ltx_libs/include \
        -I/vobs/idrivers/XDB/Phoenix/derived/registers \
        -I/vobs/idrivers/digital/type_gx_digital \
        -I/vobs/idrivers/config/phx_gx1 \
        -I/vobs/idrivers/support_lib/include \
        -I/vobs/idrivers/support_lib/gx_digital/burst_support \
        -I/vobs/idrivers/support_lib/gx_digital/pattern \
        -I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
        -I/vobs/idrivers \
        -I/vobs/methods/include \
        -I/vobs/methods/include/user \
        -I/vobs/lc-comp \
        -I/vobs/ltx_mtp \
        -I/vobs/ltx_ui \
        -I/vobs/diags/include \
        -I/vobs/diags/include/dev \
        -I/vobs/source/include/dev \
        -I/vobs/lc-comp/cosmos \
        -I/vobs/lc-comp/core \


CPPDEFS := -DFORCE -DPHASE_EXEC_LIB
UTSO_LIBS := -lUTLSupport -lTesterBus -lgx_digital_support

COPY_FILES := $(wildcard *.qfc *HUTLIB.err *.uno unison_config)  \
				GXPatternSystemHUT.una \
				GXPatternSystemHwmsHUT.una \
				README.txt 				\

include /vobs/lc-comp/cosmos/environment/make/hut.mk

