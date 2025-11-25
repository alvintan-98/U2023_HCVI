include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET_DIRS := $(TARGET_BASE)/common/help/cex/ $(ARCH_DEST)/cmd/ $(ARCH_DEST)/service/cmd/ $(ARCH_DEST)/install/
HELP_LINK := $(ARCH_DEST)/help

prebuild :: $(TARGET_DIRS) $(HELP_LINK)

$(HELP_LINK):
	(cd $(ARCH_DEST) ;\
	 $(RM) -f help ;\
	 $(LN) -s ../common/help help)

%/:
	$(MKDIR) -p $@

CEXCMDS := \
    add_stream \
    cex_help \
    cex_version \
    clear_memories \
    close_output \
    cmdf \
    del_stream \
    dlog_to_file \
    dlog_to_printer \
    evx_dfilter \
    evx_dlog_failcount \
    evx_dlog_after_failcount \
    evx_dlog_before_failcount \
    evx_dlog_clear_methods \
    evx_dlog_file_destination \
    evx_dlog_file_freq \
    evx_dlog_methods \
    evx_dlog_sample_rate \
    evx_dlog_testID \
    evx_summary \
	execute_flow \
    get_exp \
    get_head \
    get_lot_info \
    get_lot_retest \
    get_name \
    get_nic_ltxhome \
    get_skip_pattern_load \
    get_stream \
    get_tester_type \
    get_username \
    head_powered \
    list \
    list_active_objects \
    list_boards \
    list_clients \
    list_extintf_objects \
    list_flows \
    list_maps \
    list_wafers \
    load \
    ltxenv \
    nic_build_version \
    output_to_file \
    output_to_printer \
    overlay \
    override \
    power_hdwr \
    printer \
    process_status \
    processes_hung \
    program_loaded \
    program_load_done \
    program_state \
    reset_program \
    reset_tester \
    restart \
    save \
    save_as \
    send_cmd \
    set_active_object \
    set_extintf_object \
    set_exp \
    set_expr \
    set_lot_info \
    set_lot_retest \
    set_start_of_lot \
    set_end_of_lot \
    set_start_of_wafer \
    set_end_of_wafer \
    set_skip_pattern_load \
    set_stream \
    start \
    start_profiler \
    enable_profiler \
    disable_profiler \
    status \
    stored_state \
    tester_health_dump \
    tester_state \
    timeout \
    total_crashes \
    trace \
    unload \
    user_info\
#

HELP_FILES = \
    addstream.hlp \
    cex_version.hlp \
    clearmemories.hlp \
    closeoutput.hlp \
    cmdf.hlp \
    delstream.hlp \
    dlogtofile.hlp \
    dlogtoprinter.hlp \
    evxdfilter.hlp \
    evxdlogafc.hlp \
    evxdlogbfc.hlp \
    evxdlogfc.hlp \
    evxdlogclrmethods.hlp \
    evxdlogfiledest.hlp \
    evxdlogfilefreq.hlp \
    evxdlogmethods.hlp \
    evxdlogtestid.hlp \
    evxdlogtype.hlp \
    evxdlogsamplerate.hlp \
    evxsummary.hlp \
    get_username.hlp \
    get_tester_type.hlp \
    getexp.hlp \
    gethead.hlp \
    get_lot_info.hlp \
    get_lot_retest.hlp \
    getname.hlp \
    getnicltxhome.hlp \
    getskippatternload.hlp \
    getstream.hlp \
    headpowered.hlp \
    list.hlp \
    listactiveobjects.hlp \
    listbinmaps.hlp \
    listboards.hlp \
    listclients.hlp \
    listextintfobjects.hlp \
    listflows.hlp \
    listwafers.hlp \
    load.hlp \
    ltxenv.hlp \
    msg_info.hlp \
    nic_build_version.hlp \
    nic_kill.hlp \
    nic_restart.hlp \
    outputtofile.hlp \
    outputtoprinter.hlp \
    overlay.hlp \
    override.hlp \
	pluginlist.hlp \
    powerhdwr.hlp \
    printer.hlp \
    proc_info.hlp \
	process_status.hlp \
	processes_hung.hlp \
    programloaded.hlp \
    programloaddone.hlp \
	program_state.hlp \
    qamode.hlp \
    qaretestcount.hlp \
	tester_state.hlp \
    resetprogram.hlp \
    resettester.hlp \
    restart.hlp \
    save.hlp \
    saveas.hlp \
    send_cmd.hlp \
    setactiveobject.hlp \
    setextintfobject.hlp \
    setexp.hlp \
    set_expr.hlp \
    set_lot_info.hlp \
    set_lot_retest.hlp \
    set_start_of_lot.hlp \
    set_end_of_lot.hlp \
    set_start_of_wafer.hlp \
    set_end_of_wafer.hlp \
    setskippatternload.hlp \
    setstream.hlp \
    sampling.hlp \
    skipping.hlp \
    start.hlp \
    start_profiler.hlp \
    enable_profiler.hlp \
    disable_profiler.hlp \
    status.hlp \
    stop_session.hlp \
    stored_state.hlp \
    sys_p.hlp \
    tester_health_dump.hlp \
    timeout.hlp \
	total_crashes.hlp \
    trace.hlp \
    unload.hlp \
    unlock.hlp \
    userinfo.hlp \
    user_p.hlp \
#

INTERNALCMDS :=\
    msg_info\
    proc_info\
    sys_p\
    user_p\
#

HELP_TARGETS := $(addprefix $(TARGET_BASE)/common/help/cex/,$(HELP_FILES))
CEXCMDS_TARGETS	:= $(addprefix $(ARCH_DEST)/cmd/,$(CEXCMDS))
INTERNALCMDS_TARGETS:=$(addprefix $(ARCH_DEST)/service/cmd/,$(INTERNALCMDS)) 

postbuild :: $(ARCH_DEST)/com/cexunix $(HELP_TARGETS) $(CEXCMDS_TARGETS) \
			  $(INTERNALCMDS_TARGETS)

$(ARCH_DEST)/com/cexunix : cexunix
	$(copy-file)

$(TARGET_BASE)/common/help/cex/% : help/%
	$(copy-file)

$(CEXCMDS_TARGETS) : $(ARCH_DEST)/com/cexunix
	(cd $(@D); \
	 $(RM) -f $@; \
	 $(LN) -s ../com/cexunix $@; \
	)

$(INTERNALCMDS_TARGETS) : $(ARCH_DEST)/com/cexunix
	(cd $(@D); \
	 $(RM) -f $@; \
	 $(LN) -s ../../com/cexunix $@; \
	)
