include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := viPD1xHUT.cpp
UTSO_SOURCES := viPD1xLIB.cpp
COPY_FILES := viPD1xHUT.una viPD1xHUT.qfc README.txt

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
