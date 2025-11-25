include /vobs/lc-comp/cosmos/environment/make/base.mk

AR_TARGET := extm_common_lib

CPPSOURCES := \
	extm_dsp_info.cpp \
   	extm_registers.cpp \
   	extm_status_display.cpp \

CPPINCS := \
	-I. \
	-I.. \
	-I./include \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \

CPPFLAGS += \
	-pthread \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
#

OPTIMIZATION_OPTIONS := \
	-g \
#

CPPDEFS := \
	-DLINUX_TARGET \
	-DHOME_COMPILE \
	-DEXTM_USER_RESET \
#

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/lib/ \
	-L$(ARCH_DEST)/lib \
	-Wl,-rpath=$(ARCH_DEST)/lib \
	-L/usr/X11R6/lib \
	-L../evxa/linux/ \
#

LIBS := \
#

include /vobs/lc-comp/cosmos/environment/make/compile.mk

LIB_DEST := $(ARCH_DEST)/extm/lib
library::   $(LIB_DEST)/$(AR_TARGET).a

CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)

$(LIB_DEST)/%.a: $(CPPOBJECTS)
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	/usr/bin/ld -r -o $@ $?

postbuild :: /vobs/ltx_drivers/sw_api_extm/$(AR_TARGET).a \
		linux/extm_registers.o linux/extm_status_display.o

/vobs/ltx_drivers/sw_api_extm/%.a : $(LIB_DEST)/%.a
	$(copy-file)

linux/%.o: $(LOCAL_DEST)/%.o
	$(copy-file)

clean::
	$(RM) -rf $(LOCAL_DEST)
	$(RM) -rf $(LIB_DEST)/$(TARGET).a
	$(RM) -rf /vobs/ltx_drivers/sw_api_extm/$(AR_TARGET).a
	$(RM) -rf linux/*.o

