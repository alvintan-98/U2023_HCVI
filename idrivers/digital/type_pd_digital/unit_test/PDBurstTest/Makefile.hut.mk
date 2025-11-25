include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lpd_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX

CPPINCS := \
 	-I/vobs/idrivers \
 	-I/vobs/idrivers/config/phx_pd3x \
 	-I/vobs/idrivers/support_lib/include \
 	-I/vobs/idrivers/support_lib/pd_digital/burst \
 	-I/vobs/idrivers/support_lib/pd_digital/pattern \
 	-I/vobs/idrivers/support_lib/pd_digital/waveform_compile \
	-I/vobs/lc-comp/core \


COPY_FILES := $(wildcard *HUTLIB.err *HUT.qfc *HUT.una *.uno ) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk


