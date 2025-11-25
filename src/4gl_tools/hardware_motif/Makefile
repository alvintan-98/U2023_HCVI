include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := hardwareTool
BIN_DEST := $(INHOUSE)/bin

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

$(LOCAL_DEST)/enVisionInit.o: CPPDEFS := -DLINUX -DLINUX_TARGET -DENVISION_TC -DPHASE_EV_TOOLS
$(LOCAL_DEST)/tool_frames.o: CPPDEFS := -DLINUX -DLINUX_TARGET -DENVISION_TC -DPHASE_EV_TOOLS

# Override the default

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB)/vendor \

