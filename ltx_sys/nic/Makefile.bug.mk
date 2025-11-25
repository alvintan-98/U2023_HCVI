include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := bug
BIN_DEST := $(ARCH_DEST)/com

CPPSOURCES := \

CXXSOURCES := \
	bug.cxx \
	bug_info.blt.cxx \

CPPINCS := \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \

CPPDEFS := -DLINUX_TARGET

LIBS := -levxa -lltx_util -lclasslib

%_info.blt.cxx:
	$(RM) -f $@
	/vobs/ltx_libs/bld_tools/buildInfo.ksh $(@:%_info.blt.cxx=%) > $@

clean::
	$(RM) -f bug_info.blt.cxx

WOPTIONS := -Wno-char-subscripts -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
