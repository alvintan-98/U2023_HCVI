include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	lzp.cpp   \
	blkHashTable.cpp \
	crc.cpp \
	memDiag.cpp \
	lzss.cpp  \
	ltxzip_obj.cpp  \
	newString.cpp \

CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)

CPPDEFS := \
	-DLINUX  \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION    \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DFORCE  \
	-DUNIFIED_BUILD \
	-DSTAND_ALONE \
	-DSA_PAT_COMPILE \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs \
	-I/usr/X11R6/include \

WOPTIONS := -Wno-maybe-uninitialized

LZP := lzp

PFILES := \
	diagAFive.p \
	diagFiveA.p \
	diagNotPrime13.p \
	diagDecrement.p \
	diagIncrement.p  \
	diagPrime13.p \

PCXXFILES := $(PFILES:%.p=%.cxx)

prebuild:: $(PCXXFILES)

$(LOCAL_DEST)/%.o: %.cpp
	$(MKDIR) -p $(LOCAL_DEST)
	$(RM) -f $@
	$(PRECXX) $(CXX) $(CPPFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -o $@ -c $<

$(LZP): $(CPPOBJECTS)
	$(RM) -f $@
	$(LD) $(LDFLAGS) -o $@ $^ -Bstatic -Bdynamic -ldl

%.hxx:
%.cxx: %.p $(LZP)
	$(RM) -f $@
	$(LZP) -z -m $<

clean::
	$(RM) -f $(CPPOBJECTS)
	$(RM) -f $(LZP)
	$(RM) -f $(PCXXFILES)

