include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES  := $(wildcard idl/* */*.cpp */*.h */include/*.h */config.xml */README.txt docs/html/*)
COPY_DEST     := $(TARGET_DEST)/3pdi/LBReaderExample
TEMPLATE_DEST := $(TARGET_DEST)/3pdi/template

include /vobs/lc-comp/cosmos/environment/make/copy.mk

prebuild:: \
	$(COPY_DEST)/plugin/Makefile \
	$(COPY_DEST)/tool/Makefile \
	$(TEMPLATE_DEST)/plugin/Makefile \
	$(TEMPLATE_DEST)/tool/Makefile \

$(COPY_DEST)/plugin/Makefile: plugin/Makefile.3pdi
	$(copy-file)

$(COPY_DEST)/tool/Makefile: tool/Makefile.3pdi
	$(copy-file)

$(TEMPLATE_DEST)/plugin/Makefile: plugin/Makefile.3pdi
	$(copy-file)

$(TEMPLATE_DEST)/tool/Makefile: tool/Makefile.3pdi
	$(copy-file)

postbuild::
	$(GMAKE) CUSTOMER_DIR=$(ARCH_DEST) BUILD_BITS=$(BUILD_BITS) --directory=$(COPY_DEST)/plugin build
	$(GMAKE) CUSTOMER_DIR=$(ARCH_DEST) BUILD_BITS=$(BUILD_BITS) --directory=$(COPY_DEST)/tool all

#doc::
#	$(GMAKE) CUSTOMER_DIR=$(ARCH_DEST) --directory=$(COPY_DEST)/plugin doc

clean::
	$(RM) -rf $(COPY_DEST)

