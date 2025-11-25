include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *.uno *EUT.una *EUT.err *.gold *.xml) unison_config
UTSO_SOURCES := $(wildcard *EutLIB.cpp)
UTSO_LIBS := -lhsi_digital_support

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers/digital/type_hsi_digital \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
