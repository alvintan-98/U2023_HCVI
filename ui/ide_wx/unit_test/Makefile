include /vobs/ui/UiCommon.mk

LOCAL_FULLPATH := $(SOURCE_HOME)/ide_wx/unit_test

CUSTOM_CFLAGS := $(ENVISION_INCLUDE) $(LTX_INCLUDE) -lrt

LOCAL_UTSO_SRCS := \
	IDETestLib.cpp

LOCAL_HUT_SRCS := \
	IDETest.cpp

LOCAL_HUT_FILES := \
	$(LOCAL_UTSO_SRCS:%.cpp=%.utso) \
	IDETest.una

include /vobs/ui/UiUnitTest.mk
