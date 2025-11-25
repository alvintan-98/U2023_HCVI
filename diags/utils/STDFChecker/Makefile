include /vobs/source/diags/DiagCommon.mk

##
## This makefile only works within a Unison view
##----------------------------------------------
CUSTOM_CFLAGS := -I./ \
#

CUSTOM_CFLAGS += $(ENVISION_FLAGS)

CUSTOM_LIBS := 
#

####################################################

.SUFFIXES:	.cpp .o
.cpp.o :
	$(GCCL) $(COMMON_CFLAGS) $(CUSTOM_CFLAGS) \
	$(LOCAL_CUSTOM_CFLAGS) -c $<

####################################################
## Targets
####################################################

UTIL_TARGET    := STDFChecker


####################################################
## Rules to make STDFChecker
####################################################

UTIL_SRCS := \
	STDFChecker.cpp \
	STDF4.cpp \
#

UTIL_OBJS = $(UTIL_SRCS:.cpp=.o)

####################################################


$(UTIL_TARGET):  $(UTIL_OBJS)
	$(GCCL) -o $@ $^ $(COMMON_CFLAGS) \
		$(CUSTOM_CFLAGS) $(LOCAL_CUSTOM_CFLAGS) \
		$(ENVISION_LIB_DIR) \
		$(CUSTOM_LIBS) \
#


clean:
	rm *.o STDFChecker


all:	\
	$(UTIL_TARGET) \
	install_inhouse \
	install_dcvtools


inhouse: \
	$(UTIL_TARGET) \
	install_inhouse

dcvtools:	\
	$(UTIL_TARGET) \
	install_dcvtools


install_inhouse:
	ev_copy -P -f $(UTIL_TARGET) $(CUSTOMER_DIR)/../inhouse/bin/

install_dcvtools:
	ev_copy -P -f $(UTIL_TARGET) /user/dcvtools/bin
