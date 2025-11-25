include /vobs/lc-comp/cosmos/environment/make/base.mk

CSOURCES := \
fcr_1.c     fcr_4.c     fhb_4.c     fhf_5.c     frc_15.c    rconfig.c \
fcr_10.c    fcr_5.c     fhb_5.c     fhf_6.c     frc_16.c    rexec.c \
fcr_11.c    fcr_6.c     fhb_6.c     fhf_7.c     frc_2.c     rexec2.c \
fcr_12.c    fcr_64.c    fhb_7.c     fhf_8.c     frc_3.c     rfftwf77.c \
fcr_128.c   fcr_7.c     fhb_8.c     fhf_9.c     frc_32.c    rfftwnd.c \
fcr_13.c    fcr_8.c     fhb_9.c     frc_1.c     frc_4.c     rgeneric.c \
fcr_14.c    fcr_9.c     fhf_10.c    frc_10.c    frc_5.c     rplanner.c \
fcr_15.c    fhb_10.c    fhf_16.c    frc_11.c    frc_6.c \
fcr_16.c    fhb_16.c    fhf_2.c     frc_12.c    frc_64.c \
fcr_2.c     fhb_2.c     fhf_3.c     frc_128.c   frc_7.c \
fcr_3.c     fhb_3.c     fhf_32.c    frc_13.c    frc_8.c \
fcr_32.c    fhb_32.c    fhf_4.c     frc_14.c    frc_9.c \
rfftw_mgr.c \

CPPINCS := \
	-I. \
	-I.. \
	-I../.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-Iinclude \
	-I../fftw \

CPPDEFS := \
	-DUSE_NS \
	-DLINUX_TARGET \

CPPFLAGS += \
	-pthread \
	-ffloat-store \
	-fPIC \
    -fnon-call-exceptions \

CPOBJECTS := $(CSOURCES:%.c=$(LOCAL_DEST)/dpo/%.o)
CSOBJECTS := $(CSOURCES:%.c=$(LOCAL_DEST)/spo/%.o)

COBJECTS := \
	$(CPOBJECTS) \
	$(CSOBJECTS) \


TARGET := ltxrfftw

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

$(LOCAL_DEST)/dpo/%.o: %.c
	$(MKDIR) -p $(LOCAL_DEST)/dpo
	$(CXX) $(CPPFLAGS) -x c++ -c  $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $< -o $@



$(LOCAL_DEST)/spo/%.o: %.c
	$(MKDIR) -p $(LOCAL_DEST)/spo
	$(CXX) $(CPPFLAGS) -x c++ -c  $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -DFFTW_ENABLE_FLOAT $< -o $@


clean::
	$(RM) -rf $(LOCAL_DEST)/dpo
	$(RM) -rf $(LOCAL_DEST)/spo
	$(RM) -f $(RELEASE_LIB_DEST)/libltxrfftw.* 
