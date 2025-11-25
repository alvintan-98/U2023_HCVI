include /vobs/lc-comp/cosmos/environment/make/base.mk

LONGTEST_PHASE:= YES

UT_NAME:= waferidFileTest.ut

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
    -lboost_unit_test_framework-unison \
    -lboost_system-unison \
    -lboost_filesystem-unison \
    -lboost_system-unison \
    
LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath=$(ARCH_DEST)/$(LIB) \

prebuild::
	echo $(CPPSOURCES)

COPY_SOURCES := \
	unison_config \
    $(wildcard TestCase_Program/*/*.*) \
    $(wildcard TestCase_Program/*/*/*.*) \


COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk


include /vobs/lc-comp/cosmos/environment/make/unittest.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
