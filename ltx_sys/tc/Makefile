include  /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
		apdisp.cxx \
		dsp_io_drvr.cxx \
		ev_sockets.cxx \
		evtc_comm.cxx \
		io_mgr.cxx \
		load_tp.cxx \
		ph_comm_lib.cxx \
		sun_fp_faults.cxx \
		sun_rtc.cxx \
		sun_timer_lib.cxx \
		tc_apk.cxx \
		tc_businit.cxx \
		tc_call_clib_globals.cxx \
		tc_cmd_disp.cxx \
		tc_cmd_lib.cxx \
		tc_crate_data.cxx \
		tc_debuglib.cxx \
		tc_delay.cxx \
		tc_global_tm_lib.cxx \
		tc_inventory_iudb.cxx \
		tc_init.cxx \
		tc_interrupts.cxx \
		tc_intp.cxx \
		tc_lib.cxx \
		tc_loaders.cxx \
		tc_main.cxx \
		tc_msg.cxx \
		tc_ph_lib.cxx \
		tc_pinmap.cxx \
		tc_rdd.cxx \
		tc_resources.cxx \
		tc_runtimes.cxx \
		tc_setdbg.cxx \
		tc_sts.cxx \
		tc_sts_txt.cxx \
		tc_suntc_ebus_ck.cxx \
		tc_tmethod.cxx \
		tc_vct_rd.cxx \
		tcos_lib.cxx \
		tm_dma.cxx \
		tm_data.cxx \
		tm_interrupts.cxx \
		tm_setup.cxx \
		tm_setup_cmds.cxx \
		ps.cxx \
		tc_fixrrt.cxx \
		tc_tm_alarms.cxx \
		crate_utils.cxx \
		dpro4_utils.cxx \
		glb_util.cxx \
		iu_utils.cxx \
		mtp_utils.cxx \
		pr_libs.cxx \
		tm_support.cxx \

CPPDEFS := \
        -DLINUX_TARGET \

CPPFLAGS += \
        -pthread \
        -fno-builtin \
        -fmessage-length=0 \
        -fnon-call-exceptions \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/bifs \
	-I/vobs/ima/system/src/SubflowSync \
	-I/vobs/release/include \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/{cosmos,core} \
	-isystem $(BOOST_DIR)/include \

LIBS := -lhss \
	-lstgcore_comm_utils \

TARGET := tc

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk

