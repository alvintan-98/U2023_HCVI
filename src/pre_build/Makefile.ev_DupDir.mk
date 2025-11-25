include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ev_DupDir

CXXSOURCES := \
	ev_DupDir.cxx

CPPINCS := \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
        -I/vobs/ltx_libs \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
