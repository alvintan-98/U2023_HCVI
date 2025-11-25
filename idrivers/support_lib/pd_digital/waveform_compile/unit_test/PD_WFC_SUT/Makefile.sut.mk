include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	PD_WFCompilerTest.cpp

CPPINCS := \
	-I/vobs/idrivers/support_lib/pd_digital/pattern \
	-I/vobs/idrivers/support_lib/pd_digital/waveform_compile \

COPY_FILES := $(wildcard *.gold *.una *.uno *.err)

CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

LIBS := -lpd_digital_support

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk


