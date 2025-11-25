include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HDVISureTestSupportEUT.cpp
UTSO_SOURCES := HDVISureTestSupportEUTLIB.cpp

COPY_FILES   += HDVISureTestSupportEUT.err
COPY_FILES   += HDVISureTestSupportEUT.una
COPY_FILES   += unison_config
CPPINCS := \

CPPDEFS := -DC_PLUSPLUS=1
.NOTPARALLEL: %.ut-out.txt


include /vobs/lc-comp/cosmos/environment/make/eut.mk
