include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := packageTool
	
WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

$(LOCAL_DEST)/callbacks.o: CPPDEFS := -DLINUX -DLINUX_TARGET -DENVISION_TC -DPHASE_EV_TOOLS
$(LOCAL_DEST)/tool_frames.o: CPPDEFS := -DLINUX -DLINUX_TARGET -DENVISION_TC -DPHASE_EV_TOOLS
