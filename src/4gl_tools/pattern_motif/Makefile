include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := patternTool
	
# for CrashHandler
CXXFLAGS += -g

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

# TODO: Debug this issue where it appears to be 'new'ing a very very large sizae
$(LOCAL_DEST)/patDispActions.o: WOPTIONS += -Wno-alloc-size-larger-than
