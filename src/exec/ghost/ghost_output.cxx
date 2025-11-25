
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: ghost_output.cxx 

        Re-implemented for enVision++: Jeffrey McAlpine 98-04-xx
	Created: Ivy Chow Sept. 2, 1992

	Purpose: Establish communication lines to evxio.

History:
    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
                   NULL pointer.
 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netdb.h>
#include <limits.h>
#include <sys/socket.h>
#include <ev_datalog.hxx>
#include <include/sock_ipc.hxx>
#include <include/ltx_names.h>

#include <UtlDatalogMethod.h>


/* MMC 3/30/94 - add include for sysinfo call */
/* MMC */

extern     FILE *exec_fp[IO_ARRAY_SIZE];// this var is defined here.

// found in /vobs/ltx_mtp/mtplib/evxio_types.h
static SOCK_IPC *fdList [IO_ARRAY_SIZE] = { 0, // IO_UPDATE
                                            0, // IO_FLUSH
                                            0, // IO_TMSTDOUT
                                            0, // IO_TMSTDERR
                                            0, // IO_SUM
                                            0, // IO_WMAP
                                            0, // IO_CHAR
                                            0, // IO_EXTVALIDATION
                                            0, // IO_HWT
                                            0, // IO_DD
                                            0, // IO_D0
                                            // for EV_MAX_DLOG_FUNC
                                            0, 0, 0, 0, 0, 0, 0, 0, 0
                                          };

static     char testerName[MAX_SIM_NAME] = "";

/**************************************************************************/
/*-h- void init_exec_fp() 
 * 
 * 
 */
void init_exec_fp()
    {
    if (getenv("EV_TITLE_UNDERGROUND") != NULL)  {
       for (int ii = 0; ii < IO_ARRAY_SIZE; ii++)
          exec_fp[ii] = stderr;
    }
//     else
//     for (int ii = 0; ii < IO_ARRAY_SIZE; ii++)
//        exec_fp[ii] = NULL;
    }
    
int tocreate_datalog_fileptr( int the_datalog_index )
{
    int result = 0;
    result = UTLDatalogMethod::DatalogMethodInstalled(the_datalog_index);
    return result;
}

/**************************************************************************/
/*-h- void init_exec_out() 
 * 
 *    - initialize ghost output descriptors for dlog.
 */
    
void init_exec_out()
    {
    int ii=0;
    CONN_MSG connMsg;   memset( &connMsg, 0, sizeof( connMsg ));
    STS sts;
    
    connMsg.head = tr_sp->test_head;
    connMsg.type    = EV_IO_TYPE_DATAVIEWER;
    strncpy(testerName, tr_sp->tester_name, (MAX_SIM_NAME-1)); 
    
    if (getenv("EV_TITLE_UNDERGROUND") != NULL)
        return;
    for( ii = 0; ii < IO_ARRAY_SIZE; ii++)
        {
        if(( ii > IO_DD ) && ( tocreate_datalog_fileptr( ii - IO_D0 ) == 0 ))
            continue;

        // hnalband: SPR145566
	    if ((ii == IO_TMSTDOUT) || (ii == IO_TMSTDERR))
	        continue;

        fdList[ii] = new SOCK_IPC( testerName, eEvexecout, sts);
        if (!sts.ok())
            {
            fprintf ( stderr, "Unable to create a socket because %s\n",sts.msg());
            delete fdList[ii];
            fdList[ii] = NULL;
            continue;
            }
        
        connMsg.id = ii;        
        if (write(fdList[ii]->sid(),&connMsg, sizeof(connMsg)) < 0)
            {
            perror("write");
            sleep(5);
            exit(1);
            }
        }

    if (fdList[IO_UPDATE] != NULL) {
        exec_fp[IO_UPDATE] = fdopen(fdList[IO_UPDATE]->sid(),"w");
        setbuf(exec_fp[IO_UPDATE], NULL);
    }
    if (fdList[IO_FLUSH] != NULL) {
        exec_fp[IO_FLUSH] = fdopen(fdList[IO_FLUSH]->sid(),"w");
        setbuf(exec_fp[IO_FLUSH], NULL);
    }
    for (ii = IO_SUM; ii < IO_ARRAY_SIZE; ii++)
        {
        if (fdList[ii]!=NULL && fdList[ii]->sid() > 0)
            {
            exec_fp[ii] = fdopen(fdList[ii]->sid(),"w");
            setbuf(exec_fp[ii], NULL);
            }
        }
    }

/**************************************************************************/
/*-h- void ev_add_output()
 * 
 * 
 */
void ev_add_output()
    {
    int ii=0;
    CONN_MSG connMsg;   memset( &connMsg, 0, sizeof( connMsg ));
    STS sts;

    connMsg.head = tr_sp->test_head;
    connMsg.name[0] = 0;
    connMsg.type    = EV_IO_TYPE_DATAVIEWER;
    
    if (getenv("EV_TITLE_UNDERGROUND") != NULL)
        return;
    for( ii = IO_D0; ii < IO_ARRAY_SIZE; ii++)
        {
        if (exec_fp[ii] == NULL && fdList[ii]== NULL)
            {
            if( tocreate_datalog_fileptr( ii - IO_D0 ))
                {
                TR_DEBUG1(GHOST,BIT_10,0,"connect %d\n",ii);
                fdList[ii] = new SOCK_IPC( testerName, eEvexecout, sts);
                if (!sts.ok())
                    {
                    printf ("%s\n",sts.msg());
                    delete fdList[ii];
                    fdList[ii] = NULL;
                    continue;
                    }
                connMsg.id = ii;
        
                if (write(fdList[ii]->sid(),&connMsg, sizeof(connMsg)) < 0)
                    {
                    perror("write");
                    sleep(5);
                    exit(1);
                    }
                sleep(1);
                }  // else
            }
        }
    for( ii = IO_D0; ii < IO_ARRAY_SIZE; ii++)
        {
        if ((fdList[ii] != NULL) && (fdList[ii]->sid() > 0) && (exec_fp[ii] == NULL))
            {
            exec_fp[ii] = fdopen(fdList[ii]->sid(),"w");
            if (exec_fp[ii] != NULL)
                setbuf(exec_fp[ii], NULL);
            }
        }
    //fprintf(exec_fp[IO_UPDATE],"U"); // tell ev_exec_out to update output files, U is arbitrary
    }

// hnalband: SPR145566
int evtc_saved_stdout = -1, evtc_saved_stderr = -1;
/**************************************************************************/
/*-h- void unison_init_exec_out() 
 * 
 *    - initialize ghost output descriptors stdout and stderr.
 *    - dlog descriptors for utlrt will be done in init_exec_out.
 */
    
void unison_init_exec_out(const char *tester_name, int head)
{
    if (tester_name == NULL) {
	return;
    }

    int ii=0;
    CONN_MSG connMsg;   memset( &connMsg, 0, sizeof( connMsg ));
    STS sts;
    
    // connMsg.head = tr_sp->test_head;
    connMsg.head = head;  // only support 1 head.  utlinv doesn't have trsp
    connMsg.type    = EV_IO_TYPE_DATAVIEWER;
    strncpy(testerName, tester_name, (MAX_SIM_NAME-1)); 
    
    if (getenv("EV_TITLE_UNDERGROUND") != NULL)
        return;
    for( ii = 0; ii < IO_ARRAY_SIZE; ii++)
    {
        if(( ii > IO_DD ))
            continue;

	if ((ii != IO_TMSTDOUT) && (ii != IO_TMSTDERR))
	    continue;

        fdList[ii] = new SOCK_IPC( testerName, eEvexecout, sts);
        if (!sts.ok())
	{
            fprintf ( stderr, "Unable to create a socket because %s\n",sts.msg());
            delete fdList[ii];
            fdList[ii] = NULL;
            continue;
	}
        
        connMsg.id = ii;        
        if (write(fdList[ii]->sid(),&connMsg, sizeof(connMsg)) < 0)
	{
            perror("write");
            sleep(5);
            exit(1);
	}
    }
    
    TR_DEBUG0(GHOST,BIT_10,0,"done with connection\n");

    if(( fdList[IO_TMSTDOUT] != NULL ) && ( fdList[IO_TMSTDOUT]->sid() > 0 ))
    {
        evtc_saved_stdout = dup(1);
        //close(1); //dup2 will close it
        dup2( fdList[IO_TMSTDOUT]->sid(), 1 );
    }
    if(( fdList[IO_TMSTDERR] != NULL ) && ( fdList[IO_TMSTDERR]->sid() > 0 ))
    {
        evtc_saved_stderr = dup(2);
        //close(2);
        dup2( fdList[IO_TMSTDERR]->sid(), 2 );
    }
    setbuf(stdout,NULL);

    TR_DEBUG0(GHOST,BIT_10,0,"done with unison output\n");
}

/**************************************************************************/
/*-h- void close_exec_output() 
 * 
 * 
 */
void close_exec_output()
    {
    int ii = 0;
    
    if (getenv("EV_TITLE_UNDERGROUND") != NULL)
        return;

    //restore stdout and stderr
    //close(1);
    //close(2);
    if (evtc_saved_stdout >= 0)
        {
        dup2(evtc_saved_stdout, 1);
        close(evtc_saved_stdout);
        evtc_saved_stdout = -1;
        }
    if (evtc_saved_stderr >= 0)
        {
        dup2(evtc_saved_stderr, 2);
        close(evtc_saved_stderr);
        evtc_saved_stderr = -1;
        }
    for (ii = 0; ii < IO_ARRAY_SIZE; ii++)
        {
        if ( exec_fp[ii] != NULL)
          {
            fclose(exec_fp[ii]);
            exec_fp[ii] = NULL;
          }
        if ( fdList[ii] != NULL) {
            delete fdList[ii];
            fdList[ii] = NULL;
            }	
        }
    }

/**************************************************************************/
// This is a hidden function used by SUT / EUT programs to directly set datalog
// file streams. This is needed because there is no tester session in the SUT
// unit test framework.

extern bool LtxUnitTestProgram;
void ev_set_unit_test_exec_out(int io_index, FILE *fp)
    {
        if (LtxUnitTestProgram && (io_index >= 0) && (io_index < IO_ARRAY_SIZE))
          {
              exec_fp[io_index] = fp;
          }
    }


