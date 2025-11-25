include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := resolverTestEUT.cpp
UTSO_SOURCES := resolverTestLIB.cpp

COPY_FILES   += resolverTestFixture.uno
COPY_FILES   += $(wildcard resolverTestEUT.err.*)
COPY_FILES   += resolverTest.una
COPY_FILES   += $(wildcard unison_config.*)

CPPDEFS := 
CPPINCS := 

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
