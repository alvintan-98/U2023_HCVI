include /vobs/lc-comp/cosmos/environment/make/base.mk

#rename to MP_UpcSupport when PatCompiler is ready
TARGET := MP_UpcSupport

CPPSOURCES := \
        pattern/MP_Pattern.cpp \
        pattern/MP_PatternLV.cpp \
        pattern/MP_Translator.cpp \
	pattern/MP_Plid.cpp \

CPPDEFS := \
	-DLINUX \
	-DMP_LINUX \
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
	-DSTAND_ALONE \

CPPFLAGS += \
	-fnon-call-exceptions \
	-funsigned-bitfields \
	-fmessage-length=0 \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/support_lib/include/ \
	-I/vobs/idrivers/support_lib/mp_digital/pattern_support \
	-I/vobs/idrivers/support_lib/mp_digital/waveform_compiler_support \
	-I/vobs/idrivers/config/phx_mp1/ \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

