include /vobs/lc-comp/cosmos/environment/make/base.mk

UNSO_SOURCES := XSSyncRefTestHUTAppLib.cpp
CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB

include /vobs/lc-comp/cosmos/environment/make/hut.mk
