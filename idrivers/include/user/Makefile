include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := $(wildcard *.h)
COPY_DEST    := $(ARCH_DEST)/unison/ltx/include

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk

$(COPY_DEST)/UnisonDiagnosticDrivers.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/UnisonDiagnosticDrivers.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/UnisonDiagnosticDrivers.h: UnisonDiagnosticDrivers.h
	$(copy-file)


