include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := vi
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/vi/apps/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-fnon-call-exceptions \
	-Wreturn-type \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \

COPY_SOURCES := VI_general.xml

WOPTIONS := -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/vi/apps/VI.h

$(ARCH_DEST)/unison/ltx/include/vi/apps/VI.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/vi/apps/VI.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/vi/apps/VI.h: VI.h
	$(copy-file-without-doxygen)

