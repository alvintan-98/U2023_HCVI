include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := breakTool

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

CPPINCS += \
	-I/vobs/ui \

LIBS += \
	-lui

$(LOCAL_DEST)/callbacks.o: CPPDEFS := -DLINUX_TARGET -DPHASE_EXEC_TOOLS
$(LOCAL_DEST)/enVisionInit.o: CPPDEFS := -DLINUX_TARGET -DPHASE_EXEC_TOOLS

