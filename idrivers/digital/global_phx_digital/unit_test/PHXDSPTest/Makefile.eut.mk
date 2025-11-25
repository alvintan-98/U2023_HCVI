include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -ld96_digital_support

COPY_FILES += $(wildcard *.uno) unison_config

TEST_EXES += PHXDSPTestEUT.ut  
CPPSOURCES   += PHXDSPTestEUT.cpp       
UTSO_SOURCES += PHXDSPTestLIB.cpp  
UNSO_SOURCES := PHXDSPTestAppsLib.cpp
COPY_FILES +=   PHXDSPTestHUT.una  PHXDSPTestEUT.err Patterns.cksum.gold


CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers/digital/global_dmd_digital \
	



include /vobs/lc-comp/cosmos/environment/make/eut.mk
