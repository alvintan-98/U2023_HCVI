include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HDVISureTestSupportHUT.cpp
UTSO_SOURCES := HDVISureTestSupportHUTLIB.cpp

COPY_FILES   += HDVISureTestSupportHUT.una
COPY_FILES   += README.txt
CPPINCS := \

CPPDEFS := -DC_PLUSPLUS=1
.NOTPARALLEL: %.ut-out.txt


include /vobs/lc-comp/cosmos/environment/make/hut.mk
