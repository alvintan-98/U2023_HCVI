include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := PD3xDeviceSetupEUT.cpp    
UTSO_SOURCES := PD3xDeviceSetupEUTLIB.cpp 
COPY_FILES   := unison_config README.txt $(wildcard *.err *.uno)


CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/source/include \
	-I/vobs/lc-comp \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \

LIBS := -lutl_digital -lphx_digital_support -lInstrGeneric

include /vobs/lc-comp/cosmos/environment/make/eut.mk
