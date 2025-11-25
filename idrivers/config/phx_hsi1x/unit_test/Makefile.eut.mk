include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := configPhxHeliosEUT.cpp

CPPDEFS := \
	-DC_PLUSPLUS \
	-DPHASE_EXEC_TOOLS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/{cosmos,core,cap,stdf/lib/include} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \

COPY_FILES := $(wildcard *.uno *unison_config *.xml)

LIBS := -lPhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
