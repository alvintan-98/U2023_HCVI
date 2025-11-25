include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

#for all tests
COPY_FILES += unison_config

#for GXSyncTestEUT.ut
TEST_EXES += GXSyncTestEUT.ut  
CPPSOURCES   += GXSyncTestEUT.cpp       
UTSO_SOURCES += GXSyncTestLIB.cpp  
COPY_FILES +=   GXSyncTestEUT.una  GXSyncTestEUT.err
COPY_FILES += PatternNegConnect1.uno
COPY_FILES += PatternNegConnect2.uno

#for GXSyncTest1SiteEUT.ut
TEST_EXES += GXSyncTest1SiteEUT.ut
CPPSOURCES   += GXSyncTest1SiteEUT.cpp     
UTSO_SOURCES += GXSyncTest1SiteLIB.cpp
COPY_FILES +=  GXSyncTest1SiteEUT.una  GXSyncTest1SiteEUT.err
COPY_FILES += Pattern1SitePat.uno
COPY_FILES += Pattern1SiteMultiTrig.uno    
COPY_FILES += Pattern1SitePin.uno
COPY_FILES += Pattern1SitePinPat.uno
COPY_FILES += Pattern1SiteOutPin1.uno
COPY_FILES += Pattern1SiteOutPin2.uno
COPY_FILES += Pattern1SiteKap.uno

#for GXSyncTestMultiSiteEUT.ut
TEST_EXES += GXSyncTestMultiSiteEUT.ut
CPPSOURCES   += GXSyncTestMultiSiteEUT.cpp     
UTSO_SOURCES += GXSyncTestMultiSiteLIB.cpp
COPY_FILES +=  GXSyncTestMultiSiteEUT.una
COPY_FILES += GXSyncTestMultiSiteHUT.err GXSyncTestMultiSiteHUT.una
COPY_FILES += PatternMultiSitePin.uno
COPY_FILES += PatternMultiSitePat.uno         


CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \


# Temporarily disabled helgrind for this test case unless
# it is either fixed or permanently removed from helgrind runs 
# (please see SPR 161604)
NO_HELGRIND := yes


include /vobs/lc-comp/cosmos/environment/make/eut.mk
