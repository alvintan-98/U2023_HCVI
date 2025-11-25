include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := tmu_fxtmpDigitalPathHUT.cpp
UTSO_SOURCES := tmu_fxtmpDigitalPathLIB.cpp 

#una
COPY_FILES += $(wildcard *HUT.una)
COPY_FILES += device.uno
#err
COPY_FILES += tmu_fxtmpDigitalPathLIB.err
#patterns
COPY_FILES += Patterns/Pat1.uno
COPY_FILES += Patterns/Pat2r1.uno
COPY_FILES += Patterns/Pat2r2.uno


#hut specific
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3 

LIBPATHS:= \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lglobal_xs_digital

include /vobs/lc-comp/cosmos/environment/make/hut.mk

