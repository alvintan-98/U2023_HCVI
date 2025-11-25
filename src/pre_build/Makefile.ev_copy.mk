include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ev_copy

CXXSOURCES := \
	ev_copy.cxx

CPPINCS := \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
        -I/vobs/ltx_libs \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
