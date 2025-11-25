include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := awgksApiTestEUT.cpp
UTSO_SOURCES := awgksApiTestLIB.cpp

COPY_FILES   += awgksApiTestFixture.uno
COPY_FILES   += $(wildcard ./awgksApiTestEUT.err.*)
COPY_FILES   += awgksApiTest.una
COPY_FILES   += $(wildcard ./unison_config.*)
CPPDEFS := -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DEXCLUDE_DATACORE
CPPINCS := \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
