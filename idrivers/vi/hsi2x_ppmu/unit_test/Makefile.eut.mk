include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := viHSI2xPpmuEUT.cpp viHSI2xPpmuDiagEUT.cpp
UTSO_SOURCES := viHSI2xPpmuEUTLIB.cpp viHSI2xPpmuDiagEUTLIB.cpp
COPY_FILES   := viHSI2xPpmuEUT.err viHSI2xPpmuEUT.uno viHSI2xPpmuDiagEUT.uno LTXC_PHX_HSI2x_SN0_Slot3.xml LTXC_PHX_HSI2x_SN0_Slot51.xml LTXC_PHX_HSI2x_SN0_Slot33.xml
CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
