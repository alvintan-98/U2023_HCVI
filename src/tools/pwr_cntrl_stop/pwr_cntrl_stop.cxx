////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1996 by LTX,                 //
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
// Program:  StopTheDaemon
//
// History:
//    06-25-96 -JNN- Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <mtplib/ev_iostream.hxx>
#include <signal.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>
#include <power.hxx>

PwrSysSt * ShPwrState;

const boolean OK    = TRUE;
const boolean NotOK = FALSE;

static int shmid;
static char * shm;
static struct shmid_ds ShmID, * buf = &ShmID;
static int origshmid;
static char * origshm;
static struct shmid_ds OrigShmID, * origbuf = &OrigShmID;
static int ExitVal = 0;

const char LockFileName[] = "/var/tmp/PwrCntrl.lock";
FILE * LF = NULL;
static char SysMsg[256];
boolean StpPwrDebug = FALSE;

int main(int argc, char **argv)
{
    boolean ShmIDOK, ShmOK;
    boolean OrigShmIDOK, OrigShmOK;
    setuid(0);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);
    signal(SIGINT, SIG_IGN);
    signal(SIGALRM, SIG_IGN);

    for (int arginc = 0; arginc < argc; arginc++)
    {
	if (!strcmp(argv[arginc], "-Dbg") && (arginc + 1 <= argc))
	    StpPwrDebug = TRUE; 
    }  //  for (int arginc = 0; arginc < argc; arginc++)

    if ((shmid = shmget(PwrKey, PwrSegSize, 0666)) < 0)
    {
        perror("shmget");
        ShmIDOK = FALSE;
    }  //  if ((shmid = shmget(PwrKey, PwrSegSize, 0666)) < 0)
    else
        ShmIDOK = TRUE;

    if (ShmIDOK)
        if ((shm = (char *)shmat(shmid, NULL, 0)) == (char *) -1)
        {
            perror("shmat");
            ShmOK = FALSE;
        }  //  if ((shm = shmat(shmid, NULL, 0)) == (char *) -1)
        else
            ShmOK = TRUE;

//    if ((origshmid = shmget(OrigPwrKey, OrigPwrSegSize, 0666)) < 0)
//    {
//        perror("shmget orig");
//        OrigShmIDOK = FALSE;
//    }  //  if ((shmid = shmget(PwrKey, PwrSegSize, 0666)) < 0)
//    else
        OrigShmIDOK = TRUE;

    if (OrigShmIDOK)
        if ((origshm = (char *)shmat(origshmid, NULL, 0)) == (char *) -1)
        {
            perror("shmat orig");
            OrigShmOK = FALSE;
        }  //  if ((shm = shmat(shmid, NULL, 0)) == (char *) -1)
        else
            OrigShmOK = TRUE;

    if (ShmOK)
    {
        ShPwrState = (PwrSysSt *)shm;
        ShPwrState->Dmn.Msg.Type = ApiMsgType;
        ShPwrState->Dmn.Msg.pid  = getpid();

        memset(ShPwrState->Dmn.Msg.Text, 0, sizeof(ShPwrState->Dmn.Msg.Text));
        sprintf(ShPwrState->Dmn.Msg.Text,"QUIT");
        ShPwrState->UsrPwrData |= DmnMsgType;  // Tell the deamon there is a message
        sleep(3);  // wait for process to exit normally (Hopefully)
        shmdt(shm);
        shmctl(shmid, IPC_RMID, buf);
        if (OrigShmOK)
        {
            shmdt(origshm);
            shmctl(origshmid, IPC_RMID, origbuf);
        }  //  if (OrigShmOK)
    }  //  if (ShmOK)
    else
        ShPwrState = NULL;
            
    if (!((LF = fopen(LockFileName,"r")) == NULL))  // Does process appear to still be there?
    {
        char RdBuf[256];
        memset(RdBuf, 0, sizeof(RdBuf));
        int RdBits = fread(RdBuf, 256, 128, LF);
        long int PosPID = strtol(RdBuf, NULL, NULL);
        boolean ProcRunning = FALSE;
        int KlRtn = kill((int)PosPID, SIGQUIT);
        sleep(2);
        KlRtn = kill((int)PosPID, 0);
        if (KlRtn == 0)
            kill((int)PosPID, SIGKILL);  // escalate, the process is not dieing

        if (ShmOK)
        {
            shmdt(shm);
            shmctl(shmid, IPC_RMID, buf);
        }  //  if (ShmOK)

        if (OrigShmOK)
        {
            shmdt(origshm);
            shmctl(origshmid, IPC_RMID, origbuf);
        }  //  if (OrigShmOK)
        memset(SysMsg, 0, sizeof(SysMsg));
        sprintf(SysMsg, "rm -f %s", EV_NS(LockFileName));
        system(SysMsg);
    }  //  if (!((LF = fopen(LockFileName,"r")) == NULL))
    
    exit(ExitVal);
}  // main(int argc, char **argv)

