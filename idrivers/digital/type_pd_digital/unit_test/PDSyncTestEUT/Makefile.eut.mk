include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lpd_digital_support

#for all tests
COPY_FILES += unison_config

#for PDSyncTestEUT.ut
TEST_EXES += PDSyncTestEUT.ut  
CPPSOURCES   += PDSyncTestEUT.cpp       
UTSO_SOURCES += PDSyncTestLIB.cpp  
COPY_FILES +=   PDSyncTestEUT.uno  PDSyncTestEUT.err
COPY_FILES += PatternNegConnect1.uno
COPY_FILES += PatternNegConnect2.uno

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \


# Temporarily disabled helgrind for this test case unless
# it is either fixed or permanently removed from helgrind runs 
# (please see SPR 161604)
NO_HELGRIND := yes


include /vobs/lc-comp/cosmos/environment/make/eut.mk
