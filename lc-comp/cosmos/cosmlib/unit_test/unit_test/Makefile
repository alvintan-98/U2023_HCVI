include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := cosmLibUnitTest.ut

SERIALTEST_PHASE := YES

CPPSOURCES := \
	main.cpp \
	FileUtilUnitTest.cpp \
	ProcessUnitTest.cpp

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include

LIBPATHS += \
	-L$(ARCH_NAME)/$(LIB) \
	-L$(BOOST_DIR)/$(LIB) \


LIBS := \
	-lCosmLib \
	-lstgcore_comm_utils \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lboost_unison_regex \

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
