ifndef SOURCE_HOME

include /vobs/source/SourceCommon.mk

SOURCE_HOME = /vobs/embedded

endif

## Putting this outside the ifndef resets the variable for each directory
##------------------------------------------------------------------------------
## All the source for each stage's library and it's dependent.
LOCAL_DEPS          :=
LOCAL_CUSTOM_CFLAGS :=

LOCAL1_SRCS :=
LOCAL3_SRCS :=

## Additional library required to do the local library
LOCAL1_LIBRARY :=
LOCAL3_LIBRARY :=

## All the unit test source and associated files to be installed
LOCAL_SUT_SRCS  :=
LOCAL_AUT_SRCS  :=
LOCAL_HUT_SRCS  :=
LOCAL_EUT_SRCS  :=
LOCAL_UTSO_SRCS :=
LOCAL_UNSO_SRCS :=

LOCAL_SUT_LIBRARIES  :=
LOCAL_AUT_LIBRARIES  :=
LOCAL_HUT_LIBRARIES  :=
LOCAL_EUT_LIBRARIES  :=
LOCAL_UTSO_LIBRARIES :=

LOCAL_SUT_FILES :=
LOCAL_AUT_FILES :=
LOCAL_HUT_FILES :=
LOCAL_EUT_FILES :=

LOCAL_UT_TOOL :=
LOCAL_UT_EVTC :=
LOCAL_UT_UTL  :=
LOCAL_UT_PROG :=
LOCAL_UT_CPP  :=

##------------------------------------------------------------------------------
## LIB{1,3}_TARGETS is the name of the library, where all the objects
## within subdirectory's Makefile will be linked into.
LIB1_TARGETS :=
LIB3_TARGETS :=

##------------------------------------------------------------------------------
## relative directory where the library get installed into $(CUSTOMER_DIR)
INSTALL_TO_DIR :=
