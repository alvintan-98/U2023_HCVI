////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Program:  PowerTool
//
// History:
//    06-17-94 -JNN- Created.
//    04-27-95 -JNN- Trying another type of socket methodology
//    08-23-95 -JNN- Moving interprocess communication to messages -- removing socket stuff.
//
////////////////////////////////////////////////////////////////////////////////////

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <mtplib/ev_iostream.hxx>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>
#include <power.hxx>
#include <power_control.hxx>
#include <power_functs.hxx>
#include <power_defs.hxx>

PwrSysSt * ShPwrState;
ChannelDescription * ChDesc;

boolean Interrupt     = FALSE;
boolean PowerDeviceHW = FALSE;
boolean MessageDebug;
boolean InterruptDebug;
boolean PwrIODebug;
boolean PwrShmDebug;
boolean ConfigOverride;
boolean OverrideHWLockPwr;

const boolean OK    = TRUE;
const boolean NotOK = FALSE;

extern boolean MapPowerDevice();             // Defined in MapPowerDevice.c
extern void UnMapPowerDevice();              // Defined in MapPowerDevice.c
extern int ReAttachToPowerDevice();          // Defined in MapPowerDevice.c

extern boolean ReInitPowerServer(boolean DoSupplyMeasure);

#define PWRBD_SIZE 0x10000

extern char * pwrbd_phys_addr;
extern unsigned char pwrbd_data[ PWRBD_SIZE ];
extern unsigned char * pwrbd_ptr;
extern int idnum[1];

boolean PwrGuiConnected;
boolean PwrAPIConnected;
static int PwrTlPid = 0;
int PwrAPIPid = 0;

boolean SimulateMode = FALSE;
boolean D50Sys	     = FALSE;
boolean DNTSys	     = FALSE; 
boolean DNTTestBay   = FALSE; 
const char TBFileName[] = "/opt/LTXpwr/DNTTestBay";
boolean D100Sys	     = FALSE; 
OnOffData SysPwrState;

void InterruptHandler();
void SigQuitHandler();
void PowerServer();
void SigIntHandler();
void SigHupHandler();

static int shmid;
static char * shm;
static struct shmid_ds ShmID, * buf = &ShmID;
static int ExitVal = 0;
extern void GetPwrBdRdy();
extern void ClkOffAndMaskIt();
void CheckCrates(int32 WhatCmd, int32 WhichCrates);
int32 ActualCrates(int32 WhatCmd, int32 WhatData);

const char LockFileName[] = "/var/tmp/PwrCntrl.lock";
FILE * LF = NULL;
static char SysMsg[256];
int OldMask = 0;
sigset_t block, oblock;

int main(int argc, char **argv)
{
   setuid(0);
   umask(0);

   openlog("-Power Control-", LOG_PID|LOG_CONS|LOG_NDELAY, LOG_DAEMON);
   setlogmask(LOG_UPTO(LOG_DEBUG));

   int ThisPID = getpid();
   if ((LF = fopen(LockFileName,"r")) == NULL)
   {
      memset(SysMsg, (char)0, 256);
      sprintf(SysMsg, "echo %d > %s",  ThisPID, EV_NS(LockFileName));
      
      system(SysMsg);

   }  //  if ((LF = fopen(LockFileName,"r")) == NULL)
   else
   {
      char RdBuf[256];
      memset(RdBuf,(char)0, 256);
      int RdBits = fread(RdBuf, 256, 128, LF);
      long int PosPID = strtol(RdBuf, NULL, NULL);
      int KlRtn = kill((int)PosPID, 0);
      boolean ProcRunning = FALSE;
      switch (KlRtn)
      {
	 case 0:
	 ProcRunning = TRUE;
	 break;
	 default:
	 {
	    switch (errno)
	    {
	       case ESRCH:  // No process found fitting PosPID
	       memset(SysMsg, (char)0, 256);
	       sprintf(SysMsg, "/bin/rm -f %s", EV_NS(LockFileName));

           system(SysMsg);

           memset(SysMsg, '\0', 256);
	       sprintf(SysMsg, "echo %d > %s",  ThisPID, EV_NS(LockFileName));

           system(SysMsg);

           break;
	       default:
	       ProcRunning = TRUE;
	       break;
	    }  //  switch (errno)
	 }  //  default:
	 break;
      }  //  switch (KlRtn)
      if (ProcRunning)
      {
	 //perror("EvPowerControl process already running -- exiting");
	 LogIt("\n");
	 fclose(LF);
	 closelog();
	 exit(1);
      }  //  if (ProcRunning)
   }  //  if ((LF = fopen(LockFileName,"r")) == NULL) else
    
   signal(SIGQUIT, SIG_IGN);
   signal(SIGUSR1, SIG_IGN);
   signal(SIGUSR2, SIG_IGN);
   signal(SIGINT, SIG_IGN);
//    signal(SIGHUP, SIG_IGN);
   signal(SIGALRM, SIG_IGN);
   signal(SIGIO, SIG_IGN);
   signal(SIGURG, SIG_IGN);

   SimulateMode      = FALSE; 
   Interrupt         = FALSE;
   MessageDebug      = FALSE;
   InterruptDebug    = FALSE; 
   PwrIODebug        = FALSE;
   PwrShmDebug       = FALSE; 
   ConfigOverride    = FALSE;
   OverrideHWLockPwr = FALSE; 

   LogIt("Initializing power control daemon (EvPowerControl) and power board.");

   for (int arginc = 0; arginc < argc; arginc++)
   {
      if (!strcmp(argv[arginc], "+H") && (arginc + 1 <= argc))
      {
	 if (!MapPowerDevice())
	 {
	    LogIt("In MapPowerDevice()", TRUE);
	    closelog();
	    exit (1);
	 }  //  if (!MapPowerDevice())
	 PowerDeviceHW = TRUE;
      }  //  if (!strcmp(argv[arginc], "+H") && (arginc + 1 <= argc))

      if (!strcmp(argv[arginc], "+S") && (arginc + 1 <= argc))
      {
	 pwrbd_ptr = pwrbd_data;
	 memset( pwrbd_ptr , (char)0,  PWRBD_SIZE );
	 PowerDeviceHW = FALSE;
	 SimulateMode  = TRUE;
      }  //  if (!strcmp(argv[arginc], "+S") && (arginc + 1 <= argc))
      if (!strcmp(argv[arginc], "+DNT") && (arginc + 1 <= argc))
	 DNTSys = TRUE; 

      if (!strcmp(argv[arginc], "+D50") && (arginc + 1 <= argc))
	 D50Sys = TRUE; 

      if (!strcmp(argv[arginc], "+D100") && (arginc + 1 <= argc))
	 D100Sys = TRUE; 

      if (!strcmp(argv[arginc], "-ShmDbg") && (arginc + 1 <= argc))
	 PwrShmDebug	= TRUE; 

      if (!strcmp(argv[arginc], "-IODbg") && (arginc + 1 <= argc))
	 PwrIODebug	= TRUE; 

      if (!strcmp(argv[arginc], "-MsgDbg") && (arginc + 1 <= argc))
	 MessageDebug = TRUE; 

      if (!strcmp(argv[arginc], "-IntDbg") && (arginc + 1 <= argc))
	 InterruptDebug = TRUE;

      if (!strcmp(argv[arginc], "-ORL") && (arginc + 1 <= argc))
	 OverrideHWLockPwr = TRUE; 
   }  //  for (int arginc = 0; arginc < argc; arginc++)

   PwrGuiConnected = FALSE;
   PwrAPIConnected = FALSE;
    
   //  Create shared memory segment and initialize it
   if ((shmid = shmget(PwrKey, PwrSegSize, IPC_CREAT | 0666)) < 0)
   {
      LogIt("In shmget(PwrKey, PwrSegSize, IPC_CREAT | 0666)", TRUE);
      closelog();
      exit(1);
   }  //  if ((shmid = shmget(PwrKey, PwrSegSize, IPC_CREAT | 0666)) < 0)

   if ((shm = (char *)shmat(shmid, NULL, 0)) == (char *) -1)
   {
      LogIt("In shmat(shmid, NULL, 0)", TRUE);
      closelog();
      exit(1);
   }  //  if ((shm = shmat(shmid, NULL, 0)) == (char *) -1)

   memset(shm, (char)0, PwrSegSize);
   ShPwrState = (PwrSysSt *)shm;
   ShPwrState->Dmn.Connected = (int32)TRUE;
   ShPwrState->Dmn.PID = getpid();
   if (PwrShmDebug)
   {
      memset(SysMsg, (char)0, 256);
      sprintf(SysMsg, "PwrSegSize = %d;", PwrSegSize);
      LogIt(SysMsg);
   }  //  if (PwrShmDebug)

   ShPwrState->UsrPwrData = DmnMsgType & MsgTypeMask;  //  Daemon is busy

   sprintf(ShPwrState->Gui.Msg.Text,"NoMessage");
   sprintf(ShPwrState->Dmn.Msg.Text,"NoMessage");
   sprintf(ShPwrState->Api.Msg.Text,"NoMessage");

   if (DNTSys)
   {
      FILE * TBF = NULL;
      if ((TBF = fopen(TBFileName,"r")) == NULL)
	 DNTTestBay = FALSE;
      else
      {
	 DNTTestBay = TRUE;
	 fclose(TBF);
      }  //  if ((TBF = fopen(TBFileName,"r")) == NULL) else
   }  //  if (DNTSys)

   if (InitPowerServer())
   {
      signal( SIGINT , (SIG_PF)SigIntHandler );
      signal( SIGQUIT , (SIG_PF)SigQuitHandler );
      signal( SIGHUP , (SIG_PF)SigHupHandler );
      ShPwrState->UsrPwrData = 0;  //  Daemon is not busy
      PowerServer();     //  Time to act like a server
   }
   else
      ExitVal	= 1;
    
   (void)sigemptyset(&block);
   (void)sigaddset(&block, SIGINT);
   (void)sigprocmask(SIG_BLOCK, &block, &oblock);
   LogIt("Power Control Daemon/Server stop in progress.");
   PowerDownServer();  //  delete Power Server objects
   shmdt(shm);
   shmctl(shmid, IPC_RMID, buf);
   if (PowerDeviceHW)
      UnMapPowerDevice();
   memset(SysMsg, (char)0, 256);
   sprintf(SysMsg, "/bin/rm -f %s", EV_NS(LockFileName));
   system(SysMsg);
   LogIt("Power Control Daemon/Server stopped.");
   closelog();
   exit(ExitVal);
}  // main(int argc, char **argv)

void SigQuitHandler()
{
        (void)sigemptyset(&block);
        (void)sigaddset(&block, SIGINT);
        (void)sigaddset(&block, SIGQUIT);
        (void)sigprocmask(SIG_BLOCK, &block, &oblock);
    LogIt("Power Control Daemon/Server stop in progress.");
    PowerDownServer();  //  delete Power Server objects
    shmdt(shm);
    shmctl(shmid, IPC_RMID, buf);
    if (PowerDeviceHW)
        UnMapPowerDevice();
    memset(SysMsg, (char)0, 256);
    sprintf(SysMsg, "/bin/rm -f %s", EV_NS(LockFileName));
    system(SysMsg);
    LogIt("Power Control Daemon/Server stopped.");
    closelog();
    exit(ExitVal);
}

void WaitForAPI()
{
    if (!PwrAPIConnected)
    {
        ShPwrState->UsrPwrData &= ~(ApiMsgType & MsgTypeMask);
        return;
    }  //  if (!PwrAPIConnected)
    int Count;
    if (PwrAPIPid <= 0)
        Count = 400;
    else
        Count = 0;
    while ((ShPwrState->UsrPwrData & ApiMsgType & MsgTypeMask) && (Count < 300))
    {
        sleep(1);
        Count++;
    }  // Wait here until API is done.
    if (Count >= 299)
    {
        LogIt("Disconnecting from hung-up or nonfunctional PowerAPI!");
        ShPwrState->UsrPwrData &= ~(ApiMsgType & MsgTypeMask);
        PwrAPIConnected = FALSE;
        ShPwrState->Api.Connected = (int32)FALSE;
        ShPwrState->Api.PID = 0;
        if (PwrAPIPid > 0)
            kill((int)PwrAPIPid, SIGKILL);  // ensure hung-up or nonexistent process is dead
        PwrAPIPid = 0;
    }  //  if (Count >= 299)
}  //  void WaitForAPI()

void UpdateGUI()
{
    if (PwrGuiConnected)
    {
        boolean BadGUI = FALSE;
        if (PwrTlPid > 0)
            switch(kill(PwrTlPid, SIGHUP))  //  Tell GUI to Update Power Status
            {
              case -1:  //  Somethings wrong with the GUI
                BadGUI = TRUE;
                break;
              default:  // Do nothing Gui OK
                break;
            }  //  switch(kill(PwrTlPid, SIGHUP))
        else
            BadGUI = TRUE;
        if (BadGUI)
        {
            LogIt("Disconnecting from hung-up or nonfunctional powerTool!");
            if (PwrTlPid > 0)
                kill(PwrTlPid, SIGKILL);
            PwrGuiConnected = FALSE;
            PwrTlPid = 0;
            ShPwrState->Gui.Connected = (int32)FALSE;
            ShPwrState->Gui.PID = 0;
        }  //  if (BadGUI)
    }  //  if (PwrGuiConnected)
}  //  void UpdateGUI()

void PrintStatus();

void HandleInterrupt()
{
    PwrClk->TurnIt(Off);  //  Turn power monitoring clock off

    char MsgBuf[256];

    LogIt("\n");
    LogIt("#### WARNING:  Interrupt detected! ####");
    LogIt("\n");
    if (SimulateMode)
        sprintf(MsgBuf, "Read Reg(SysMask) = 0x%08X;", ShPwrState->SysIntMasks.Value);
    else
        sprintf(MsgBuf, "Read Reg(SysMask) = 0x%08X;", Read(PwrMask->First));
    LogIt(MsgBuf);
    if (SimulateMode)
        sprintf(MsgBuf, "Read Reg(SysInt)  = 0x%08X;", ShPwrState->SysIntStatus.Value);
    else
        sprintf(MsgBuf, "Read Reg(SysInt)  = 0x%08X;", Read(PwrInt->First));
    LogIt(MsgBuf);
    LogIt("\n");

    PwrEmOffMask->TurnIt(On);  //  Mask or Turn EmOff off
    PwrVMEIntMask->TurnIt(On);  //  Mask Power Board VME interrupts 

    boolean LdBdSwDetected = (boolean)(((Read(PwrInt->First) & 0x0100) != 0) &&
                                       ((Read(CrateSwInt[UtilTHOne]->First) == 1) ||
                                        (Read(CrateSwInt[UtilTHTwo]->First) == 1)));

    ShPwrState->Action = HanInt;

    InterruptHandler();

    if (!LdBdSwDetected)  // don't reset for crate switches
    {
        if (PwrAPIConnected)
        {
            memset(ShPwrState->Api.Msg.Text, '\0', 256);
            sprintf(ShPwrState->Api.Msg.Text,"Reset-Hardware");
            ShPwrState->UsrPwrData |= ApiMsgType;
            WaitForAPI();
        }  //  if (PwrAPIConnected)
	if (PwrAPIConnected)
        {
            memset(ShPwrState->Api.Msg.Text, (char)0, 256);
            sprintf(ShPwrState->Api.Msg.Text,"UpdateConfig");
            ShPwrState->UsrPwrData |= ApiMsgType;
            WaitForAPI();
        }  //  else if (PwrAPIConnected)
    }  //  if (!LdBdSwDetected)

    Interrupt = FALSE;
    GetPwrBdRdy();

    (void)sigprocmask(SIG_SETMASK, &oblock, (sigset_t *)NULL);

    PrintStatus();
    UpdateGUI();

    ShPwrState->Action = Idle;
    ShPwrState->ActData = NTG; 
}  //  void HandleInterrupt()

void SigIntHandler()
{
    Interrupt = TRUE;
    signal( SIGINT , (SIG_PF)SigIntHandler );
}  //  void SigIntHandler()

void SigHupHandler()
{
    PwrSubSys * PurgeInt = new PwrSubSys("PurgeInt", new PwrReg(ChInt, 31));
    Write(PurgeInt->First, On);
    Write(PwrVInt->First, On);
    int dread = Read(PwrInt->First);
    delete(PurgeInt);

    signal( SIGHUP , (SIG_PF)SigHupHandler );
}  //  void SigIntHandler()

int ShmMsgRev;

boolean MsgWaiting()
{
    if (ShPwrState->UsrPwrData & DmnMsgType & MsgTypeMask)
    {
        ShmMsgRev = (int)(ShPwrState->UsrPwrData >> PwrRevShft);
        return(TRUE);
    }  //  if (ShPwrState->UsrPwrData & DmnMsgType & MsgTypeMask)
    return(FALSE);
}  //  boolean MsgWaiting()

int32 ProcCmd(char * WhatStr)
{
   if (strlen(WhatStr) <= 0)
      return(0);
   for (int32 CmdCnt = 0; CmdCnt < 34; CmdCnt++)
      if (strncmp(WhatStr, PwrCmdName[CmdCnt], strlen(PwrCmdName[CmdCnt])) == 0)
	 if (CmdCnt == 0)
	    return(CmdCnt);
	 else
	    return(1 << (CmdCnt - 1));
   return(0);  //  Did not find the command
}  //  int32 ProcCmd(char * WhatStr)

// ************************************************************************************

void PowerServer()
{
   char MsgBuf[256];

   PwrGuiConnected = FALSE; 
   PwrAPIConnected = FALSE; 
   PwrAPIPid = 0; 
   PwrTlPid = 0;
   ShmMsgRev = 0;

   boolean PosPwrSttChg = FALSE;
   boolean SkipUpdate = TRUE;

   LogIt("Power Control Daemon/Server is Ready!");
   GetPwrBdRdy();
   PrintStatus();

   for (;;)
   {

      while ((!MsgWaiting()) && (!Interrupt))
	 sleep(1);

      (void)sigemptyset(&block);
      (void)sigaddset(&block, SIGINT);
      (void)sigprocmask(SIG_BLOCK, &block, &oblock);
        
      if (Interrupt)
	 HandleInterrupt();
      else
      {
	 ClkOffAndMaskIt();

	 if (MessageDebug)
	 {
	    sprintf(MsgBuf, "ShmMsgRev = %d;", ShmMsgRev);
	    LogIt(MsgBuf);
	    sprintf(MsgBuf, "Dmn.Msg:  Text = %s; Type = %d; pid = %d;", 
		    EV_NS(ShPwrState->Dmn.Msg.Text), ShPwrState->Dmn.Msg.Type, ShPwrState->Dmn.Msg.pid);
	    LogIt(MsgBuf);
	    sprintf(MsgBuf, "Dmn.Msg:  WhatAct = 0x%08X; WhatData = 0x%08X;",
		    ShPwrState->Dmn.Msg.WhatAct, ShPwrState->Dmn.Msg.WhatData);
	    LogIt(MsgBuf);
	    sprintf(MsgBuf, "Gui.Msg:  Text = %s; Type = %d; pid = %d;", 
		    EV_NS(ShPwrState->Gui.Msg.Text), ShPwrState->Gui.Msg.Type, ShPwrState->Gui.Msg.pid);
	    LogIt(MsgBuf);
	    sprintf(MsgBuf, "Gui.Msg:  WhatAct = 0x%08X; WhatData = 0x%08X;",
		    ShPwrState->Gui.Msg.WhatAct, ShPwrState->Gui.Msg.WhatData);
	    LogIt(MsgBuf);
	    LogIt("\n");
	 }  //  if (MessageDebug)

	 int32 WhatCmd = 0;
	 int32 WhatAct = (int32)ShPwrState->Gui.Msg.WhatAct;
	 int32 WhatData = (int32)ShPwrState->Gui.Msg.WhatData;

	 WhatCmd = ProcCmd(ShPwrState->Gui.Msg.Text);
	 if (ShmMsgRev > 0)
	    WhatCmd |= ProcCmd(ShPwrState->Dmn.Msg.Text);

	 memset(ShPwrState->Dmn.Msg.Text, (char)0, 256);
	 sprintf(ShPwrState->Dmn.Msg.Text,"NoMessage");
	 ShPwrState->Dmn.Msg.WhatAct = 0;
	 ShPwrState->Dmn.Msg.WhatData = 0;
	 memset(ShPwrState->Gui.Msg.Text, (char)0, 256);
	 sprintf(ShPwrState->Gui.Msg.Text,"NoMessage");
	 ShPwrState->Gui.Msg.WhatAct = 0;
	 ShPwrState->Gui.Msg.WhatData = 0;

	 if (!((WhatCmd & ConnectToAPI) || (WhatCmd & ConnectToTool)))
	    ShPwrState->UsrPwrData &= ~DmnMsgType & MsgTypeMask;

	 ShPwrState->Action = HanUsr;
	 int32 WhichCrates = ActualCrates(WhatCmd, WhatData);

	 if (WhatCmd & SWDebug)
	 {
	    SetUpSWDebug(WhatData);
	    continue;  //  skip the rest and get back into wait state.
	 }  //  if (WhatCmd & SWDebug)

	 if (WhatCmd & HWDebug)
	    DebugHW(WhatAct, WhatData);

	 if (WhatCmd & PowerUp)
	 {
	    PosPwrSttChg = TRUE;

	    if (WhatData & (T1C | T2C))
	       PwrTHCUp(WhatData);
	    else
	    {
	       if ((PwrAPIConnected) && (!DNTSys))
	       {
		  memset(ShPwrState->Api.Msg.Text, (char)0, 256);
		  sprintf(ShPwrState->Api.Msg.Text,"Set-TPAT-Clock-Internal");
		  ShPwrState->UsrPwrData |= ApiMsgType;
		  WaitForAPI();
	       }  //  if ((WhatData & (CT0 | CT1)) && (PwrAPIConnected))

	       if (PwrAPIConnected) // only do power up things when there is a PowerAPI
	       {
		  memset(ShPwrState->Api.Msg.Text, (char)0, 256);
		  sprintf(ShPwrState->Api.Msg.Text,"Reset-enVision");
		  ShPwrState->UsrPwrData |= ApiMsgType;
		  WaitForAPI();

		  PwrSysUp(WhatData);
	       }  //  if (PwrAPIConnected)
	       else
		  LogIt("Cannot power up due to PowerAPI is not connected/running!", TRUE);

	       if (PwrAPIConnected) // only do power up things when there is a PowerAPI
	       {
		  memset(ShPwrState->Api.Msg.Text, (char)0, 256);
		  sprintf(ShPwrState->Api.Msg.Text,"Reset-Hardware");
		  ShPwrState->UsrPwrData |= ApiMsgType;
		  WaitForAPI();
	       }  //  if (PwrAPIConnected)
	       if (PwrAPIConnected) // only do power up things when there is a PowerAPI
	       {
		  memset(ShPwrState->Api.Msg.Text, (char)0, 256);
		  sprintf(ShPwrState->Api.Msg.Text,"UpdateConfig");
		  ShPwrState->UsrPwrData |= ApiMsgType;
		  WaitForAPI();
	       }  //  if (PwrAPIConnected)
	    }  //  if (WhatData & (T1C | T2C)) else 
	 }  //  if (WhatCmdBuf & PowerUp)

	 if (WhatCmd & PowerDown)
	 {
	    PosPwrSttChg = TRUE;
	    if ((PwrAPIConnected) && (!DNTSys))
	    {
	       memset(ShPwrState->Api.Msg.Text, (char)0, 256);
	       sprintf(ShPwrState->Api.Msg.Text,"Set-TPAT-Clock-Internal");
	       ShPwrState->UsrPwrData |= ApiMsgType;
	       WaitForAPI();
	    }  //  if ((PwrAPIConnected) && (WhatData & (CT0 | CT1)))

	    if (PwrAPIConnected)
	    {
	       memset(ShPwrState->Api.Msg.Text, (char)0, 256);
	       sprintf(ShPwrState->Api.Msg.Text,"Reset-enVision");
	       ShPwrState->UsrPwrData |= ApiMsgType;
	       WaitForAPI();
	    }  //  if (PwrAPIConnected)

	    if (WhatData & (T1C | T2C))
	       PwrTHCDown(WhatData);
	    else
	       PwrSysDown(WhatData);

	    if ((PwrAPIConnected) && (!DNTSys))
	    {
	       memset(ShPwrState->Api.Msg.Text, (char)0, 256);
	       sprintf(ShPwrState->Api.Msg.Text,"Set-TPAT-Timing");
	       ShPwrState->UsrPwrData |= ApiMsgType;
	       WaitForAPI();
	    }  //  if (PwrAPIConnected)
	 }  //  if (WhatCmd & PowerDown)

	 if (WhatCmd & MEASURE)
	 {
	    extern void MeasCrates(int32 WhatData);
	    if (WhatData & (T1C | T2C))
	       MeasTHC(WhatData);
	    else if (WhatData)
	       MeasCrates(WhatData);
	 }  //  if (WhatCmd & Measure)

	 if (WhatCmd & Margin)
	    MarginIt(WhatAct, WhatData);

	 if (WhatCmd & OverrideConfig)
	    if (ConfigOverride)
	       ConfigOverride = FALSE;
	    else
	       ConfigOverride = TRUE; 
        
	 if (WhatCmd & APIGONE)
	 {
	    ShPwrState->UsrPwrData &= ~(ApiMsgType & MsgTypeMask);
	    PwrAPIConnected = FALSE;
	    ShPwrState->Api.Connected = (int32)FALSE;
	    ShPwrState->Api.PID = 0;
	    PwrAPIPid = 0;
	    SkipUpdate = TRUE;
	    LogIt("Disconnnected from Power API");
	 }  //  if (WhatCmd & APIGONE)

	 if (WhatCmd & GUIGONE)
	 {
	    ShPwrState->UsrPwrData &= ~(TlMsgType & MsgTypeMask);
	    PwrGuiConnected = FALSE;
	    SkipUpdate = TRUE;
	    ShPwrState->Gui.Connected = (int32)FALSE;
	    ShPwrState->Gui.PID = 0;
	    PwrTlPid = 0;
	    LogIt("Disconnnected from Power Tool");
	 }  //  if (WhatCmd & GUIGONE)

	 if (WhatCmd & ConnectToTool)
	 {
	    PwrGuiConnected = TRUE;
	    PwrTlPid = ShPwrState->Gui.Msg.pid;
	    sprintf(MsgBuf, "Connected to Power Tool with PID = %d", PwrTlPid);
	    LogIt(MsgBuf);
	    ShPwrState->Gui.Connected = (int32)TRUE;
	    ShPwrState->Gui.PID = PwrTlPid;
	    SkipUpdate = TRUE;
	    ShPwrState->UsrPwrData &= ~DmnMsgType & MsgTypeMask;
	 }  //  if (WhatCmd & ConnectToTool)

	 if (WhatCmd & ConnectToAPI)
	 {
	    if (PowerDeviceHW)
	    {
	       switch(ReAttachToPowerDevice())
	       {
		  case -1:
		  ExitVal = 1;
		  LogIt("In Reattaching to Power Device with ioctl!", TRUE);
		  SigQuitHandler();
		  break;
		  //case 0:
		  //break;
		  default:
		  if (!(ReInitPowerServer(TRUE)))
		  {
		     ExitVal = 1;
		     LogIt("In Reattaching to Power Device in Initialization!", TRUE);
		     SigQuitHandler();
		  }  //  if (!(ReInitPowerServer(TRUE)))
		  break;
	       }  //  switch(ReAttachToPowerDevice())
	    }  //  if (PowerDeviceHW)
	    else
	       if (!(ReInitPowerServer(TRUE)))
	       {
		  ExitVal = 1;
		  LogIt("In Reinitialization!", TRUE);
		  SigQuitHandler();
	       }  //  if (!(ReInitPowerServer(TRUE)))
	    if (OverrideHWLockPwr)
	       HWLockPwr = FALSE;
	    else
	       HWLockPwr = (boolean)(SysPwrState == Off);
	    PwrAPIConnected = TRUE;
	    if (ShmMsgRev > 0)
	       PwrAPIPid = ShPwrState->Dmn.Msg.pid;
	    else
	       PwrAPIPid = ShPwrState->Gui.Msg.pid;
	    sprintf(MsgBuf, "Connected to Power API with PID = %d", PwrAPIPid);
	    LogIt(MsgBuf);
	    ShPwrState->Api.Msg.pid = getpid();
	    ShPwrState->Api.Msg.WhatAct = 0;
	    ShPwrState->Api.Msg.WhatData = 0;
	    memset(ShPwrState->Api.Msg.Text, (char)0, 256);
	    ShPwrState->Api.Msg.Type = (DmnMsgType & MsgTypeMask);
	    ShPwrState->Api.Connected = (int32)TRUE;
	    GetPwrBdRdy();  //  Do this here and skip the following one so the status looks alright
	    (void)sigprocmask(SIG_SETMASK, &oblock, (sigset_t *)NULL);
	    ShPwrState->UsrPwrData &= ~DmnMsgType & MsgTypeMask;
	    PrintStatus();
	    ShPwrState->Api.PID = PwrAPIPid;
	    SkipUpdate = TRUE;
	    PosPwrSttChg = FALSE;  // have the Power Status updated after power board is prep'd
	 }  //  if (WhatCmd & ConnectToAPI)

	 if (WhatCmd & QUIT)
	 {
	    PwrGuiConnected = FALSE; 
	    PwrAPIConnected = FALSE;
	    break;
	 }  // if (WhatCmd & QUIT)

	 ShPwrState->Action  = Idle;
	 ShPwrState->ActData = NTG; 

	 if (!(WhatCmd & ConnectToAPI))
	 {
	    GetPwrBdRdy();
	    (void)sigprocmask(SIG_SETMASK, &oblock, (sigset_t *)NULL);
	 }  //  if (!(WhatCmd & ConnectToAPI))

	 if (!(SkipUpdate))
	    UpdateGUI();  //  Tell GUI to Update its Power Display Status
	 else
	    SkipUpdate = FALSE;
            
	 if (PosPwrSttChg)
	    PrintStatus();

	 PosPwrSttChg = FALSE;
      }  // else
   }  // for (;;)
}  // void PowerServer()



int32 ActualCrates(int32 WhatCmd, int32 WhatData)
{
    if (WhatCmd & PowerUp)
    {
    }  //  if (WhatCmd & PowerUp)
    else if (WhatCmd & PowerDown)
    {
    }  //  else if (WhatCmd & PowerDown)
    else
        return (0);
}  //  int32 ActualCrates(int32 WhatCmd, int32 WhatData)


char * SysIDName[8] = {
    "UnKnown",
    "D50",
    "D50",
    "D100",
    "DST",
    "DNT",
    "DET",
    "DFT"
};

void AddOnOffNC(ACCrate Cr, char * Buf)
{
   if (ShPwrState->ACCrate[Cr].Configured)
   {
      if (ShPwrState->ACCrate[Cr].ACEnState)
	 strcat(Buf, "On   ");
      else
	 strcat(Buf, "Off  ");
   }  //  if (ShPwrState->ACConfigured[Cr])
   else
      strcat(Buf, "NC   ");
   switch(Cr)
   {
      case Barn:
      return;
      case TestHead:
      case Analog:
      case TH1Cooling:
      strcat(Buf, "     || ");
      break;
      default:
      strcat(Buf, "|| ");
   }  //  switch (Cr)
}  //  void AddOnOffNC(ACCrate Cr, char * Buf)

void AddOnOffNC(DCCrate Cr, char * Buf)
{
   if (ShPwrState->DCCrate[Cr].Configured)
   {
      if (ShPwrState->DCCrate[Cr].UtilEnState)
	 strcat(Buf, "Err  ");
      else if (ShPwrState->DCCrate[Cr].DCEnState)
	 strcat(Buf, "On   ");
      else
	 strcat(Buf, "Off  ");
   }  //  if (ShPwrState->DCCrate[Cr].Configured)
   else
      strcat(Buf, "NC   ");
   switch(Cr)
   {
      case BarnOne:
      strcat(Buf, "|| --------- || ");
      break;
      case AnaOne:
      strcat(Buf, "|| ");
      break;
      case THTwo:
      strcat(Buf, "||");
      break;
   }  //  switch (Cr)
}  //  void AddOnOffNC(DCCrate Cr, char * Buf)

void PrintStatus()
{
   char MsgBuf[256];
   LogIt("\n");
   LogIt("*******************************************************");
   LogIt("*******************************************************");
   LogIt("**  Status of Power                                  **");
   LogIt("*******************************************************");
   LogIt("*******************************************************");
   LogIt("\n");
   sprintf(MsgBuf, "Power BD ID = 0x%08X",ShPwrState->PwrBdID.Value);
   LogIt(MsgBuf);
   switch(ShPwrState->SysID.Value)
   {
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      sprintf(MsgBuf, "System Type = %s", EV_NS(SysIDName[ShPwrState->SysID.Value % 8]));
      LogIt(MsgBuf);
      break;
      default:
      sprintf(MsgBuf, "System Type = UnKnown");
      LogIt(MsgBuf);
      break;
   }  //  switch(ShPwrState->SysID.Value)
   sprintf(MsgBuf, "Clock State = %s", EV_NS(OnOffName[ShPwrState->ClockState.Value & 1]));
   LogIt(MsgBuf);
   sprintf(MsgBuf, "Interrupt State = 0x%08X",ShPwrState->SysIntStatus.Value);
   LogIt(MsgBuf);
   sprintf(MsgBuf, "Mask State = 0x%08X",ShPwrState->SysIntMasks.Value);
   LogIt(MsgBuf);
   if (PwrAPIConnected)
   {
      sprintf(MsgBuf, "Power Daemon is connected to Power API with PID = %d;", PwrAPIPid);
      LogIt(MsgBuf);
   }
   else
      LogIt("Power Daemon is NOT connected to a Power API!");
   if (PwrGuiConnected)
   {
      sprintf(MsgBuf, "Power Daemon is connected to Power Tool with PID = %d;", PwrTlPid);
      LogIt(MsgBuf);
   }
   else
      LogIt("Power Daemon is NOT connected to a Power Tool!");
   LogIt("\n");
   DCCrate DCrCnt;
   if (DNTSys)
   {
      LogIt("===========||===========||===========||===========||===========||======||======||");
      LogIt("AC Crate   || Analog    || Digital   || Chiller   || TestHead  || TH1C || TH2C ||");
      LogIt("===========||===========||===========||===========||===========||======||======||");
      sprintf(MsgBuf,"AC Enable  || ");
      AddOnOffNC(Analog, MsgBuf);
      AddOnOffNC(Barn, MsgBuf);
      AddOnOffNC(Pattern, MsgBuf);
      AddOnOffNC(TH1Cooling, MsgBuf);
      AddOnOffNC(TestHead, MsgBuf);
      AddOnOffNC(Control, MsgBuf);
      AddOnOffNC(TH2Cooling, MsgBuf);
      
      LogIt(MsgBuf);

      LogIt("-----------|| --------  || --------  || --------- || --------  ||======||======||");
      LogIt("DC Crate   || A0   A1   || D0   D1   || --------- || TH1  TH2  ||");
      LogIt("-----------|| ---  ---  || ---  ---  || --------- || ---  ---  ||");
      sprintf(MsgBuf, "DC Enable  || ");
      AddOnOffNC(AnaZero, MsgBuf);
      AddOnOffNC(AnaOne, MsgBuf);
      AddOnOffNC(BarnZero, MsgBuf);
      AddOnOffNC(BarnOne, MsgBuf);
      AddOnOffNC(THOne, MsgBuf);
      AddOnOffNC(THTwo, MsgBuf);

      LogIt(MsgBuf);
   }  //  if (DNTSys)
   else
   {
      LogIt("===========||===========||=====================||===========||===========||===========||===========||======||======||");
      LogIt("AC Crate   || Analog    || Barn                || Pattern   || Utility   || Control   || TestHead  || TH1C || TH2C ||");
      LogIt("===========||===========||=====================||===========||===========||===========||===========||======||======||");
      sprintf(MsgBuf,"AC Enable  || ");
      for (ACCrate ACrCnt = Analog; ACrCnt <= TH2Cooling; ACrCnt = (ACCrate)(1 + ACrCnt))
      {
	 if (ACrCnt == Aux)
	    continue;
	 if (ShPwrState->ACCrate[ACrCnt].Configured)
	 {
	    if (ShPwrState->ACCrate[ACrCnt].ACEnState)
	       strcat(MsgBuf, "On   ");
	    else
	       strcat(MsgBuf, "Off  ");
	 }  //  if (ShPwrState->ACConfigured[ACrCnt])
	 else
	    strcat(MsgBuf, "NC   ");
	 if (ACrCnt == Barn)
	    strcat(MsgBuf, "               || ");
	 else if ((ACrCnt == TH1Cooling) || (ACrCnt == TH2Cooling))
	    strcat(MsgBuf, "|| ");
	 else
	    strcat(MsgBuf, "     || ");
	 if (ACrCnt == Pattern)
	    strcat(MsgBuf, "          || ");
      }  //  for (ACCrate CrCnt = Analog; CrCnt <= TH2Cooling; CrCnt++)
      LogIt(MsgBuf);
      LogIt("-----------|| --------  || ------------------  || --------  ||           || --------  || --------  ||======||======||");
      LogIt("DC Crate   || A0   A1   || B0   B1   B2   B3   || P0   P1   || UT1  UT2  || C0   C1   || TH1  TH2  ||");
      LogIt("-----------|| ---  ---  || ---  ---  ---  ---  || ---  ---  || ---  ---  || ---  ---  || ---  ---  ||");
      sprintf(MsgBuf, "DC Enable  || ");
      DCCrate DCrCnt;
      for (DCrCnt = AnaZero; DCrCnt <= THTwo; DCrCnt = (DCCrate)(1 + DCrCnt))
      {
	 DCCrate ActCr;
	 if (DCrCnt == UtilTHOne)
            ActCr = PatOne; 
	 else if (DCrCnt == PatOne)
            ActCr = UtilTHOne; 
	 else
            ActCr = DCrCnt; 
	 if (ShPwrState->DCCrate[ActCr].Configured)
	 {
            if ((ActCr == UtilTHOne) || (ActCr == UtilTHTwo))
            {
	       if (ShPwrState->DCCrate[ActCr].UtilEnState)
		  strcat(MsgBuf, "Err  ");
	       else if (ShPwrState->DCCrate[ActCr].DCEnState)
		  strcat(MsgBuf, "On   ");
	       else
		  strcat(MsgBuf, "Off  ");
            }  //  if ((ActCr == UtilTHOne) || (ActCr == UtilTHTwo))
            else
            {
	       if (ShPwrState->DCCrate[ActCr].DCEnState)
		  strcat(MsgBuf, "On   ");
	       else
		  strcat(MsgBuf, "Off  ");
            }  //  if ((ActCr == UtilTHOne) || (ActCr == UtilTHTwo)) else
	 }  //  if (ShPwrState->DCCrate[ActCr].Configured)
	 else
	    strcat(MsgBuf, "NC   ");
	 if ((ActCr == AnaOne) || (ActCr == BarnThree) || (ActCr == PatOne) || (ActCr == ContOne) || (ActCr == UtilTHTwo))
	    strcat(MsgBuf, "|| ");
      }  //  for (DCrCnt = AnaZero; DCrCnt <= THTwo; DCrCnt++)
      strcat(MsgBuf,"||");
      LogIt(MsgBuf);
   }  //  if (DNTSys) else
   sprintf(MsgBuf,  "Dig Enable || ");
   for (DCrCnt = AnaZero; DCrCnt <= AnaOne; DCrCnt = (DCCrate)(1 + DCrCnt))
   {
      if (ShPwrState->DCCrate[DCrCnt].Configured)
      {
	 if (ShPwrState->DCCrate[DCrCnt].DigEnState)
	    strcat(MsgBuf, "On   ");
	 else
	    strcat(MsgBuf, "Off  ");
      }  //  if (ShPwrState->DCCrate[DCrCnt].Configured)
      else
	 strcat(MsgBuf, "NC   ");
   }  //  for (DCrCnt = AnaZero; DCrCnt <= AnaOne; DCrCnt++)
   if (DNTSys)
      strcat(MsgBuf, "||===========||===========||===========||");
   else
      strcat(MsgBuf, "||=====================||===========||===========||===========||===========||");
   LogIt(MsgBuf);
   sprintf(MsgBuf, "Ana Enable || ");
   for (DCrCnt = AnaZero; DCrCnt <= AnaOne; DCrCnt = (DCCrate)(1 + DCrCnt))
   {
      if (ShPwrState->DCCrate[DCrCnt].Configured)
      {
	 if (ShPwrState->DCCrate[DCrCnt].AnaEnState)
	    strcat(MsgBuf, "On   ");
	 else
	    strcat(MsgBuf, "Off  ");
      }  //  if (ShPwrState->DCCrate[DCrCnt].Configured)
      else
	 strcat(MsgBuf, "NC   ");
   }  //  for (DCrCnt = AnaZero; DCrCnt <= AnaOne; DCrCnt++)
   strcat(MsgBuf, "||");
   LogIt(MsgBuf);
   LogIt("===========||===========||");
   LogIt("\n");
}  //  void PrintStatus()

