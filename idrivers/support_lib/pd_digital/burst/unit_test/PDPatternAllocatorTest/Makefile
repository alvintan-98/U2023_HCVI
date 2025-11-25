include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

.NOTPARALLEL: %.buildtest

CPPINCS := \
	-I /vobs/idrivers/support_lib/include/ \
	-I /vobs/idrivers/support_lib/pd_digital/pattern/ \
	-I /vobs/idrivers/support_lib/pd_digital/waveform_compile/ \
	-I /vobs/idrivers/support_lib/pd_digital/burst/ \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \

LIBS := \
	-ldigital -lpd_digital_support

COPY_FILES := $(wildcard *.err* *.uno *.uno.gz *.una *.xml)

include /vobs/lc-comp/cosmos/environment/make/sut.mk


