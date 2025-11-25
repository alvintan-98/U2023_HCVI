include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/config/phx_pd3x \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/pd_digital/burst \
	-I/vobs/idrivers/support_lib/pd_digital/pattern \
	-I/vobs/idrivers/support_lib/pd_digital/waveform_compile \
	-I/vobs/lc-comp/core 


LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/optional/digital/type_pd/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/optional/digital/type_pd/$(IDRIVERS_REVISION) \

UTSO_LIBS := -ltype_pd_digital -lpd_digital_support

COPY_FILES :=  $(wildcard *.uno) PDWFCaptureEUT.uno PDWFCaptureEUT.err unison_config $(wildcard *SimDataFile.txt)

include /vobs/lc-comp/cosmos/environment/make/eut.mk

