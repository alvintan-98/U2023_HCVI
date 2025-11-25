include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := DCTestCPMUHUT.cpp
UTSO_SOURCES := DCTestCPMUHUTLib.cpp
COPY_FILES   := DCTestCPMUHUT.qfc DCTestCPMUHUT.una README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
