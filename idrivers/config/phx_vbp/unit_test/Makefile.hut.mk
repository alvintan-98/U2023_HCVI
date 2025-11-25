include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

#
COPY_FILES  += $(wildcard *.qfc)

#for EvsEventHUT una/ut         
CPPSOURCES   += EvsEventHUT.cpp
UTSO_SOURCES += EvsEventLIB.cpp
COPY_FILES += EvsEventHUT.una
COPY_FILES += EvsGxEventPat.uno

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
