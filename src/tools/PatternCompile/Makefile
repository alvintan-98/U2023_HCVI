# Set PURE_SKIP to any other value or unset if you want this directory 
# to be instrumented by Purify/PureCov/Quantify. base.mk must be included
# **after** PURE_SKIP if it's defined because it's used by base.mk
PURE_SKIP := no

include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	PatternCompile.cpp \
	PatternCompileLib.cpp  \
	PatternCompileSupport.cpp \
	pat_yy_mylex.cpp \
	pat_yy_mypsr.cpp \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION  \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-D__EXTERN_C__ \
	-DSTAND_ALONE \
	-DSA_PAT_COMPILE \
	-Dyy_assert_disable_   \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPINCS := \
	-I. \
	-I/vobs/release/include \
	-I/vobs/idrivers \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
	-I/vobs/src/4gl/object_load \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/usr/X11R6/include \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

TARGET := upc

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,--enable-new-dtags \
	-L/usr/X11R6/lib \

LIBS := \
	-rdynamic \
	-pthread \
	-lm \
	-lXm \
	-lXt \
	-lyxx \
	-lltx_sac_stage1 \
	-lltx_sac_stage3 \
	-lltx_com \
	/vobs/release/$(ARCH_NAME)/$(LIB)/libltx_main.a \
	-lltx_sa_hw \
	-Bstatic \
	-lz \
	-lnsl \
	-lrt \
	-lnsl \
	-ldl \
	-lcrypt\
	-lrt \
	-lCosmLib \
	-lsys \
	-lstgcore_tpra \
	-lboost_unison_filesystem \
	-lstgcore_fileapi \
	-lstgcore_ascii_io \
	-lstgcore_program_data \
	$(ENCRYPTION_LIBRARY_ARGS) \


# SPR 147661: there are symbols (actually some operators/methods for
# StringS and IntS which are not implemented. On Centos 6.2 this makes
# GCC 4.4 linker to die on unresolved symbols. On Centos 4.6 (GCC 4.1
# linker) this works OK though. As a temporary solution I am setting
# these unresolved symbols to be ignored on Centos 6.2 only, unless
# the issue is completely fixed (see SPR 147698 for more details) 

# New linker needs this option instead
LD += -Wl,--allow-shlib-undefined

prebuild:: pat_yy_mylex.cpp pat_yy_err.tbl

pat_yy_mylex.cpp: PatternCompile.yxx
	$(RM) -f pat_yy_mylex.cpp pat_yy_mypsr.cpp
	/vobs/vendor/Yacc++/Version2.4/linux/ltx/bin/yxx $< -no_debug -table small -include /vobs/src/4gl/object_load
	$(MV) yy_mylex.cxx pat_yy_mylex.cpp
	$(MV) yy_mypsr.cxx pat_yy_mypsr.cpp

clean::
	$(RM) -f yy_lex.err
	$(RM) -f yy_mylex.cxx
	$(RM) -f yy_mylex.h
	$(RM) -f yy_mypsr.cxx
	$(RM) -f yy_mypsr.h
	$(RM) -f yy_myref.h
	$(RM) -f pat_yy_mylex.cpp pat_yy_mypsr.cpp
	$(RM) -f pat_yy_err.tbl


$(LOCAL_DEST)/pat_yy_mylex.o: CPPFLAGS += -w

pat_yy_err.tbl: yy_errs
	/vobs/vendor/Yacc++/Version2.4/linux/ltx/bin/yy_etbl -prefix pat_yy_ yy_errs

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
