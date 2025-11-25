include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := ltx_util
AR_TARGET := ltx_util

# UNUSED_CADENCE
#GENERATED_CPP := bif_text.blt.cpp iu_name_list.blt.cpp op_text.blt.cpp tm_names.blt.cpp unit_tab.blt.cpp cmd_text.blt.cpp status_msg.blt.cpp status_text.blt.cpp
GENERATED_CPP := iu_name_list.blt.cpp tm_names.blt.cpp unit_tab.blt.cpp cmd_text.blt.cpp status_msg.blt.cpp status_text.blt.cpp

CPPSOURCES := $(wildcard *.cpp) $(GENERATED_CPP)

CPPDEFS := -DLINUX_TARGET

CPPINCS := \
	-I/usr/include/tirpc \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/cosmos \

LIBS += -lCosmLib -lnsl

WOPTIONS := -Wno-unknown-pragmas -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

#------------------------------------------------------------------------------

GENERATED_H := \
	include/ap_sts.blt.h \
	include/aws_sts.blt.h \
	include/cbits_sts.blt.h \
	include/dps_sts.blt.h \
	include/ppc603_sts.blt.h \
	include/pps_sts.blt.h \
	include/rfmp_quad_port_sts.blt.h \
	include/rfmp_sts.blt.h \
	include/rfp_sts.blt.h \
	include/sms_dist_sts.blt.h \
	include/sms_sts.blt.h \
	include/tm_tbox_sts.blt.h \

prebuild::	$(GENERATED_H) $(GENERATED_CPP) include/tm_tbox_sts.blt.h

# In CMD_TEXT, the same prefix can appear more than once.
# For example: TC_ appears 3 times.

CMD_TEXT := \
    include/cmds.h CMD_ \
    include/cmds.h EVX_ \
    include/cmds.h MTP_ \
    include/cmds.h EV_EXEC_ \
    include/dlog_cmds.h DLOG_ \
    include/dlist_cmds.h DLIST_ include/dsp_cmds.h DSP_ \
    include/io_cmds.h IO_ \
    include/pif_cmds.h PIF_ \
    include/tc_cmds.h TC_ include/tcif_cmds.h TC_ \
    include/tcif_cmds.h TCIF_ include/tcif_cmds.h INVENTORY_ \
    include/sim_cmds.h SIM_ include/ste_cmds.h TC_

# In STS_TEXT, the same prefix can appear ONLY once.
# If a prefix appears more than once, "status_text.blt.cpp" will contain
# error and will not compile.
#    include/tcif_sts.h TC \ //removed tcif
STS_TEXT = \
    include/status.h STS_     include/tm_alarm.h DONTMATCH_ \
    include/cmd_sts.h CMD_    include/admin_sts.h ADMIN_ \
    include/ap_sts.blt.h AP_  include/dlog_sts.h DLOG_ \
    include/dps_sts.blt.h DPS_ \
    include/dsp_sts.h DSP_    include/ee_sts.h EE_ \
    include/exc_sts.h EXC_ \
    include/glb_sts.h GLB_    include/ppc603_sts.blt.h PPC603_\
    include/gpib_sts.h GPIB_  include/laser_sts.h LASER_ \
    include/intp_sts.h INTP_  include/io_sts.h IO_ \
    include/math_sts.h MATH_ \
    include/ph_sts.h PH_ \
    include/pif_sts.h PIF_ \
    include/pm_sts.h PM_ \
    include/pps_sts.blt.h PPS_ \
    include/sim_sts.h SIM_ \
    include/tc_sts.h TC_ \
    include/tc_sts.h EVX_ \
    include/tm_sts.h TM_ \
    include/trp_sts.h TRP_ \
    include/vp_sts.h VP_ \
    include/cbits_sts.blt.h CBITS_ \
    include/sms_sts.blt.h SMS_ \
    include/sms_dist_sts.blt.h SMS_DIST_ \
    include/sync_sts.h SYNC_  include/thm_sts.h THM_ \
    include/cex_sts.h CEX_    include/ste_sts.h STE_ \
    include/aws_sts.blt.h AWS_ \
    include/inventory_sts.h INVENTORY_ \
    include/directed_cal_sts.h DIR_CAL_ \
    include/rfp_sts.blt.h RFP_ \
    include/rfmp_sts.blt.h RFMP_ \
    include/rfmp_quad_port_sts.blt.h RFMP_QUAD_PORT_ \
    include/ta_sts.h ARCHIVE_ \
    include/mclk_sts.h MCLK_ \
    include/awav_sts.h AWAV_

# UNUSED_CADENCE
#bif_text.blt.cpp: make_blt_util.ksh /vobs/ltx_libs/bld_tools/bld_tok_tab.Linux
#	./$< $@

cmd_text.blt.cpp: make_blt_util.ksh
	./$< $@ $(CMD_TEXT)

status_msg.blt.cpp: make_blt_util.ksh include/ap_sts.blt.h
	./$< $@ $(STS_TEXT)

status_text.blt.cpp: make_blt_util.ksh $(GENERATED_H)
	./$< $@ $(STS_TEXT)

# UNUSED_CADENCE
#op_text.blt.cpp iu_name_list.blt.cpp tm_names.blt.cpp unit_tab.blt.cpp: make_blt_util.ksh
iu_name_list.blt.cpp tm_names.blt.cpp unit_tab.blt.cpp: make_blt_util.ksh /vobs/ltx_libs/bld_tools/bld_tok_tab.Linux
	./$< $@

# Everything below should be built in /vobs/ltx_libs//vobs/ltx_libs/bld_tools ??
# Certainly /vobs/ltx_libs/bld_tools/bld_tok_tab.Linux

include/ap_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< AP

include/aws_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< AWS

include/cbits_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< CBITS

include/dps_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< DPS

include/ppc603_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< PPC603

include/pps_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< PPS

include/sms_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< SMS

include/sms_dist_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< SMS_DIST

include/rfmp_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< RFMP

include/rfmp_quad_port_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< RFMP_QUAD_PORT

include/rfp_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< RFP

include/tm_tbox_sts.blt.h: /vobs/ltx_libs/bld_tools/create_status_file
	$< TM

/vobs/ltx_libs/bld_tools/bld_tok_tab.Linux:	/vobs/ltx_libs/bld_tools/bld_tok_tab.o
/vobs/ltx_libs/bld_tools/bld_tok_tab.Linux:	/vobs/ltx_libs/bld_tools/bld_tok_tab.o
	$(LD) $^ -o $@

/vobs/ltx_libs/bld_tools/bld_tok_tab.o:	/vobs/ltx_libs/bld_tools/bld_tok_tab.c
	$(CC) -ffloat-store  -DLINUX_TARGET -fno-builtin -I. -I.. -I/vobs/ltx_mtp -I/vobs/ltx_drivers -I/vobs/ltx_sys -I/vobs/ltx_libs -I/vobs/ltx_ui -I/vobs/src/include -I/usr/X11R6/include  -Wall -Wextra -Werror -Wimplicit -Wpointer-arith -Wconversion -Winline -fmessage-length=0 -Wwrite-strings -c $< -o $@

clean::
	$(RM) -rf $(GENERATED_CPP) $(GENERATED_H) /vobs/ltx_libs/bld_tools/bld_tok_tab.Linux /vobs/ltx_libs/bld_tools/bld_tok_tab.o

