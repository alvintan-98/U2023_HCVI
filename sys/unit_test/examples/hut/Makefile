
include /vobs/sys/SysCommon.mk

LOCAL_CUSTOM_CFLAGS := -I/vobs/src/include -I/vobs/ltx_mtp

LOCAL_FULLPATH := $(PWD)

LOCAL_UTSO_SRCS := \
	HardwareLib.cpp \
	AnotherHardwareLib.cpp

LOCAL_HUT_SRCS := \
	HardwareTest.cpp \
	MultiHardwareTest.cpp

LOCAL_HUT_FILES := \
	$(LOCAL_UTSO_SRCS:%.cpp=%.utso) \
	SimpleWithIBA.una

include /vobs/sys/SysUnitTest.mk

