include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := memoryTool
	
WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

$(LOCAL_DEST)/tool_frames.o: CPPDEFS := -DLINUX -DLINUX_TARGET -DENVISION_TC -DPHASE_EV_TOOLS
