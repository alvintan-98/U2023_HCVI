include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := tmu_fxtmpDigitalPathEUT.cpp    
UTSO_SOURCES := tmu_fxtmpDigitalPathLIB.cpp 

#una
COPY_FILES += tmu_fxtmpDigitalPathHUT.una
COPY_FILES += device.uno
#err
COPY_FILES += tmu_fxtmpDigitalPathEUT.err
#patterns

COPY_FILES += Patterns/Pat1.uno
COPY_FILES += Patterns/Pat2r1.uno
COPY_FILES += Patterns/Pat2r2.uno

#eut specific
CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lglobal_xs_digital


include /vobs/lc-comp/cosmos/environment/make/eut.mk

