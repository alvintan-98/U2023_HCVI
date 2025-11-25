include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := pd3xDeviceSetupSimpleEUT.cpp
UTSO_SOURCES := pd3xDeviceSetupSimpleEUTLIB.cpp

COPY_FILES   += pd3xDeviceSetupSimpleEUT.err
COPY_FILES   += pd3xDeviceSetupSimpleEUT.una
COPY_FILES   += unison_config
CPPINCS := \

CPPDEFS := -DC_PLUSPLUS=1
.NOTPARALLEL: %.ut-out.txt


include /vobs/lc-comp/cosmos/environment/make/eut.mk
