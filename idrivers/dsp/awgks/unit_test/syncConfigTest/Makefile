include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk

CPPSOURCES   := syncConfigTestEUT.cpp
UTSO_SOURCES := syncConfigTestLIB.cpp

COPY_FILES   := \
	   syncConfigTestFixture.uno \
	   syncConfigTestEUT.err \
	   syncConfigTest.una \
	   unison_config

CPPDEFS := -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DEXCLUDE_DATACORE
CPPINCS := \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
