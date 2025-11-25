BUILD_BITS := 64

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := dspif

CPPDEFS := \
	-DDSP_LIBRARY \
	-pthread \

CPPINCS := \
	-I/user/tools/Linux/Development/java/jdk1.6.0_18/include \
	-I/user/tools/Linux/Development/java/jdk1.6.0_18/include/linux \
	-I/vobs/lc-comp/csg_core/awt/stc/WaveformMath/ant-build \
	-I../dsp \

LIBS := \
	-lawtdsp \
	-ldl \
	-lrt \
	-pthread \

WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
