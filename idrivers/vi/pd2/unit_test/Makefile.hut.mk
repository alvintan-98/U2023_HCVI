include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := viPD2xHUT.cpp viPD2xHUT.cpp
UTSO_SOURCES := viPD2xLIB.cpp
COPY_FILES := viPD2xHUT.una viPD2xMimaHUT.una viPD2xHUT.qfc README.txt

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
