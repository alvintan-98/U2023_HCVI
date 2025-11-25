include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HDVIMeasureIRangeEUT.cpp 
UTSO_SOURCES := HDVIMeasureIRangeEUTLIB.cpp

COPY_FILES   += HDVIMeasureIRangeEUT.err
COPY_FILES   += HDVIMeasureIRangeEUT.una
COPY_FILES   += unison_config
CPPINCS := \

CPPDEFS := -DC_PLUSPLUS=1
.NOTPARALLEL: %.ut-out.txt


include /vobs/lc-comp/cosmos/environment/make/eut.mk
