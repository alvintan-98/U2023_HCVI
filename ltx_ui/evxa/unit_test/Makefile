#Custom valgrind args, we don't want to valgrind all of utlmon and utlrt
EXTRA_VALGRIND_TRACE_CHILDREN_SKIP := */utlrt,*/utlmon,*/restart_tester,*/mksim,*/unisonif,*/ObjectProcessor,/bin/sh,/usr/bin/uname,/usr/bin/dirname,/usr/bin/cat,/usr/bin/grep,/usr/bin/awk
include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := evxatest.ut

SERIALTEST_PHASE := YES

#Including this because we have valgrind errors in the user API that are too dangerous to fix.
#Comment out to run valgrind manually.
NO_VALGRIND := YES

CPPSOURCES := \
	main.cpp \
	Fixtures.cpp \
	StartToolTest.cpp \
	StateNotification.cpp \
	StreamsClient.cpp \
	CommandNotification.cpp \
	TestheadConnectionTest.cpp \
	ProgramControlTest.cpp \
	LibEvxaTestMain.cpp \
	ProgramControlDatalogTest.cpp \
	ProgramControlFaprocTest.cpp \
	ProgramControlGemTest.cpp \
	ProgramControlProfilerTest.cpp \
	ProgramControlRobotInterfaceTest.cpp \
	ProgramControlStreamsTest.cpp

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
	-levxa \
	-lCosmLib \
	-lstgcore_comm_utils \
	-lstgcore_tpra \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lboost_unison_regex \

buildtest:: $(LOCAL_DEST)/unison_config

clean::
	$(RM) -rf test_program/build

TESTARGS := -- --release=current
# TESTARGS := -- --release=U1909
# TESTARGS := -- --release=U1709
# TESTARGS := -- --release=U4
# TESTARGS := -- --release=current,U1709,U4

$(LOCAL_DEST)/unison_config:	unison_config
	$(copy-file)
	$(CHMOD) 444 $@

# ignore stderr output, since restart tester prints to there
DIFFARGS := -r ".*" ""
EXTRA_RUNTEST_ARGS := 
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
