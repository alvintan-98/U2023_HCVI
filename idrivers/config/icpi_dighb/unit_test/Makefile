include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := configXseriesHBDigEUT.cpp

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS=1 -DDEBUG_BUILD -DPHASE_EXEC_TOOLS=1

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/source/bifs/include \
	-I/vobs/source/idrivers/include \
	-I/vobs/source/objects/include \
	-I/vobs/source/sys/include \
	-I/vobs/source/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/source/bifs/include/user \
	-I/vobs/source/idrivers/include/user \
	-I/vobs/source/objects/include/user \
	-I/vobs/source/sys/include/user \
	-I/vobs/source/vars/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cap \
	-I/vobs/lc-comp/stdf/lib/include \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
    -isystem $(BOOST_DIR)/include \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
