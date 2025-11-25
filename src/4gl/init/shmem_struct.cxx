/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: shmem_struct.cxx

	Created: Don Organ

	Purpose: Member functions for shmem_struct.

 ***************************************************************************/
#include <cinttypes> //32_to_64_porting
#if !defined(LINUX)
#include <crypt.h>
#endif

#include <pwd.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#define NEED_SHMEM_STRUCT_SCCS
#include <EV_Buf.hxx>
#include <string.h>
#include <signal.h>
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)
#include <ShmptrArray.hxx>
#include "rtm.hxx"
#endif
#if !defined(LINUX)
#include <sys/systeminfo.h>
#endif

#include <mtplib/tcid.hxx>

using namespace std;
#define EVs_AUTH_ACCNT		"evAccess"

/*-------------------------------------------
	GetHostName()
  -------------------------------------------*/
static char *
GetHostName ()
{
    static char host_name[HOSTLEN];
#if !defined(LINUX)
    sysinfo(SI_HOSTNAME, host_name, sizeof (host_name));
#else
    gethostname (host_name, sizeof (host_name));
#endif
    return host_name;
};


#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)
/*-------------------------------------------
	Name(evC_config_states)
  -------------------------------------------*/
const char *
Name (evC_config_states value)
{
    switch (value) {
	case EVc_NO_CHANGE:
	return "EVc_NO_CHANGE";
    case EVc_CT_CHANGE:
	return "EVc_CT_CHANGE";
    case EVc_CM_CHANGE:
	return "EVc_CT_CHANGE";
    case EVc_PH_CHANGE:
	return "EVc_PH_CHANGE";
    }				       /* switch */
    return "Unknown evC_config_states value";	/* put here rather than a default in the switch
						   statement so the compiler won't complain about
						   "maybe no return value" */
};				       /* Name() */


/*-------------------------------------------
	evu_UserMode(evu_UserMode)
  -------------------------------------------*/
const char *
Name (evu_UserMode user_mode)
{
    if (user_mode == evu_NormalMode)
	return "NormalMode";

    char buffer[300];
    buffer[0] = '\0';

    if (user_mode == evu_NormalMode)
	strcat (buffer, "NormalMode");
    else if (user_mode & evu_Operator)
	strcat (buffer, "Operator ");
    if (user_mode & evu_DeviceEngr)
	strcat (buffer, "DeviceEngr ");
    if (user_mode & evu_TestEngr)
	strcat (buffer, "TestEngr ");
    if (user_mode & evu_Maintenance)
	strcat (buffer, "Maintenance ");
    if (user_mode & evu_FieldEngr)
	strcat (buffer, "FieldEngr ");
    if (user_mode & evu_AppsEngr)
	strcat (buffer, "AppsEngr ");
    if (user_mode & evu_EnvisionDeveloper)
	strcat (buffer, "EnvisionDeveloper ");
    if (buffer[0] == '\0')
	sprintf (buffer, "UnknownMode(%08x)", user_mode);
    return EV_Buffer::Submit (buffer);
};				       /* Name(evu_UserMode) */

/*-------------------------------------------
	shmem_struct::InitializeUserMode()
  -------------------------------------------*/
void
 shmem_struct::
InitializeUserMode ()
{
    UserMode = evu_NormalMode;
};				       /* shmem_struct::InitializeUserMode */


/*-------------------------------------------
	shmem_struct::GetUserMode()
  -------------------------------------------*/
evu_UserMode
shmem_struct::
GetUserMode ()
const
{
    return UserMode;
};				       /* shmem_struct::GetUserMode */

/*-------------------------------------------
	Indent()
  -------------------------------------------*/
inline const char *
Indent (int indent)
{
    return EV_NS( ev_Indent (indent) );
};				       /* Indent() */

/*-------------------------------------------
	shmem_struct::DumpEnable()
  -------------------------------------------*/
inline boolean
DumpEnable (FILE * fout, const char *selector, const char *section, const char *description)
{
    return ev_DumpEnable (fout, selector, section, description);
};				       /* DumpEnable() */

/*-------------------------------------------
	shmem_struct::DebugDump()
  -------------------------------------------*/
void
 shmem_struct::
DebugDump (FILE * fout, unsigned int indent, const char *section)
const
{
    fprintf (fout, "%sshmem_struct::DebugDump. sizeof(shmem_struct)=%zd\n", EV_NS(Indent (indent)), sizeof (*this));

    if (DumpEnable (fout, section, "misc", "Miscellaneous data fields")) {
	fprintf (fout, "%stcid=%d\n", EV_NS(Indent (indent)), tcid);
        fprintf (fout, "%stester_tcid=%d\n", EV_NS(Indent (indent)), tester_tcid);
	fprintf (fout, "%sbasekey=%d\n", EV_NS(Indent (indent)), basekey);
	fprintf (fout, "%sstruct_size=%d\n", EV_NS(Indent (indent)), struct_size);
	fprintf (fout, "%ssccs_string=%s\n", EV_NS(Indent (indent)), EV_NS(sccs_string));
	fprintf (fout, "%sbuild_string=%s\n", EV_NS(Indent (indent)), EV_NS(build_string));
	fprintf (fout, "%sdefeat_brkpt_pause=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (defeat_brkpt_pause)));
	fprintf (fout, "%shwp_to_hw=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (hwp_to_hw)));
	fprintf (fout, "%shwp_to_ss=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (hwp_to_ss)));
	fprintf (fout, "%shwp_to_verilog=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (hwp_to_verilog)));
	fprintf (fout, "%shwp_to_develop=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (hwp_to_develop)));
	fprintf (fout, "%shwp_to_reg_sim=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (hwp_to_reg_sim)));


	fprintf (fout, "%sPinGroupDataTransactionCount=%d\n", EV_NS(Indent (indent)), PinGroupDataTransactionCount);
	int ii = 0;
	for (ii = 0; ii < TOTAL_MSG_INT; ii++)
	    fprintf (fout, "%smsgque_key_map[%2d]=%d\n", EV_NS(Indent (indent)), ii, msgque_key_map[ii]);
	fprintf (fout, "%stshost=%s\n", EV_NS(Indent (indent)), EV_NS(tshost));
	fprintf (fout, "%suser=%s\n", EV_NS(Indent (indent)), EV_NS(user));
	fprintf (fout, "%smode=%d\n", EV_NS(Indent (indent)), mode);
	fprintf (fout, "%susage=%d\n", EV_NS(Indent (indent)), usage);
	fprintf (fout, "%stpa_hw_sem_key=%d\n", EV_NS(Indent (indent)), tpa_hw_sem_key);
        fprintf (fout, "%stpa_sim_sem_key=%d\n", EV_NS(Indent (indent)), tpa_sim_sem_key);
        fprintf (fout, "%stcif_sem_key=%d\n", EV_NS(Indent (indent)), tcif_sem_key);
	fprintf (fout, "%sgrouptype=%s\n", EV_NS(Indent (indent)), EV_NS(grouptype));
	fprintf (fout, "%sphname=%s\n", EV_NS(Indent (indent)), EV_NS(phname));
        fprintf (fout, "%stester_name=%s\n", EV_NS(Indent (indent)), EV_NS(tester_name));
        fprintf (fout, "%senvif_filename=%s\n", EV_NS(Indent (indent)), EV_NS(envif_filename));
	fprintf (fout, "%sdsp=%s\n", EV_NS(Indent (indent)), EV_NS(dsp));
	fprintf (fout, "%serr_level=%d\n", EV_NS(Indent (indent)), err_level);
	fprintf (fout, "%ssimtpa_semid=%d\n", EV_NS(Indent (indent)), simtpa_semid);
	fprintf (fout, "%stcif_semid=%d\n", EV_NS(Indent (indent)), tcif_semid);
	fprintf (fout, "%sCF_next_handle=%d\n", EV_NS(Indent (indent)), CF_next_handle);
	fprintf (fout, "%sexecute_mode=%d\n", EV_NS(Indent (indent)), execute_mode);
	fprintf (fout, "%sPidFileName=%s\n", EV_NS(Indent (indent)), EV_NS(PidFileName));
	fprintf (fout, "%sexec_out_state=%d\n", EV_NS(Indent (indent)), exec_out_state);
	fprintf (fout, "%sconn_wid=%d\n", EV_NS(Indent (indent)), conn_wid);//32_to_64 porting
	fprintf (fout, "%slicense=%d\n", EV_NS(Indent (indent)), license);
	fprintf (fout, "%swnid_array=%s\n", EV_NS(Indent (indent)), EV_NS(wnid_array.to_cmd_line ()));
	fprintf (fout, "%smaxid=%d\n", EV_NS(Indent (indent)), maxid);

	for (ii = 0; ii < EVg_CHANGE_MAX; ii++)
	    fprintf (fout, "%schange_keys[%d]=%s\n", EV_NS(Indent (indent)), ii, EV_NS(BooleanName (change_keys[ii])));
	fprintf (fout, "%sparameter_checking=%d\n", EV_NS(Indent (indent)), parameter_checking);
	fprintf (fout, "%sreset_flag=%d\n", EV_NS(Indent (indent)), reset_flag);
        fprintf (fout, "%srun_mode_flag=%d\n", EV_NS(Indent (indent)), run_mode_flag);
        fprintf (fout, "%sload_mode_flag=%d\n", EV_NS(Indent (indent)), load_mode_flag);
	fprintf (fout, "%sload_executed=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (load_executed)));

	fprintf (fout, "%snext_group=%d\n", EV_NS(Indent (indent)), next_group);
	fprintf (fout, "%sGghost_pid_index=%d\n", EV_NS(Indent (indent)), Gghost_pid_index);
	fprintf (fout, "%sFourGL=%s\n", EV_NS(Indent (indent)), EV_NS(FourGL.to_cmd_line ()));
	fprintf (fout, "%stest_prog_index=%d\n", EV_NS(Indent (indent)), test_prog_index);
	fprintf (fout, "%sOperatorToolWinID=%ld\n", EV_NS(Indent (indent)), OperatorToolWinID);
	fprintf (fout, "%sExecThread id=%lu(0x%lX)\n", EV_NS(Indent (indent)), utl_exec_thread_id, utl_exec_thread_id );
	fprintf (fout, "%sinstanceCount=%d\n", EV_NS(Indent (indent)), instanceCount );
    }

    if (DumpEnable (fout, section, "tpa", "TPA data")) {
	fprintf (fout, "%stest_head=%d\n", EV_NS(Indent (indent + 1)), test_head);
	fprintf (fout, "%ss_tpa=%08x (TPA usage bitmap)\n", EV_NS(Indent (indent + 1)), s_tpa);
	for (int ii = 0; ii < MAX_POSSIBLE_TPA; ii++)
	    fprintf (fout, "%stpa_map[%2d]=%2d tpa_process_id[%2d]=%3d\tuser_config_key[%2d]=%s\n",
		     EV_NS(Indent (indent + 1)), ii, tpa_map[ii], ii, tpa_process_id[ii], ii, EV_NS(Name (user_config_key[ii])));
	fprintf (fout, "%stpa_group_id=%d\n", EV_NS(Indent (indent + 1)), tpa_group_id);
    }

    if (DumpEnable (fout, section, "expr", "Fields relating to the expression processor")) {
	fprintf (fout, "%snew_expr_name_syntax=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (new_expr_name_syntax)));
	fprintf (fout, "%suse_expr_table=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (use_expr_table)));
	fprintf (fout, "%sformatted_jam_saves=%s\n", EV_NS(Indent (indent)), EV_NS(BooleanName (formatted_jam_saves)));
	fprintf (fout, "%sUserMode=%08x: %s\n", EV_NS(Indent (indent)), UserMode, EV_NS(Name (UserMode)));
    }

    if (DumpEnable (fout, section, "trans", "Transaction Counters")) {
	fprintf (fout, "%sExprTransactionCount=%" __PRI64_PREFIX "d\n", EV_NS(Indent (indent)), ExprTransactionCount.GetInt64());//32_to_64_porting
	fprintf (fout, "%sMclTransactionCount=%d\n", EV_NS(Indent (indent)), MclTransactionCount);
    }

    fprintf (fout, "%sEnd of shmem_struct::DebugDump\n", EV_NS(Indent (indent)));
};				       /* shmem_struct::DebugDump() */

#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB */

/*-------------------------------------------
	shmem_struct::Init()
  -------------------------------------------*/

extern int ev_i_am_envif;

// When unisonif exits (the process that calls shmem_struct::Init),
// remove the shared mutex
struct ShmMutexRemovalObject
{
    ShmMutexRemovalObject() {}

    ~ShmMutexRemovalObject()
    {
        if (ev_i_am_envif)
            SharedMemory::RemoveMutex();
    }
} ShmMutexRemovalInstance;

extern char *tr_program_name;
void shmem_struct::
Init (int Tcid)
{
    tcid = Tcid;

    // Remove existing shared memory mutex for this Tcid if it exists
    SharedMemory::RemoveMutex();

    //sim_tcid = Tcid;
    //tester_tcid = Tcid;
    basekey = SHMEM_BASE (tcid);
    struct_size = sizeof (shmem_struct);
    strncpy (sccs_string, "@(#) 6/30/95 8.41 shmem_struct.h LTX", sizeof (sccs_string));
    strncpy (build_string, ev_GetBuildId(), sizeof (build_string));
    strcpy (PidFileName, PID_FILE);
    defeat_brkpt_pause = FALSE;
    hwp_to_hw = FALSE;
    hwp_to_ss = FALSE;
    hwp_to_verilog = FALSE;
    hwp_to_develop = FALSE;
    hwp_to_reg_sim = FALSE;

    test_process_id = 0;
    test_head = 0;

    int ii = 0;
    for (ii = 0; ii < MAX_POSSIBLE_TPA; ii++) {
	tpa_map[ii] = EV_NULL_CONFIG;
	tpa_process_id[ii] = 0;
	user_config_key[ii] = EVc_CM_CHANGE;	/* DVO 8/31/93 - per M.D. This tells the config
						   system that it is out of date with respect to
						   the configuration manager - it should therefore
						   load data to initialize itself. */
    }
    tpa_map[0] = 0;				/* NMR 1/25/11 - per M.D. This gets initialized to
						   0 by envif_init.cxx, envifInitShmem (). But for
						   unison EUT, there is no envif and hence defaulting
						   to 0 for UOX EUTs and SUTs to work. */
    tpa_group_id = 0;

    /**************************************************************/
    /* Initialize non-TPA related data elements below here        */
    /**************************************************************/

    for (ii = 0; ii < EVg_CHANGE_MAX; ii++)
	change_keys[ii] = FALSE;

    PinGroupDataTransactionCount = 0;
    Gghost_pid_index = 1;

#if defined(PHASE_EXEC_LIB)
    // Pick up the process id index for the current
    // one and increment the global index.
    // note: this code is for evtc only, on each re-initialization of Shmptr, we bump up
    // the pid index to make the old shmptrs dref() invalid and it has to redo i_dref().
    Lghost_pid_index = (tr_sp->Gghost_pid_index)++;
#endif

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)

    SharedMemory::lock shmLock;
    /* Miscellaneous 4GL initializations. */
    FourGL = shmptr (*new(BASE_SHMINFO) ShmptrArray (BASE_SHMINFO));

    ExprTransactionCount.Reset();
    MclTransactionCount = 0;

    wnid_array = shmptr (*new(BASE_SHMINFO) ShmptrArray (BASE_SHMINFO));
    maxid = 2;

    diag_loop_status = 0;

    my_null_chrptr = shmptr( 1, BASE_SHMINFO );
    char* str = ( char* )my_null_chrptr.dref();
    str[0] = '\0';

    InitializeUserMode ();
#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB */

    s_tpa = 0;
    mode = EV_TestModeReleaseHW;
//    tpa_hw_sem_key = SHMEM_BASE(tcid)+TPA_GLOBAL_KEY_OFFSET;

    tr_strncpy (tshost, GetHostName (), HOSTLEN);
    user[0] = '\0';
#define EV_TPAEXCLUSIVE 0x00000004 /* DVO 9/16/93 - normally defined in cmrpc.h - removed for StagedBuild. */
    usage = EV_TPAEXCLUSIVE;
#if defined(PHASE_EXEC_LIB)
    tpa_sim_sem_key = SHMEM_BASE(tcid)+TPA_SEM_KEY_OFFSET;
#endif
    grouptype[0] = '\0';
    phname[0] = '\0';
    dsp[0] = '\0';
    tester_name[0] = '\0';

    parameter_checking = PARAM_NORMAL;
    next_group = 0;
    execute_mode = EVx_STAND_ALONE;
    run_mode_flag = EVx_EXEC_IDLE;

    CF_next_handle = 10000;	       /* Value is arbitrary - but should be larger than the number
				          of PinCycleFormats that might be grouped in a
				          CycleFormat. */
    use_expr_table = TRUE;
    new_expr_name_syntax = TRUE;
    envif_pid = -1;
    DutPowerDuringProgramLoad = TRUE;

    utl_exec_thread_id=0; // 126655 add service to monitor exec,dlog thread ids

    isUDSProgram = false;

    instanceIndex = -1;
    instanceCount = 0;
    instanceExecution = false;
    instanceLoadParallel = false;
    skipOnLoadFlow = false;
    
#if !defined(TPA)
    char *temp_name = getenv("LTX_TESTER");
    if (temp_name != NULL)
	strncpy(tester_name, temp_name, 1025);
#endif
    smc_pid = -1;
    processStopEnvifLoop = false;
    abort_pattern_operation = false;
};				       /* Init() */


/*-------------------------------------------
  shmem_struct::KillEnvif()
  -------------------------------------------*/
void shmem_struct::
KillEnvif(const char* file, int line)
{
    if (envif_pid <= 0)
	fprintf(stderr, "Unable to kill envif process. Invalid pid %d", envif_pid);
    else {
	fprintf(stderr, "Process with pid %d requested to kill envif (pid: %d) (File:%s, Line:%d)", getpid(), envif_pid, EV_NS(file), line);
	kill(envif_pid, SIGINT);
    }
}

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)
/*-------------------------------------------
	shmem_struct::InitSWTestFields()
  -------------------------------------------*/
void shmem_struct::
InitSWTestFields (unsigned tpa_mask)
{
    s_tpa = tpa_mask;
//    test_head = 1;
    mode = EV_TestModeReleaseHW;
    usage = EV_TPAEXCLUSIVE;
    tpa_sim_sem_key = SHMEM_BASE(tcid)+TPA_MICRO_KEY_OFFSET;
//    tpa_hw_sem_key = SHMEM_BASE(tcid)+TPA_GLOBAL_KEY_OFFSET;
    strncpy (grouptype, "SWTestGroup", HOSTLEN);	/* I don't know how (of even if) these
							   fields should be initialized. So I am
							   doing this for now (at least they should
							   be recognizable. (DVO 8/9/93) */
    strncpy (phname, "SWTestPH", HOSTLEN);
    strncpy (dsp, "SWTestDSP", HOSTLEN);
};				       /* InitSWTestFields() */
//------------------------------------------------------------------------------
void shmem_struct::BumpghostPid()
{
   Lghost_pid_index = (tr_sp->Gghost_pid_index)++;
} // void shmem_struct::BumpghostPid()


#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB */

/*-------------------------------------------
	ev_StatementIdElement::Init()
  -------------------------------------------*/
void ev_StatementIdElement::
Init ()
{
    DebugFlags = TraceFlags = EntryCount = BreakFlags = 0;
};				       /* Init() */

/*-------------------------------------------
	ev_StatementIdElement::DebugDump()
  -------------------------------------------*/
void ev_StatementIdElement::
DebugDump (FILE * fout, unsigned int indent, const char *)
const
{
	fprintf (fout, "%sDebugFlags=%08x TraceFlags=%08x BreakFlags=%08x EntryCount=%6d this=%0*tx\n", EV_NS(ev_Indent (indent)), DebugFlags, TraceFlags, BreakFlags, EntryCount, int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
};				       /* DebugDump() */


/*-------------------------------------------
	ev_StatementIdData::Init()
  -------------------------------------------*/
void ev_StatementIdData::
Init ()
{
    for (int index = 0; index <= MAX_STATEMENT_ID; index++)
	data[index].Init ();
};				       /* Init() */

/*-------------------------------------------
	ev_StatementIdData::DebugDump()
  -------------------------------------------*/
void ev_StatementIdData::
DebugDump (FILE * fout, unsigned int indent, const char *)
const
{
	fprintf (fout, "%sev_StatementIdData::DebugDump() this=%0*tx, sizeof=%zu\n", EV_NS(ev_Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this, sizeof (*this));//32_to_64 porting
	for (int index = 0; index <= MAX_STATEMENT_ID; index++)
	    fprintf (fout, "%s%4d: %30s DebugFlags=%08x TraceFlags=%08x BreakFlags=%08x EntryCount=%6d\n",
		     EV_NS(ev_Indent (indent + 1)), index, EV_NS(statement_id_to_name (statement_id (index))),
		     data[index].DebugFlags, data[index].TraceFlags,
		     data[index].BreakFlags, data[index].EntryCount);
	fprintf (fout, "%sEnd of ev_StatementIdData::DebugDump()\n", EV_NS(ev_Indent (indent)));
};				       /* DebugDump() */

