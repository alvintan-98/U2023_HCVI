include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := tmu_fxtmpDirectPathHUT.cpp 
UTSO_SOURCES := tmu_fxtmpDirectPathLIB.cpp 

#una
COPY_FILES += $(wildcard *HUT.una)
#err
COPY_FILES += tmu_fxtmpDirectPathLIB.err
#patterns
COPY_FILES += Patterns/Pat1.uno
COPY_FILES += Patterns/Pat1a.uno
COPY_FILES += Patterns/Pat2.uno
COPY_FILES += Patterns/Pat2a.uno

#hut specific
COPY_FILES += README.txt


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE

LIBPATHS:= \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/extm/ovi/lib \

UTSO_LIBS:= -lglobal_xs_digital -loem_g -lecbit_support

include /vobs/lc-comp/cosmos/environment/make/hut.mk

