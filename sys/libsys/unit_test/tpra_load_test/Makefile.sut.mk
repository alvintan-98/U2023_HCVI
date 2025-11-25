include /vobs/lc-comp/cosmos/environment/make/base.mk

NO_RUNTEST := YES # temporary disable
SERIALTEST_PHASE := YES

UT_NAME:= sqa_tpra.ut

CPPSOURCES:= $(filter-out mainLong.cpp, $(wildcard *.cpp))

CPPINCS:= \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/src/include \
    -I/vobs/ui \
    -I/vobs/ltx_ui \
    -I/vobs/ltx_mtp \
    -I/vobs/ltx_libs \
    -I/vobs/lc-comp/cosmos \

LIBS:= \
    -levxa \
    -lCosmLib \
    -lstgcore_comm_utils \
    -lboost_unison_unit_test_framework \
    -lboost_unison_filesystem \
    
LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath=$(ARCH_DEST)/$(LIB) \

prebuild::
	echo $(CPPSOURCES)

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk


