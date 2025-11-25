include /vobs/lc-comp/cosmos/environment/make/base.mk

CSOURCES := $(wildcard *.c)

CPPSOURCES := $(wildcard *.cpp)

CPPINCS := \
	-I. \
	-I.. \
	-I../.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/testscape \
	-Iinclude \

CPPDEFS := \
	-DUSE_NS \
	-DLINUX_TARGET \

CPPFLAGS += \
	-pthread \
	-fPIC \
	-ffloat-store \
    -fnon-call-exceptions \

WOPTIONS := -Wno-uninitialized

CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
CPOBJECTS := $(CSOURCES:%.c=$(LOCAL_DEST)/dpo/%.o)
CSOBJECTS := $(CSOURCES:%.c=$(LOCAL_DEST)/spo/%.o)


COPY_DEST := $(ARCH_DEST)/include/fftw

COPY_SRC := ../../testscape/AppsLib/MathUtilLib
COPY_SOURCES := $(wildcard $(COPY_SRC)/*.h)
COPY_DEST_FILES := $(COPY_SOURCES:$(COPY_SRC)/%.h=$(COPY_DEST)/%.h)
include /vobs/lc-comp/cosmos/environment/make/copy.mk

#TARGET_DEST := $(COPY_DEST)
COPY_HDR := include/fftw.h
DEST_HDR := $(COPY_DEST)/fftw.h

COBJECTS := \
	$(CPPOBJECTS) \
	$(CPOBJECTS) \
	$(CSOBJECTS) \

TARGET := ltxfftw

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

$(LOCAL_DEST)/dpo/%.o: %.c
	$(MKDIR) -p $(LOCAL_DEST)/dpo
	$(CXX) $(CPPFLAGS) -x c++ -c  $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) $< -o $@

$(LOCAL_DEST)/spo/%.o: %.c
	$(MKDIR) -p $(LOCAL_DEST)/spo
	$(CXX) $(CPPFLAGS) -x c++ -c  $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) -DFFTW_ENABLE_FLOAT $< -o $@

$(LOCAL_DEST)/%.o: %.cpp
	$(MKDIR) -p $(LOCAL_DEST)
	$(PRECXX) $(CXX) $(CPPFLAGS) -c  $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) $< -o $@


postbuild:: $(DEST_HDR)

$(DEST_HDR): $(COPY_HDR)
	$(copy-file)

clean::
	$(RM) -rf $(LOCAL_DEST)/dpo
	$(RM) -rf $(LOCAL_DEST)/spo
	$(RM) -f $(LOCAL_DEST)/*.o

