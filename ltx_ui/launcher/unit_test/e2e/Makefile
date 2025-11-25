# Custom valgrind args, we don't want to valgrind all of utlmon and utlrt
EXTRA_VALGRIND_TRACE_CHILDREN_SKIP := */utlrt,*/utlmon,*/restart_tester,*/mksim,/bin/sh,/usr/bin/uname,/usr/bin/dirname,/usr/bin/cat,/usr/bin/grep,/usr/bin/awk,*/launcher,*/optool

include /vobs/lc-comp/cosmos/environment/make/base.mk

SERIALTEST_PHASE := YES

#Comment out to run valgrind manually.
NO_VALGRIND := YES
NO_GCOV := YES

UT_NAME := ProgramLoadTest.ut

CPPINCS += \
        -isystem $(BOOST_DIR)/include \
        -I/vobs/sys \
        -I/vobs/lc-comp/cosmos/cosmlib \
        -I/vobs/ltx_ui \
        -I/vobs/ltx_mtp \
        -I/vobs/ltx_libs \

LIBPATHS := \

LIBS := \
        -lCosmLib \
        -levxa \
        -lstgcore_tpra \
        -lboost_unison_unit_test_framework \
        -lboost_unison_filesystem \
        -lboost_unison_regex \

LIBS +=  -Wl,--Bdynamic -Wl,--no-whole-archive
LIBS += -ldl

COPY_SOURCES := unison_config simple.una
COPY_DEST := /vobs/ltx_ui/launcher/unit_test/e2e/$(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

# to ignore cerr output
DIFFARGS := -r ".*" ""
EXTRA_RUNTEST_ARGS := 

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
