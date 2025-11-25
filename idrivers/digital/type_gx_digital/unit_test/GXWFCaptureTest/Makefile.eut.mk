include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS := \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/type_gx/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/type_gx/$(IDRIVERS_REVISION) \

UTSO_LIBS :=  -ltype_gx_digital -lgx_digital_support

COPY_FILES :=  $(wildcard *.uno) GXWFCaptureEUT.uno GXWFCaptureEUT.err unison_config $(wildcard *SimDataFile.txt)

include /vobs/lc-comp/cosmos/environment/make/eut.mk

