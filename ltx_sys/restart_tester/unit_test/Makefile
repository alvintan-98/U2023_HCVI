#Custom valgrind args, we don't want to valgrind all of utlmon and utlrt
EXTRA_VALGRIND_TRACE_CHILDREN_SKIP := */utlrt,*/utlmon,*/restart_tester,*/mksim,*/unisonif,*/ObjectProcessor,/bin/sh,/usr/bin/uname,/usr/bin/dirname,/usr/bin/cat,/usr/bin/grep,/usr/bin/awk
include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := restartTesterTest.ut

# SERIALTEST_PHASE := YES

CPPSOURCES := \
	TestMain.cpp \
	Fixtures.cpp \


CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include

LIBPATHS += \
	-L$(ARCH_NAME)/$(LIB) \
	-L$(BOOST_DIR)/$(LIB) \

LIBS := \
	-lCosmLib \
	-lstgcore_tpra \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lboost_unison_regex \
        -lboost_unison_chrono \
	-lstgcore_comm_utils \


# TESTARGS := -- --release=current,U1709,U4

# ignore stderr output, since restart tester prints to there
DIFFARGS := -r ".*" ""
EXTRA_RUNTEST_ARGS := 
include /vobs/lc-comp/cosmos/environment/make/unittest.mk


