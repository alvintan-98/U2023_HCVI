BUILD_BITS := 64

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := awtdsp

CPPDEFS := \
	-pthread \
	-DDSP_LIBRARY \

LIBS := -pthread -ldl -lrt

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
