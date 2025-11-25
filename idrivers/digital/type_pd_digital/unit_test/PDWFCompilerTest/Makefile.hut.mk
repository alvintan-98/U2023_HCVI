include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lpd_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
        -I/vobs/idrivers/support_lib/pd_digital/pattern \
        -I/vobs/idrivers/support_lib/pd_digital/waveform_compile \

COPY_FILES:= $(wildcard *HUT.err *HUT.qfc *HUT.una *.uno *.txt)

include /vobs/lc-comp/cosmos/environment/make/hut.mk


