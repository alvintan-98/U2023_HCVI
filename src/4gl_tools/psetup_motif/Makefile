include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := patternSetupTool
	
WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

$(LOCAL_DEST)/syncRefEditor.o: CPPDEFS := -DLINUX -DLINUX_TARGET -DENVISION_TC -DPHASE_EV_TOOLS
