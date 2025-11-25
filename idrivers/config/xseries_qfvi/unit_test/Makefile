include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configXseriesQfviEUT.cpp

CPPDEFS := \
	\
	\
	-DC_PLUSPLUS \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/{cosmos,core} \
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

LIBS := -lXseriesInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
