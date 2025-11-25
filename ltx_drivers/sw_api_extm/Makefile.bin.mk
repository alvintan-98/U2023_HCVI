include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/extm/examples
COPY_SRC := examples
COPY_SOURCES := \
	extm_name_filter_list \
	extm_configurator_rules \
	extm_extm_op1_driver.c \
	extm_extm_op1_driver.h \
	extm_extm_op1_inventory.c \
	extm_extm_op1_status.c \
	extm_makefile \
	extm_op1.eva \
	extm_op1.tp \
	extm_op1.sdf \
	sw_api_tutorial.html \

TARGET := cadsyn

CPPSOURCES := \
	extm_syntax_parser.cpp \

CPPDEFS := \
	-DLINUX_TARGET \

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \

LIBS := \
	/vobs/release/$(ARCH_NAME)/lib/libltx_util.a \
	/vobs/release/$(ARCH_NAME)/lib/libclasslib.a \

BIN_DEST := $(ARCH_DEST)/com
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk

LOCAL_LINK1 := linux/$(TARGET)
LOCAL_LINK2 := ./$(TARGET)
LOCAL_LINK3 := envision/$(TARGET)

postbuild:: $(LOCAL_LINK1) $(LOCAL_LINK2) $(LOCAL_LINK3)
clean:: 
	$(RM) -f $(LOCAL_LINK1) $(LOCAL_LINK2) $(LOCAL_LINK3)

$(LOCAL_LINK1): /vobs/ltx_drivers/sw_api_extm/$(LOCAL_DEST)/$(TARGET)
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $< $@

$(LOCAL_LINK2): /vobs/ltx_drivers/sw_api_extm/$(LOCAL_DEST)/$(TARGET)
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $< $@

$(LOCAL_LINK3): /vobs/ltx_drivers/sw_api_extm/$(LOCAL_DEST)/$(TARGET)
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $< $@

