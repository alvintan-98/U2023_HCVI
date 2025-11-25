include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := gpib_check

CPPSOURCES := \
	gpib_check.cpp \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I$(GPIB_DIR) \
	-I/vobs/ltx_libs/genutil \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L. \
	-L./linux \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath,'$$ORIGIN'/../$(LIB) \

LIBS := \
	-lc \
	-lpthread \
	-lgenutil \
	-ldl \
	-lltxgpib \
	-lCosmLib \
	$(LICENSING_LIBRARY_ARGS) \
	-lGpibWrapper \
	-lusb-1.0 \

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive	\
	-fmessage-length=0 \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

