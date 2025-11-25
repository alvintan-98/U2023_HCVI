include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := tmu_fxtmpDirectPathEUT.cpp 
UTSO_SOURCES := tmu_fxtmpDirectPathLIB.cpp 

#una
COPY_FILES += tmu_fxtmpDirectPathHUT.una
#err
COPY_FILES += tmu_fxtmpDirectPathEUT.err
#patterns

COPY_FILES += Patterns/Pat1.uno
COPY_FILES += Patterns/Pat1a.uno
COPY_FILES += Patterns/Pat2.uno
COPY_FILES += Patterns/Pat2a.uno

#eut specific
CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lecbit_support -lglobal_xs_digital

include /vobs/lc-comp/cosmos/environment/make/eut.mk

