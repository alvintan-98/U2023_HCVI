include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	HSI_WFCompilerTest.cpp

CPPINCS := \
	-I/vobs/idrivers/support_lib/hsi_digital/pattern \
	-I/vobs/idrivers/support_lib/hsi_digital/waveform_compile \

COPY_FILES := $(wildcard *.gold *.una *.uno *.err *.xml)

CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

LIBS := -lhsi_digital_support

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk


