ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs
VOBS := /vobs

CXX_IS_CLANG := yes
LLVM_VERSION := v8.0_svn348083

include $(VOBS)/build/make/base.mk
BOOST_VERSION := 1.70.0

BOOST_DIR := /user/tools/LINUX/Development/boost/v$(BOOST_VERSION)/$(KERNEL_RELEASE)/clang-8.0.0

ifeq "$(DO_GCOV)" "text"
    export THROTTLE_LEVEL:= 3
    INSTRUMENTATION_CPPFLAGS += -O0 -fprofile-arcs -ftest-coverage
    INSTRUMENTATION_LDFLAGS  += --coverage
    CPPFLAGS += $(INSTRUMENTATION_CPPFLAGS)
    LDFLAGS += $(INSTRUMENTATION_LDFLAGS)
endif

dumpy::
	echo $(DO_GCOV)

# For boost, until we compile a newer version, we need to turn back on some libc++ features
CPPFLAGS += \
	-std=c++2a \
	$(MBITS) \
	-fPIC \
	-fmessage-length=0 \
	-fnon-call-exceptions \
	-D_LIBCPP_ENABLE_CXX17_REMOVED_AUTO_PTR \
	-D_LIBCPP_ENABLE_CXX17_REMOVED_BINDERS \
	-D_LIBCPP_ENABLE_CXX17_REMOVED_RANDOM_SHUFFLE

CFLAGS := \
	-std=c99 \
	$(MBITS) \
	-fPIC \
	-fmessage-length=0 \
	-fnon-call-exceptions \

WOPTIONS := \
	-Wall \
	-Werror \
	-Wno-unused-parameter

LDFLAGS += -static-libstdc++
# We might want to do the following someday, but it makes stacktraces impossible to understand:
# If not compiling with -g (debug), strip everything
#ifeq ($(filter -g,$(OPTIMIZATION_OPTIONS)),)
#LDFLAGS += -Wl,-strip-all
#endif

else
include $(VOBS)/build/make/base.mk
endif
