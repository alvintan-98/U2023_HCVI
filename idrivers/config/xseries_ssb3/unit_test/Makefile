include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configXseriesSsb3EUT.cpp

CPPDEFS := \
	\
	\
	-DC_PLUSPLUS \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \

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
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
    -isystem $(BOOST_DIR)/include \

LIBS := -lXseriesInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
