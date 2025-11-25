include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

#
COPY_FILES  += $(wildcard *.qfc) README.txt unison_config
        
#for GXSyncTest1SiteHUT una/ut         
CPPSOURCES   += GXSyncTest1SiteHUT.cpp
UTSO_SOURCES += GXSyncTest1SiteLIB.cpp
COPY_FILES += GXSyncTest1SiteHUT.err GXSyncTest1SiteHUT.una
COPY_FILES += Pattern1SitePat.uno
COPY_FILES += Pattern1SiteMultiTrig.uno    
COPY_FILES += Pattern1SitePin.uno
COPY_FILES += Pattern1SitePinPat.uno
COPY_FILES += Pattern1SiteOutPin1.uno
COPY_FILES += Pattern1SiteOutPin2.uno
COPY_FILES += Pattern1SiteKap.uno


#for GXSyncTestMultiSiteHUT una/ut
CPPSOURCES   += GXSyncTestMultiSiteHUT.cpp
UTSO_SOURCES += GXSyncTestMultiSiteLIB.cpp
COPY_FILES += GXSyncTestMultiSiteHUT.err GXSyncTestMultiSiteHUT.una
COPY_FILES += PatternMultiSitePin.uno
COPY_FILES += PatternMultiSitePat.uno 

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \


include /vobs/lc-comp/cosmos/environment/make/hut.mk
