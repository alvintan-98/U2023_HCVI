include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configDmdMultiwaveEUT.cpp

CPPDEFS := \
	-DC_PLUSPLUS \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
	-I/vobs/dmd/system/include \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

LIBS := -lDmdInfrastruc -lDMDServices

include /vobs/lc-comp/cosmos/environment/make/eut.mk
