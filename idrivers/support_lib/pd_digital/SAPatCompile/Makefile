include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := PD_UpcSupport

CPPSOURCES := \
        pattern/PD_Pattern.cpp \
        pattern/PD_PatternLV.cpp \
        pattern/PD_Translator.cpp \

CPPDEFS := \
	-DLINUX \
	-DGX_LINUX \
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
	-fcheck-new \
	-funsigned-bitfields \
	-fmessage-length=0 \

CPPINCS := \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/config/phx_gx1 \
	-I/vobs/idrivers/support_lib/pd_digital \
	-I/vobs/idrivers/support_lib/pd_digital/burst \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
