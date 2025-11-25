include /vobs/lc-comp/cosmos/environment/make/base.mk

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)

EXAMPLE_DEST  := $(TARGET_DEST)/3pdi/InstrumentExample/diagnostics
TEMPLATE_DEST := $(TARGET_DEST)/3pdi/template/diagnostics

prebuild:: \
	$(TEMPLATE_DEST)/Makefile \
	$(EXAMPLE_DEST)/Makefile \
	$(EXAMPLE_DEST)/ExampleVIDiag.cpp \
	$(EXAMPLE_DEST)/ExampleVIDiagLib.cpp \
	$(EXAMPLE_DEST)/ExampleVIDiag.h \
	$(EXAMPLE_DEST)/Example_Cal.xml \

$(TEMPLATE_DEST)/Makefile: 3pdi.Makefile
	$(copy-file)

$(EXAMPLE_DEST)/Makefile: 3pdi.Makefile
	$(copy-file)

$(EXAMPLE_DEST)/%: %
	$(copy-file)

postbuild::
	$(GMAKE) -k CUSTOMER_DIR=$(ARCH_DEST) ARCH_NAME=$(ARCH_NAME) BUILD_BITS=$(BUILD_BITS) --directory=$(EXAMPLE_DEST) all

