include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lpd_digital_support

CPPSOURCES := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)
COPY_FILES := $(wildcard *.una *.uno) README.txt

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/config/phx_pd3x \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/pd_digital/burst \
	-I/vobs/idrivers/support_lib/pd_digital/pattern \
	-I/vobs/idrivers/support_lib/pd_digital/waveform_compile \
	-I/vobs/lc-comp/core \
	-I/vobs/source \

# LIBS := -lgx_digital_support -lutl_digital -lphx_digital_support -lInstrGeneric

include /vobs/lc-comp/cosmos/environment/make/hut.mk
