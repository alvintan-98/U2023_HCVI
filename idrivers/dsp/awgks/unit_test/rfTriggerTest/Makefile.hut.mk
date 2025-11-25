include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := rfTriggerTestHUT.cpp
UTSO_SOURCES := rfTriggerTestLIB.cpp

COPY_FILES   += rfTriggerTestFixture.uno
COPY_FILES   += rfTriggerTestLIB.err
COPY_FILES   += rfTriggerTest.una
COPY_FILES   += unison_config
COPY_FILES   += README.txt

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

include /vobs/lc-comp/cosmos/environment/make/hut.mk
