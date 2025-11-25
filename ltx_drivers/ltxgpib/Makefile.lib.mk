include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ltxgpib

CPPSOURCES := \
	ltx_gpib.cpp \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I$(GPIB_DIR) \
	-I/vobs/ltx_libs/genutil \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive	\
	-fmessage-length=0 \

LIBPATHS := \
	-Wl,-rpath,'$$ORIGIN' \

LIBS := \
	-lc \
	-ldl \
	-lpthread \
	-lgenutil \
	-lGpibWrapper \
	-lusb-1.0

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

