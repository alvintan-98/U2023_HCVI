include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES   := GXDSPApiEUT.cpp  GXDSPTestEUT.cpp
UTSO_SOURCES := GXDSPApiLIB.cpp  GXDSPTestLIB.cpp

COPY_FILES += GXDSPApiEUT.err
COPY_FILES += GXDSPApiEUT.una
COPY_FILES += GXDSPTestHUT.una
COPY_FILES += n1pat00.uno
COPY_FILES += s1pat00.uno
COPY_FILES += s1pat10.uno
#COPY_FILES += s1pat20.uno
#COPY_FILES += s1pat30.uno
COPY_FILES += s2pat00.uno
COPY_FILES += s2pat10.uno
COPY_FILES += s2pat10_shared.uno
COPY_FILES += s2pat20.uno
#COPY_FILES += s2pat30.uno
COPY_FILES += s2pat40.uno
COPY_FILES += s2pat50.uno
COPY_FILES += s2pat51.uno
COPY_FILES += s2pat60.uno
COPY_FILES += s2pat70.uno
COPY_FILES += s2pat71.uno
COPY_FILES += s2pat72.uno
COPY_FILES += s2pat80.uno
COPY_FILES += unison_config

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

# Temporarily disabled helgrind for this test case unless
# it is either fixed or permanently removed from helgrind runs 
# (please see SPR 161604)
NO_HELGRIND := yes

include /vobs/lc-comp/cosmos/environment/make/eut.mk
