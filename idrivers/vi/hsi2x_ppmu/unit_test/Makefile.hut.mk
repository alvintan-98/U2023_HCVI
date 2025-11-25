include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES :=  viHSI2xPpmuHUT.cpp viHSI2xPpmuMimaHUT.cpp
UTSO_SOURCES := viHSI2xPpmuHUTLIB.cpp
COPY_FILES := viHSI2xPpmuHUT.qfc viHSI2xPpmuMimaHUT.qfc viHSI2xPpmuHUT.una viHSI2xPpmuMimaHUT.una README.txt

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
