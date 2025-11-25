include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *.uno *EUT.una *EUT.err *.gold) unison_config
UTSO_SOURCES := $(wildcard *EUTLIB.cpp)
UTSO_LIBS := -lpd_digital_support

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
 	-I/vobs/idrivers \
 	-I/vobs/idrivers/config/phx_pd3x \
 	-I/vobs/idrivers/support_lib/include \
 	-I/vobs/idrivers/support_lib/pd_digital/burst \
 	-I/vobs/idrivers/support_lib/pd_digital/pattern \
 	-I/vobs/idrivers/support_lib/pd_digital/waveform_compile \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
