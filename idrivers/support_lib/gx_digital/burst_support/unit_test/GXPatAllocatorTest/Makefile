include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

.NOTPARALLEL: %.buildtest

CPPINCS := \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/release/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \

LIBS := \
	-ldigital -lgx_digital_support $(LICENSING_LIBRARY_ARGS)

COPY_FILES := $(wildcard *.err* *.uno *.uno.gz *.una *.xml)

include /vobs/lc-comp/cosmos/environment/make/sut.mk


