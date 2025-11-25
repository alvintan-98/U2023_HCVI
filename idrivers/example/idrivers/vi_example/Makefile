include /vobs/lc-comp/cosmos/environment/make/base.mk

REVISION := 1.0

LIB_DEST := $(TARGET_DEST)/3pdi/$(ARCH_NAME)/plugins/idrivers/required/vi/vi_example/$(REVISION)

CPPSOURCES := \
	vi_template.cpp \
	vi_custom_dispatch_template.cpp \
	vi_DiagApiTemplate.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

WOPTIONS := -Wno-switch -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

EXAMPLE_DEST  := $(TARGET_DEST)/3pdi/InstrumentExample/idrivers
TEMPLATE_DEST := $(TARGET_DEST)/3pdi/template/idrivers

prebuild:: \
	$(TEMPLATE_DEST)/Makefile \
	$(EXAMPLE_DEST)/Makefile \
	$(EXAMPLE_DEST)/vi_template.cpp \
	$(EXAMPLE_DEST)/vi_template.h \
	$(EXAMPLE_DEST)/vi_custom_dispatch_template.cpp \
	$(EXAMPLE_DEST)/vi_custom_dispatch_template.h	\
	$(EXAMPLE_DEST)/vi_DiagApiTemplate.cpp \
	$(EXAMPLE_DEST)/vi_DiagApiTemplate.h \

$(TEMPLATE_DEST)/Makefile: 3pdi.Makefile
	$(copy-file)

$(EXAMPLE_DEST)/Makefile: 3pdi.Makefile
	$(copy-file)

$(EXAMPLE_DEST)/%: %
	$(copy-file)

