include /vobs/methods/MethodCommon.mk

LOCAL_FULLPATH := $(SOURCE_HOME)/test/unit_test

LOCAL_UTSO_LIBRARIES := /ltx/unison/ltx/methods/i686_linux/CoreMethods.unso

LOCAL_UTSO_SRCS := \
	CoreFamilyUTlib.cpp \
	BoardIDTestUTlib.cpp \
	ConnectionsUTlib.cpp \
	DCTestUTlib.cpp \
	FocusCalibrationUTlib.cpp \
	FreqTestUTlib.cpp \
	FuncTestUTlib.cpp \
	MarginTestUTlib.cpp \
	MemoryTestUTlib.cpp \
	PowerTestUTlib.cpp \
	SearchTestUTlib.cpp \
	XORCalibrationUTlib.cpp

LOCAL_HUT_SRCS := \
	CoreMethodsUT.cpp

LOCAL_DEPS := \
	/vobs/sys/include/unit_test/LtxHutMacros.h \
	$(SOURCE_HOME)/test/CoreFamily.h \
	$(SOURCE_HOME)/test/BoardIDTest.h \
	$(SOURCE_HOME)/test/Connections.h \
	$(SOURCE_HOME)/test/DCTest.h \
	$(SOURCE_HOME)/test/FocusCalibration.h \
	$(SOURCE_HOME)/test/FreqTest.h \
	$(SOURCE_HOME)/test/FuncTest.h \
	$(SOURCE_HOME)/test/MarginTest.h \
	$(SOURCE_HOME)/test/MemoryTest.h \
	$(SOURCE_HOME)/test/PowerTest.h \
	$(SOURCE_HOME)/test/SearchTest.h \
	$(SOURCE_HOME)/test/XORCalibration.h

LOCAL_HUT_FILES := \
        $(LOCAL_UTSO_SRCS:%.cpp=%.utso) \
	Evos/Pat1.evo \
	Evos/$(TESTER)/Pat1.epf \
        CoreMethodsUT.una

LOCAL_CUSTOM_CFLAGS := $(ENVISION_FLAGS)

include /vobs/methods/MethodUnitTest.mk
