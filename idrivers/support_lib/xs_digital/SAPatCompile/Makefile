include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := FX_UpcSupport

CPPSOURCES := \
        pattern/XS_Pattern.cpp \
        pattern/XS_PatternLV.cpp \
        pattern/XS_PatternLVScan.cpp \
        pattern/XS_PatternLVSupport.cpp \
	pattern/XS_PatternWorkSpace.cpp \
        xs_pattern_translator/XS_GenericToSplit.cpp \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DDNT \
	-DVX6 \
	-DVX6_TEMPNT \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DSTAND_ALONE \
	-DSA_PAT_COMPILE \
	-DNARROWPROTO \
	-DSTAGE=3 \
	-DSTAGENAME=Stage3 \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPFLAGS += \
	-fnon-call-exceptions \
	-funsigned-bitfields \
	-fmessage-length=0 \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/support_lib/xs_pattern_translator \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

include /vobs/lc-comp/cosmos/environment/make/compile.mk

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/library.mk

