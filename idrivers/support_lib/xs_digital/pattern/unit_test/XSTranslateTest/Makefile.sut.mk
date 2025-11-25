include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	XSTranslateTestSUT.cpp

CPPINCS := \
-I /vobs/objects/ \
-I /vobs/idrivers/support_lib/ \
-I /vobs/idrivers/support_lib/include \
-I /vobs/idrivers/support_lib/include/xs \

CPPDEFS :=

LIBS := \
-l xs_digital_support \
-l xs_pattern_translator \
-l utl_digital \


COPY_FILES := $(wildcard *.err *.uno *.una *.gold *.upf.orig) unison_config \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk


