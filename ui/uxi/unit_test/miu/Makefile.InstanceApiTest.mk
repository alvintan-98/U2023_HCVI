include /vobs/build/make/base.mk

UT_NAME := miuInstanceApiTest.ut

CPPFLAGS := -DUXI_UNIT_TEST_UNISON
CPPSOURCES := \
		InstanceApiTest.cpp \
        StateCallback.cpp \
        StreamCallback.cpp \
        ProgramEventsCallback.cpp \
        GlobalFixture.cpp \
		UxiTestMain.cpp

include ../common.mk
include ./unit_test_common.mk

TESTARGS := --log_level=all -- --tpraFile=/opt/ltx/releases/${TARGET_NAME}/tpra_files/LatestBuild.tpra
# TESTARGS := -- --tpraFile=/opt/ltx/releases/${TARGET_NAME}/tpra_files/LatestBuild.tpra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
