#if !defined (EVC_ENUMTYPES_HXX)
#define EVC_ENUMTYPES_HXX

/*************************************************************************
                   Copyright (c) 2006 LTX Corporation
                            ALL RIGHTS RESERVED
                   Printed in the United States of America

This software is protected by the copyright law as an unpublished work.

This software is proprietary, trade secrets and confidential information
of LTX Corporation and may be disclosed and used only as authorized in a
license agreement authorizing and controlling such use and disclosure.

                        RESTRICTED RIGHTS LEGEND

Use, duplication or disclosure by the U.S. Government is subject to
restrictions as set forth in subparagraph (c) (1) (ii) of the Rights in
Technical Data and Computer Software clause at DFARS 252.227-7013 or
subparagraphs (c) (1) and (2) of the Commercial Computer
Software--Restricted Rights clause at 48 CFR 52.227-19 as applicable.

                     LTX Corporation,
                     LTX Park@University Avenue
                     Westwood, Massachusetts 02090-2306


   File:     evc_EnumTypes.hxx
		     
   Author:   Brian Paulson
   
   Created:  May 16, 2006

*************************************************************************/


enum EVc_severity
{
    evc_Severity_advisory,     /* display without ack */
    evc_Severity_continue,     /* wait continue is pushed */
    evc_Severity_error,        /* wait continue is pushed */
    evc_Severity_severe,       /* wait reset/continue is pushed */
    evc_Severity_xsevere,      /* wait reset is pushed */
    evc_Severity_fatal,        /* wait ack is pushed */
    evc_Severity_silent_fatal, /* Silently exit the process without showing */
    evc_Severity_forced_fatal, /* if used in errorTool, wait ack is pushed */
    evc_Severity_last
};

enum EVc_message_destination
{
    evc_Dest_ErrorTool,
    evc_Dest_DataViewer,
    evc_Dest_stdout,
    evc_Dest_stderr,
    evc_Dest_last
};

enum EVc_exec_stage {
    evc_Exec_valid,
    evc_Exec_param_check,
    evc_Exec_rt_param_check,
    evc_Exec_execute,
    evc_End_exec_stage
};

enum EVc_status {
    evc_Stat_success,
    evc_Stat_error,
    evc_Stat_null_return,
    evc_Stat_invalid_object,
    evc_Stat_bad_type,
    evc_Stat_bad_value,
    evc_Stat_search_no_transition_fail,
    evc_Stat_search_no_transition_pass,
    evc_Stat_search_no_fail_to_pass_transition,
    evc_Stat_search_no_pass_to_fail_transition,
    evc_Stat_search_multi_trip,
    evc_Stat_search_bad_data,
    evc_Stat_search_not_at_test,
    evc_Stat_search_no_mcl_cells,
    evc_Stat_search_no_axis_defined,
    evc_Stat_search_bad_search_method,
    evc_Stat_search_out_of_axis_range,
    evc_Stat_search_user_abort,
    evc_Stat_search_no_last_test,
    evc_End_status
};

enum EVc_mf_type {
    evc_MF_none           = 0x0,
    evc_MF_no_return      = 0x1,
    evc_MF_null_return    = 0x2,
    evc_MF_tm_rslt        = 0x4,
    evc_MF_volt           = 0x8,
    evc_MF_ampere         = 0x10,
    evc_MF_ohm            = 0x20,
    evc_MF_second         = 0x40,
    evc_MF_farad          = 0x80,
    evc_MF_henry          = 0x100,
    evc_MF_hertz          = 0x200,
    evc_MF_watt           = 0x400,
    evc_MF_joule          = 0x800,
    evc_MF_coulomb        = 0x1000,
    evc_MF_percent        = 0x2000,
    evc_MF_ppm            = 0x4000,
    evc_MF_scalar         = 0x8000,
    evc_MF_boolean        = 0x10000,
    evc_MF_angular        = 0x20000,
    evc_MF_temperature    = 0x40000,
    evc_MF_length         = 0x80000,
    evc_MF_dB             = 0x100000,
    evc_MF_dBV            = 0x200000,
    evc_MF_dBm            = 0x400000,
    evc_MF_dB_ref_unknown = 0x800000,
    evc_MF_ratio          = 0x1000000,
    evc_MF_bits           = 0x2000000,
    evc_MF_string         = 0x4000000,
    evc_MF_unknown        = 0x80000000,
    evc_MF_any            = 0xFFFFFFFF
};

#endif  // EVC_ENUMTYPES_HXX
