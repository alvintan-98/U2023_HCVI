include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := genutil

CXXSOURCES := \
	MessageLog.cxx \
	auto_response.cxx \
	cfg_profile.cxx \
	event_timeout.cxx \
	gen_io_util.cxx \
	numtoa.cxx \
	randomizer.cxx \
	sim_util.cxx \
	wafer_sim.cxx \
	zstr.cxx \
	redirect_stream.cxx \
	errnotxt.cxx \
	getexename.cxx \
	wafer_mapper.cxx \

CPPDEFS := \
	-DLINUX_TARGET \
	-DSTAND_ALONE \

CPPINCS := \
	-I/vobs/ltx_libs \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I. \
	-I./include \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-fmessage-length=0 \
	-fpermissive \
	-pthread \
	-shared \
    -fnon-call-exceptions \

WOPTIONS := -Wno-char-subscripts -Wno-unused-but-set-variable

SHLIB_BASENAME := lib$(TARGET).so
SHLIB_LTX_BASENAME := libltx$(TARGET).so
SHLIB_LTX := $(ARCH_DEST)/$(LIB)/$(SHLIB_LTX_BASENAME)

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

postbuild:: $(SHLIB_LTX)

$(ARCH_DEST)/lib/$(SHLIB_LTX_BASENAME): $(ARCH_DEST)/$(LIB)/$(SHLIB_BASENAME)
	(cd $(dir $@); $(LN) -s -f $(SHLIB_BASENAME) $(SHLIB_LTX_BASENAME))

