include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := DuplicateSymbolsTest.ut

CPPDEFS := -DDUPLICATE_SYMBOLS_UNIT_TEST

CPPINCS := \
	-I../.. \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath=$(ARCH_DEST)/$(LIB) \

LIBS := \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	
TESTARGS := --log_level=all

$(ARCH_NAME)/libSimpleTestLibrary.un.so: DuplicateSymbolsLibrary.uno DuplicateSymbolsLibrary.cpp
	$(BUILD_BASE)/$(ARCH_NAME)/bin/MethodCompiler -f DuplicateSymbolsLibrary.uno          

buildtest:: $(ARCH_NAME)/libSimpleTestLibrary.un.so

runtest:: $(ARCH_NAME)/libSimpleTestLibrary.un.so

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
