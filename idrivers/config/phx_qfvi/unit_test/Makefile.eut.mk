include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configPhxQfviEUT.cpp

CPPDEFS := \
	-DC_PLUSPLUS \
	-DPHASE_EXEC_TOOLS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
	-I/vobs/lc-comp/core -I/vobs/lc-comp/core/{corelib,testerbus} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core -I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core -I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/idrivers/XDB/Phoenix/derived \

LIBS := -lPhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
