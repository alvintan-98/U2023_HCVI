include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST_FILES := \
	$(ARCH_DEST)/bin/ltx_make \
	$(ARCH_DEST)/include/ccxx4_compat.hxx \
	$(ARCH_DEST)/include/DS_select.h \
	$(ARCH_DEST)/include/ev_error.hxx \
	$(ARCH_DEST)/include/ev_ns.hxx \
	$(ARCH_DEST)/include/evx_include/tester_resource.h \
	$(ARCH_DEST)/include/evxa/alarms_def.hxx \
	$(ARCH_DEST)/include/evxa/CommandNotification.hxx \
	$(ARCH_DEST)/include/evxa/EVX_Streams.hxx \
	$(ARCH_DEST)/include/evxa/EVX_Types.hxx \
	$(ARCH_DEST)/include/evxa/EVXA.hxx \
	$(ARCH_DEST)/include/evxa/evxa_error_support.h \
	$(ARCH_DEST)/include/evxa/EVXA_Structs.hxx \
	$(ARCH_DEST)/include/evxa/EvxioErrorClientTypes.hxx \
	$(ARCH_DEST)/include/evxa/EvxioStreamsClient.hxx \
	$(ARCH_DEST)/include/evxa/ProgramControl.hxx \
	$(ARCH_DEST)/include/evxa/StateNotification.hxx \
	$(ARCH_DEST)/include/evxa/tcStatus.hxx \
	$(ARCH_DEST)/include/evxa/TesterConnection.hxx \
	$(ARCH_DEST)/include/evxa/TestheadConnection.hxx \
	$(ARCH_DEST)/include/ExprEnums.1 \
	$(ARCH_DEST)/include/ExprEnums.2 \
	$(ARCH_DEST)/include/ExprEnums.3 \
	$(ARCH_DEST)/include/ExprEnums.4 \
	$(ARCH_DEST)/include/include/ap_global_defs.h \
	$(ARCH_DEST)/include/include/dlist.h \
	$(ARCH_DEST)/include/include/dlist_cl.h \
	$(ARCH_DEST)/include/include/dlog_const.h \
	$(ARCH_DEST)/include/include/dlog_filter.h \
	$(ARCH_DEST)/include/include/dp.h \
	$(ARCH_DEST)/include/include/dsp_msg.h \
	$(ARCH_DEST)/include/include/evxio.hxx \
	$(ARCH_DEST)/include/include/f_strm.hxx \
	$(ARCH_DEST)/include/include/head_util.h \
	$(ARCH_DEST)/include/include/ipc.hxx \
	$(ARCH_DEST)/include/include/ipc_msg.hxx \
	$(ARCH_DEST)/include/include/list.hxx \
	$(ARCH_DEST)/include/include/ltx_lib.h \
	$(ARCH_DEST)/include/include/ltx_services.h \
	$(ARCH_DEST)/include/include/ltx_std.h \
	$(ARCH_DEST)/include/include/ltxprint.hxx \
	$(ARCH_DEST)/include/include/sock_ipc.hxx \
	$(ARCH_DEST)/include/include/status.h \
	$(ARCH_DEST)/include/include/strm.hxx \
	$(ARCH_DEST)/include/include/sts.hxx \
	$(ARCH_DEST)/include/mtplib/error_msg_support.h \
	$(ARCH_DEST)/include/mtplib/ev_iostream.hxx \
	$(ARCH_DEST)/include/mtplib/ev_system.hxx \
	$(ARCH_DEST)/include/mtplib/ev_type.h \
	$(ARCH_DEST)/include/mtplib/evx_flow_entry_point.h \
	$(ARCH_DEST)/include/mtplib/evx_typedefs.hxx \
	$(ARCH_DEST)/include/mtplib/evxio_types.h \
	$(ARCH_DEST)/include/mtplib/mtp_boolean.h \
	$(ARCH_DEST)/include/mtplib/mtp_endian.hxx \
	$(ARCH_DEST)/include/mtplib/system_reset_flags.h \
	$(ARCH_DEST)/include/select_statements.h \
	$(ARCH_DEST)/include/select_statements_Stage1.h \
	$(ARCH_DEST)/include/select_statements_Stage2.h \
	$(ARCH_DEST)/include/select_statements_Stage3.h \
	$(ARCH_DEST)/include/Severity.hxx \
	$(ARCH_DEST)/include/target_name.h \
	$(ARCH_DEST)/include/tr_typedefs.h \
	$(ARCH_DEST)/include/UTLErrorHandlerEnum.hxx \
	

# This version of EXPAT 1.95 causes conflict warnings with 
# expat 2.0 provided by system. The changes are not too serious,
# so here is an attempt to use system lib only 
ifeq "$(MBITS)" "-m32"
COPY_DEST_FILES += $(ARCH_DEST)/lib/libexpat.so
endif

REL_DEST := /vobs/release/$(ARCH_NAME)

# Rules.

prebuild:: $(COPY_DEST_FILES)

$(ARCH_DEST)/%:	$(REL_DEST)/%
	$(copy-file)

$(REL_DEST)/bin/%: /vobs/src/LicenseMgr/i686/%
	$(copy-file)

$(REL_DEST)/bin/%: /vobs/ltx_libs/bld_tools/%
	$(copy-file)

$(REL_DEST)/bin/%: /vobs/src/ev_make/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/ltx_drivers/ltxgpib/include/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/ltx_libs/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/ltx_sys/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/ltx_mtp/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/ltx_ui/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/src/include/%
	$(copy-file)

$(REL_DEST)/include/%: /vobs/objects/include/%
	$(copy-file)

ifeq "$(MBITS)" "-m32"
$(REL_DEST)/lib/%: $(EXPAT_DIR)/lib/%
	$(copy-file)
endif

clean::
	$(RM) -rf $(COPY_DEST_FILES)

include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
