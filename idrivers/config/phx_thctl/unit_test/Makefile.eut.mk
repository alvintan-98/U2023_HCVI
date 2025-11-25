include /vobs/lc-comp/cosmos/environment/make/base.mk

LIBS := $(LICENSING_LIBRARY_ARGS)
UTSO_LIBS := -lgx_digital_support

#for all tests
COPY_FILES += unison_config.thctl
COPY_FILES += unison_config.thctl3

TEST_EXES += EvsEventEUT.ut  
#for EvsEventHUT una/ut         
CPPSOURCES   += EvsEventEUT.cpp
UTSO_SOURCES += EvsEventLIB.cpp
COPY_FILES += EvsEventHUT.una
COPY_FILES += EvsGxEventPat.uno

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \


include /vobs/lc-comp/cosmos/environment/make/eut.mk
