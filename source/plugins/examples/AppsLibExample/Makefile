include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := AppsLibExample.cpp include/AppsLibExample.h application/Test.cpp application/Test.una README.txt
COPY_DEST    := $(TARGET_DEST)/3pdi/AppsLibExample/plugin

include /vobs/lc-comp/cosmos/environment/make/copy.mk

prebuild::	$(COPY_DEST)/Makefile

$(COPY_DEST)/Makefile: Makefile.3pdi
	$(copy-file)

postbuild::
	$(GMAKE) CUSTOMER_DIR=$(ARCH_DEST) --directory=$(COPY_DEST) build

doc::
	$(GMAKE) CUSTOMER_DIR=$(ARCH_DEST) --directory=$(COPY_DEST) doc

clean::
	$(RM) -rf $(TARGET_DEST)/3pdi/$(ARCH_NAME)/AppsLibExample

