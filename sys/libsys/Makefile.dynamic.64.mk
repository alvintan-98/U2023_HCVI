BUILD_BITS := 64

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := sys
AR_TARGET := sys
AR_LIB_DEST := $(ARCH_NAME)/$(LIB)

CPPINCS := \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/source/include/user \
	-I/usr/include/libxml2 \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src/include \
	-I/vobs/src \

LIBPATHS += -L$(BOOST_LIB_DIR)

# NOTE! Avoid adding internal libraries to libsys.
# It should be a small standalone library that can be linked by anything.

LIBS := \
	-lboost_unison_filesystem \
	-ldl \
	-lxml2 \
	-lCosmLib \
	-lcurl \
	-lstgcore_crash_handler \

WOPTIONS := -Wno-maybe-uninitialized 

$(LOCAL_DEST)_64/cxa_demangle.o: CPPFLAGS += -fno-strict-aliasing

include /vobs/lc-comp/cosmos/environment/make/compile.mk

ifneq "$(PRODUCT)" "uxi2evxa"
include /vobs/lc-comp/cosmos/environment/make/library.mk
endif

ifeq "$(PRODUCT)" "unison-tools"
# copy this file from the release destination into the unison_tools destination
library:: $(UNISON_TOOLS_DEST)/$(LIB)/lib$(TARGET).so

$(UNISON_TOOLS_DEST)/$(LIB)/%.so: $(LIB_DEST)/%.so
	$(copy-file)
	$(CHMOD) go-w $@
endif
