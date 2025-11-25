include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME:= exprProcTypeTest.ut

#Loads unison
SERIALTEST_PHASE := YES

CPPSOURCES:= ExprProcTypeTest.cpp

CPPINCS:= \
	-I/vobs/release/include \
    -isystem $(BOOST_DIR)/include \
	-isystem $(VALGRIND_DIR)/include \

LIBS:= \
	-lstgcore_uxi \
	-lstgcore_uipc \
    -lboost_unison_unit_test_framework \
    
LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath=$(ARCH_DEST)/$(LIB) \

$(ARCH_NAME)_$(BUILD_BITS)/test_program/$(ARCH_NAME)/libAppLib.un.so: $(ARCH_NAME)_$(BUILD_BITS)/test_program/AppLib.cpp $(ARCH_NAME)_$(BUILD_BITS)/test_program/testprogram.una
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f $(ARCH_NAME)_$(BUILD_BITS)/test_program/testprogram.una

buildtest:: $(ARCH_NAME)_$(BUILD_BITS)/test_program/$(ARCH_NAME)/libAppLib.un.so

COPY_SOURCES := \
    unison_config \
    $(wildcard test_program/*.*) \

COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)
MALLOC_LIBS := 

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
