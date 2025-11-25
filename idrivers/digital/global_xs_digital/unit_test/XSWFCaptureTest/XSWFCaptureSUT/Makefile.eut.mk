include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := XSWFCaptureEUT.cpp
UTSO_SOURCES := XSWFCaptureLIB.cpp

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS :=  -lglobal_xs_digital

COPY_FILES +=  unison_config
COPY_FILES += captures.uno
COPY_FILES += device.uno
COPY_FILES += PatCPMDataRatio2.uno
COPY_FILES += PatCPMLong.uno
COPY_FILES += PatCPM.uno
COPY_FILES += PatDash.uno
COPY_FILES += PatCPM_WithKA.uno
COPY_FILES += PatKAPCountUp.uno
COPY_FILES += XSWFCaptureEUT.una

include /vobs/lc-comp/cosmos/environment/make/eut.mk

