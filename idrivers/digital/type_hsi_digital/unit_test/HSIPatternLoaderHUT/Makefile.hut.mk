include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lhsi_digital_support -lHsixResourceConverter

LIBPATHS     := \
	-L$(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/hsix/$(HSI1X_REVISION)

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
	-I/vobs/idrivers/config/phx_hsi1x \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/hsi_digital/burst \
        -I/vobs/idrivers/support_lib/hsi_digital/pattern \
        -I/vobs/idrivers/support_lib/hsi_digital/waveform_compile \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers\

COPY_FILES:= $(wildcard *.err *HUT.qfc *HUT.una *unison_config unison_config.* *.uno *.txt)

include /vobs/lc-comp/cosmos/environment/make/hut.mk








