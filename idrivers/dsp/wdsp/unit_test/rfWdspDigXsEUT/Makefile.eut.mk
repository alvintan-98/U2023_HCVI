include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := rfWdspDigXsEUT.cpp
UTSO_SOURCES := rfWdspDigXsEUTLIB.cpp

COPY_FILES   += rfWdspDigXsEUT.uno
COPY_FILES   += $(wildcard  rfWdspDigXsEUT.err.*)
COPY_FILES   += rfWdspDigXsEUT.una
COPY_FILES   += $(wildcard unison_config.*)

CPPDEFS := -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DEXCLUDE_DATACORE
CPPINCS := \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
