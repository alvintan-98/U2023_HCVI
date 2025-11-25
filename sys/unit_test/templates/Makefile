include /vobs/idrivers/IdriversCommon.mk

UT_NAMES := <uniqueName1> <uniqueName2>
LOCAL_FULLPATH := $(PWD)

LOCAL_CUSTOM_CFLAGS := -DTC -DPHASE_EXEC_TOOLS $(DMD_INCLUDE) -DDIAMOND_LINUX

# link in the DMD drivers
DMD_LIB:= -lUTLSupport -lServices -lRTOM

## LOCAL{1,3}_LIBRARY is an additional option for the linker
# link in the DMD drivers
CUSTOMER_DMD:= $(CUSTOMER_DIR)/lib
LOCAL_EUT_LIBRARIES:= \
		 -L$(CUSTOMER_DMD) \
		 -Wl,-rpath,$(CUSTOMER_DMD) \
		 $(DMD_LIB) \

LOCAL_EUT_SRCS := $(UT_NAMES:%=%EUT.cpp)

# for HUT
LOCAL_HUT_SRCS := $(UT_NAMES:%=%HUT.cpp)

# this is to make the shared library which is common to both EUT and HUT
LOCAL_UTSO_SRCS := $(UT_NAMES:%=%LIB.cpp)

# for AUT
LOCAL_AUT_SRCS := $(UT_NAMES:%=%AUT.cpp)

# utso and uno files required for EUT
# this tells the build to copy these files into the unit_test directory of the build
# the ut file is copied by default
LOCAL_EUT_FILES := $(UT_NAMES:%=%LIB.utso) $(UT_NAMES:%=%EUT.uno) $(UT_NAMES:%=%EUT.err) user_config

# for HUT
LOCAL_HUT_FILES := $(UT_NAMES:%=%LIB.utso) $(UT_NAMES:%=%HUT.una) README.txt

# for AUT
LOCAL_AUT_FILES := $(UT_NAMES:%=%AUT.una) README.txt

include /vobs/idrivers/IdriversUnitTest.mk
