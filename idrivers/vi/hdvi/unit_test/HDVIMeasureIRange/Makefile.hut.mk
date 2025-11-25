include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HDVIMeasureIRangeCCTestHUT.cpp
UTSO_SOURCES := HDVIMeasureIRangeCCTestHUTLIB.cpp

COPY_FILES   += HDVIMeasureIRangeCCTestHUT.una
COPY_FILES   += README.txt
COPY_FILES   += datalog.txt
CPPINCS := \

CPPDEFS := -DC_PLUSPLUS=1
.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
