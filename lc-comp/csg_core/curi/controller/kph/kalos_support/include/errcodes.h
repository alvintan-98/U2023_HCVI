/* Copyright (c) 1996, Credence Memory Systems -*- C++ -*-  */
/*   */
/* errcodes.h -- shared error codes  */
/*  */
/* system wide error codes  */

#ifndef _K_ERRCODES_H
#define _K_ERRCODES_H

#ifdef __cplusplus
extern "C" {
#endif

/* STATUS return codes from rt_boot  */
enum {
  TPE_INIT_ERR=10,
  TPE_SPAWNCONSOLE_ERR,
  TPE_SPAWNEVENT_ERR,
  TPE_SPAWNCONN_ERR,
  TPE_SPAWNPLAN_ERR,
  TPE_INIT_OKAY,
  TPE_SPAWNSYSMON_ERR
};


enum {
  TPE_TASKVAR_ERR=101,
  TPE_TASKID_ERR,
  TPE_INSTANCE_ERR,
  TPE_TASK_DELETE_ERR
  
};


/* KNET error codes  */
enum KNET_ERRORS {
	K_OKAY=0,		/* KNET command completed without error (ksock) */
	K_ERROR=201,	/* generic error (ksock) */
	KINIT_ERR,		/* error during runtime initialization */
	KRUN_CONSOLE_ERR,	/* error occurred running console app */
	KLOAD_OBJ_ERR,	/* KObjLoad failed */
	KUNLOAD_OBJ_ERR,	/* KObjUnload failed */
	KUNRESOLVED_ERR,	/* unresolved external after loading object */
	KWRITE_MEM_ERR,	/* KWriteMem failed */
	KREAD_MEM_ERR,	/* KReadMem failed */
	KSITE_FLAG_ERR,	/* site flag (mask) out of range */
	KATTACH_ERR,	/* error attaching tool to target */
	KREG_EVENT_ERR,	/* error registering for events */
	KWTX_INIT_ERR,	/* error initializing wtx API */
	KREGISTRY_ERR,	/* error setting up registration for event notification */
	KINFOQ_ERR,		/* error requesting target servers */
	KSYM_ERR,		/* symbol not found */
	KEXEC_FUNC_ERR,/* error executing function */
	KBUSY_ERR,		/* another app using KNET */
	KBUSY_SAME_ERR,/* same app using KNET -- no queuing of requests */
	KUSER_CANCEL_ERR,	/* user canceled command */
	KSTART_TEST_ERR,	/* error during start test */
	KLOADCHOOK_SOCKET_ERR, /* socket error occurred while trying to load C hook */
	KEXECCHOOK_SOCKET_ERR, /* socket error occurred while tyring to execute C hook */
	KINITCONSOLE_ERR,	/* 	KInitRuntime: only one console application is allowed! */
	KINITNOTCBOX_ERR,	/* KInitRuntime can only be called by cbox app */
	KINITASYNC_PORT_ERR,	/* KInitRuntime: failed, could not open ASYNC_PORT */
	KINITDATABUFF_ERR,	/* KInitRuntime: could not create data buffer for scanner */
	KINITDATALOGBUFF_ERR,	/* KInitRuntime: could not create data buffer for datalog */
	KINITASYNC_CONNECT_ERR,	/* KInitRuntime: CreateThread() failed!\nUnable to connect to ASYNC port */
	KSTARTTEST_SOCK_ERR,	/* socket error occured while trying to start test */
	KRESETTEST_SOCK_ERR,	/* socket error occured while trying to restart test */
	KSETMODE_SOCK_ERR,	/* socket error occured while trying to set mode */
	KSETDATALOG_SOCK_ERR,	/* socket error occured while trying to set datalog */
	KEXECSCAN_ERR,	/* scanner is already running */
	KEXECWIN_ERR,	/* no window to notify scan results */
	KSCANNOT_OWNER_ERR,	/* scanner not owned by this process */
	KSCANSTATE_ERR,	/* tester must be in breaktrap state to execute a scan */
	KINITMSGWND_ERR,	/* unable to open message window */
	KNOT_YOURS_ERR,	/* attempt to operate on command started by another app */
	SOCKET_ERR,		/* error during send/recv on socket */
	KWTXCALL_ERR,	/* another application is using the wtx interface */
	KWTXARG_DATA_ERR,	/* more data than allocated in shared data member */
	KWTXFUNC_INVALID_ERR,	/* wtx call only supported from front panel app */
	KNOAPPID_ERR,	/* app ID not defined for this app */
  KNET_GAWK_ERR,  /* Unable to run gawk.exe */
  KNET_PVERIFY_ERR, /* Unable to run pverify.bat */
  KNET_VERIFY_ERR, /* Verify failed */
  KNET_PCOMPILE_ERR, /* Unable to run pcompile.bat */
  KNET_COMPILE_ERR, /* Compile failed */
  KNET_LOADPGM_ERR, /* program loading thread did not start */
  KNET_LOADPAT_ERR, /* pattern did not load */
  KNET_LOADDBM_ERR, /* DBM did not load */
  KNET_SETGET_MODULE_ERR, /* setget module out of range */
  KM_KNET_EXPORT_ERR, /* error exporting test program */
  K_INVALID_WHILE_TESTING_ERR, /* command not valid while testing */
  K_DLFUNC_UNDEFINED_ERR,  /* device library function not defined */
  K_DEVICE_LIB_ERR, /* Error loading device library */
  K_DEV_COMM_ERR, /* prober/handler communication error */
  K_DEV_ARG_ERROR, /* error argument to device library function */
  K_BUSY_TESTING_ERR, /* Already busy testing */
  K_AUTO_TEST_THREAD_ERR, /* Failed to start auto test thread */
  K_NOT_PAUSED_ERR, /* Must be paused to resume testing */
  K_NOT_AUTO_TESTING_ERR, /* Must be busy auto testing to use pause autotest */
  K_FUNCTION_NOT_SUPPORTED_ERR, /* function is not supported */
  K_REQUIRES_DIRECTED_TEST_ERR, /* function not available during auto test mode */
  K_AUTOTEST_REQUIRES_READY_ERR, /* Tester must be in Ready state before auto test */
	KM_KNET_RT_NOTCONNECTED_ERR,	/* runtime not connected */
  K_INACTIVE_MODULE_ERR, /* selected module is not active */
  K_NO_PROGRAM_ERROR,		 /* no test program is loaded */
  K_DIBSEARCH_TIMEOUT, /* Search for NVM devices on the DIB timed out */
};

#ifdef __cplusplus
}
#endif

#endif
