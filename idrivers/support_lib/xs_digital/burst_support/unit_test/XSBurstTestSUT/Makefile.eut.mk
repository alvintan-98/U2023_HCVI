include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := XSBurstTestSUT.cpp

UTSO_SOURCES := XSBurstTestLIB.cpp

CPPINCS := \
	-I /vobs/idrivers/support_lib/include \
	-I /vobs/idrivers/support_lib/include/xs \

COPY_FILES := $(wildcard *.uno *.una *.err *.gold)

CPPDEFS := -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

UTSO_LIBS := -lxs_digital_support -lxs_pattern_translator -lutl_digital

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk


