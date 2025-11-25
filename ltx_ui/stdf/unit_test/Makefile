include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := stlistUT

LIBPATHS := -L$(ARCH_DEST)/$(LIB)  

LIBS := \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lboost_unison_unit_test_framework \

CPPINCS := -Iinclude -I$(BOOST_DIR)/include -I/vobs/sys/include

CPPSOURCES := stlistUT.cpp

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

