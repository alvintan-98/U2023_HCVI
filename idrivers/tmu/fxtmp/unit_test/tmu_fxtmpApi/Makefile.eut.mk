include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := tmu_fxtmpApiEUT.cpp 
UTSO_SOURCES := tmu_fxtmpApiLIB.cpp 

COPY_FILES := tmu_fxtmpApiEUT.err tmu_fxtmpApiEUT.una Patterns/Pat1.uno

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE


UTSO_LIBS:=	-lecbit_support 

include /vobs/lc-comp/cosmos/environment/make/eut.mk
