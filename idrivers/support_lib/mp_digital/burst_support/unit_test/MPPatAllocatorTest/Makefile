include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

.NOTPARALLEL: %.buildtest

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

LIBS := \
	-ldigital -lmp_digital_support -lLTXC_PHX_MP1 $(LICENSING_LIBRARY_ARGS)

include /vobs/lc-comp/cosmos/environment/make/sut.mk
