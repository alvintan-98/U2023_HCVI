include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := DCTestVIHUT.cpp
UTSO_SOURCES := DCTestVIHUTLib.cpp
COPY_FILES   := DCTestVIHUT.qfc DCTestVIHUT.una README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
