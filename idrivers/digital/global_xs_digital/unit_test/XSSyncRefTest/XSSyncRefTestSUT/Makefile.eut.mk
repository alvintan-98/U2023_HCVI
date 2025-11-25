include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := XSSyncRefTestSUT.cpp

UTSO_SOURCES := $(wildcard *LIB.cpp)

COPY_FILES := $(wildcard *.err *.uno *.una)

CPPDEFS := -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

CPPINCS := \
	-I /vobs/idrivers/support_lib/include \
	-I /vobs/idrivers/support_lib/include/xs \

UTSO_LIBS := -lxs_digital_support -lxs_pattern_translator -lutl_digital

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
