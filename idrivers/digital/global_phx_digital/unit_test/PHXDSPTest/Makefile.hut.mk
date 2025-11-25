include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -ld96_digital_support
COPY_FILES += $(wildcard *.uno *.make *.qfc)

  
CPPSOURCES   += PHXDSPTestHUT.cpp       
UTSO_SOURCES += PHXDSPTestLIB.cpp  

COPY_FILES +=   PHXDSPTestHUT.una PHXDSPTestLIB.err README.txt
UNSO_SOURCES := PHXDSPTestAppsLib.cpp

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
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

include /vobs/lc-comp/cosmos/environment/make/hut.mk

