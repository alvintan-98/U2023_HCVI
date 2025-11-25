include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION) \

LIBS := \
	-ldigital

COPY_FILES := \
	$(wildcard *.err *.un?) \
	$(wildcard SecondSetup/*.un?) \
	$(wildcard SecondSetup/Patterns/*.un?) \

include /vobs/lc-comp/cosmos/environment/make/sut.mk

