include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
        mp_upc_digital.cpp \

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
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include/ \
	-I/vobs/source/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/support_lib/mp_digital/pattern_support \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/mp_digital/waveform_compiler_support \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

include /vobs/lc-comp/cosmos/environment/make/compile.mk

# rename to MP_UpcDigital when PatCompiler is ready
TARGET := MP_UpcDigital
#LIBS := -lmp_digital_support

include /vobs/lc-comp/cosmos/environment/make/library.mk

