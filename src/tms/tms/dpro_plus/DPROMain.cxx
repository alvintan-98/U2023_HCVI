//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Main body code for DPRO
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************
#if defined(TMS) && !defined(TMS_SIM)
#include <vxLib.h>
#include "VxWorks/ppc603/target/mcp750.dpro/evBoardStuff.hxx"
#endif

#include <stdio.h>
#include <math.h>
#include <target_name.h>

#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMSContext.hxx>
#include "DPROGlue.hxx"
#include "DPRO_lite.hxx"

#define CBANKSEL_BANKS 8

//#include <tms/DPRO_Interface.hxx>
#include <tms/dsp_supp_compiler.h>
#include <tms/dpro_compiler.h>
#include "dsp_rcv_capture.hxx"
#include "dsp_rcv_hw.hxx"
#include "dsp_rcv_task.hxx"
#include "dpro4_emu_setup.hxx"
#include "dpro4_emu_disp.hxx"
#include "dpro4_emu_hw.hxx"

//#define DEBUG_PREP_MSG

void DPROVersion(void);
char *DPROReleaseName(void);
char *DPROTesterType(void);
#ifndef TMS_SIM
int GetDPROBank(void);
#else
int GetDPROBank(char **argv);
#endif
void InitRegisters(void);
void dspRcvDispatch(evt_TMSActionPacket &rplyPkt, evt_TMSFunctionPacket *tmsfp);

EXPORT INT init_dpro4_emu_task(void);
int Dpro4EmuTaskID = 0;


#ifdef TMS_SIM

#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>

#define DPRO_LITE_SIM_MEM_SIZE ( 15 * 64 * 1024 )

char tester_name[257];
static char *DPROLiteSimMem = NULL;
static unsigned long dummy_location;
static int head = 0; //this will always be 0, no need to pass in -head <head>
static int Global_PinNumber = -1;
// dpro_cpm_table and dspRcvMode are declared in evBoardStuff.cxx in
// the hardware version
dpro_cpm_table_st *dpro_cpm_table = NULL;
boolean dspRcvMode = FALSE;  // this variable is otherwise declared in evBoardStuff.cxx
boolean DPRO4EmuMode=FALSE;    // this variable is otherwise declared in evBoardStuff.cxx
void ParseArgs( int argc, char **argv );
extern "C" void SigHandler( int signo );

#else  /* #ifdef TMS_SIM */

// Stub to make sure C++ doesn't mangle main
extern "C" { extern int DPROMain(int); }
extern "C" { extern int evDproVerbose; }
extern "C" { int TwoHeadedCapable = 1; }

#endif  /* #ifdef TMS_SIM */

boolean dsp_rcv_fault;    // Is there a fault to report
int dsp_rcv_fault_code;   // the fault code we wish to return to ev_exec
char fault_msg[256];      // string fault message


#if !defined(TMS_DEBUG) && !defined(TMS_NODEBUG)

extern int tms_function_debug;
int &dpro_function_debug = tms_function_debug;

#endif  /* #if !defined(TMS_DEBUG) && !defined(TMS_NODEBUG) */


static const char * DPRO4EmuErrStr =
                "\n\tdsp_receive functionality is unavailable when dpro_lite is in"
                "\n\tdpro4 compatibility mode.  Use 'initialize dsp_receive' to "
                "\n\treturn to 3GL+ mode";

//	#define DEBUG_CMD
//	#define DEBUG_MSG
//	#define DEBUG_MSG_1
//	#define DEBUG_ALL_DATA
//	#define DEBUG_MSG_2
//	#define DEBUG_MSG_3
//	#define DEBUG_STRUCTS
//	#define DEBUG_PACKET

// Code executed on startup
#if defined(TMS_SIM)                    /* simulator */
int main( int argc, char **argv)
#else                                   /* real TM */
int DPROMain(int head) // head 0 or 1
#endif
    {
    // Made this a variable so I could trigger it out for purify (using workshop)
    int loop_forever = 1;

    dsp_rcv_fault = FALSE;   // clear async fault flag
    dsp_rcv_fault_code = 0;  // clear code value

#ifdef VXWORKS
    //disable Power PC arithmetic exceptions
    vxMsrSet (vxMsrGet() & ~( _PPC_MSR_FE1 | _PPC_MSR_FE0));
    vxFpscrSet (0);
#endif /* #ifdef VXWORKS */

#ifdef TMS_SIM

    DPROLiteSimMem = (char*)malloc( DPRO_LITE_SIM_MEM_SIZE );
    if( !DPROLiteSimMem )
        return 2;

    //get the tester's name
    ParseArgs(argc, argv);

    HFLHIP.Write(0, gethostid() );

    if( signal( SIGINT, SigHandler ) == SIG_ERR )
        {
        fprintf( stderr, "Error: Couldn't catch SIGINT.\n" );
        exit(1);
        }
#endif /* #ifdef TMS_SIM */

#if !defined(TMS_DEBUG) && !defined(TMS_NODEBUG)
    // Disable Debug by Default
    tms_function_debug = 0;
    dpro_function_debug = 0;
#ifndef TMS_SIM
    evDproVerbose = 0;
#endif  /* #ifndef TMS_SIM */
#endif  /* #if !defined(TMS_DEBUG) && !defined(TMS_NODEBUG) */

#ifndef TMS_SIM

    //// Identify the built version
    //if( !head )
    //    {
    //    DPROVersion();
    //    }

    // Find out which dpro bank we are
    dpro_bank = GetDPROBank();

#else  /* #ifndef TMS_SIM */

    // Identify the built version (debug only)
    if (dpro_function_debug)
        DPROVersion();

    // Find out which dpro bank we are
    dpro_bank = GetDPROBank(argv);

#endif  /* #ifndef TMS_SIM */

    //printf("DPRO bank: %d\n", dpro_bank);

    // Initialize the board registers
    InitRegisters();

    // Initialize the Calc block code
    InitPatternMem(1); 
    InitPatternMem(2);

    // Initialize the 3GL+ compiler
    ClearDproError();
    InitDproPinGroups( NULL );
    SetCurrDproHead( ( head == 1 ) ? 2 : 1 );

    resetPrepState(FULL_RESET);  // reset CPM and state preparedness stuff
    resetSelections();           // clear out any selected captures

#ifdef VXWORKS
    /* set round-robin quantum (0 = disable) */
    //kernelTimeSlice (0); // parameter = number of ticks
#endif /* VXWORKS */
    
    /* spawn an execute_calc task, if one not already running */
    if (executeCalcTaskID <= 0)
        {
        //printf("Calling InitExecuteCalcTask()\n");
        executeCalcTaskID = InitExecuteCalcTask();
        if (executeCalcTaskID != -1)
            {
#ifdef TMS_DEBUG      
            printf("InitExecuteCalcTask() successful. ID = %d\n", executeCalcTaskID);
#endif /** TMS_DEBUG **/
            }
        else
            {
#ifdef VXWORKS
            printf("Warning: InitExecuteCalcTask() failed.\n");
#endif /* VXWORKS */
            }
        }

    /* spawn dpro4 emu task, if one not already running */
    if (Dpro4EmuTaskID <= 0)
        {
#ifdef TMS_DEBUG      
        printf("Calling init_dpro4_emu_task()\n");
#endif /** TMS_DEBUG **/
        Dpro4EmuTaskID = init_dpro4_emu_task();
        if (Dpro4EmuTaskID != -1)
            {
#ifdef TMS_DEBUG      
            printf("init_dpro4_emu_task() successful. ID = %d\n", Dpro4EmuTaskID);
#endif /** TMS_DEBUG **/
            }
        else
            {
#ifdef VXWORKS
            printf("Error: init_dpro4_emu_task() failed.\n");
#endif /* VXWORKS */
            }
        }

    // Open the transport layer
    evt_TMSTransport transport;

    // Set the transport layer to respond to the proper head
    transport.SetHead(head);

    while (loop_forever)
        {
        // Make sure the transport is open
        transport.Open();

        // If we're open, read in packets
        while (transport.IsOpen())
            {
            // Note: This scope IS here for a purpose, do not remove it.
                {
                evt_TMSActionPacket actp(dspRcvDispatch);

                // Loop till we have packets
                while (!actp.Number())
                    {
                    actp.Receive();
                    }
                }
            }
        }

    return 1;
    }


void DPROVersion()
    {
    // Identify the built version
    printf(
           "\nDPRO Lite code driver:\n  Build ID:   %s\n  Build Time: %s\n",
           BUILD_ID, BUILD_TIME );
    }



#include <ctype.h>


void dspRcvDispatch(evt_TMSActionPacket &rplyPkt, evt_TMSFunctionPacket *tmsfp)
    {
    DataHeader3GLP *pPkt = (DataHeader3GLP *)(((char*)tmsfp) + sizeof(void*));
    int pktLgth;

#ifdef  DEBUG_MSG
    printf( "\n     ############### DPRO #%d ###########################\n", dpro_bank );
#endif

    int  pktClass = pPkt->packetClass;
    int  funcNum  = pPkt->function;
    int  siteInfo = pPkt->siteInfo;     // sites start at 0 (note start at 1 in Ev_exec)
    int  status   = pPkt->status;
    int  msgLgth  = pPkt->msgLength;
    char *pMsg    = (((char *)tmsfp) + sizeof(void*)) + DataHdr3GLPSz;
    char replyBuff[ 256 ];
    pktLgth = msgLgth + DataHdr3GLPSz;

#ifdef DEBUG_MSG
    printf ( "     Pkt %d : function %d : len %d : site %x : status %d\n", 
             pktClass, funcNum, pktLgth, siteInfo, status );
#endif
#ifdef  DEBUG_PACKET
    char *pHere = (((char *)tmsfp) + sizeof(void*));
    int  msgSize = ( pktLgth > 80 ) ? 80 : pktLgth;
    for ( int idx = 0; idx < msgSize; idx++, pHere++ )
        {
        printf( "   idx %2d :  %3d  %3x  %c\n", idx, *pHere, *pHere, isprint( *pHere ) ? *pHere : '-' );
        }
#endif

    // Before we act on new command, check if we've had any "asynchronous" faults that we
    // need to report back to ev_exec.  (ie: faults we set due to some hardware response
    // rather than due to a command sent to us)
    // If a fault did occur, we just set the reply here and bail out as if
    // the fault was generated by the command just sent to us.  This is unfortunately necessary
    // because there is no way for the dpro to otherwise report these errors back to ev_exec.

    switch ( funcNum )	// using a switch so other cases can be easily reset only if identified
        {
	    // if the attempt is being made to clear the DPRO, clear it
	    // ignore any previous errors because they may not have even occurred 
	    // during this loading of the program : SPR# 94640
        case DSP_Rcv_clear_errors:
            {
	    dsp_rcv_fault = FALSE;
	    dsp_rcv_fault_code = 0;
	    memset ( fault_msg, 0, sizeof( fault_msg ) );
            break;
            }
	default :
	    {
	    if (dsp_rcv_fault)
		{
		sprintf(replyBuff, "Asynchronous fault occurred : %s", fault_msg);
		printf("%s\nfault code %d\n", replyBuff, dsp_rcv_fault_code );
		ReturnStatus(rplyPkt, funcNum, (ev_DSP_Rcv_status)dsp_rcv_fault_code, replyBuff);
		dsp_rcv_fault = FALSE;  // reset the error condition
		dsp_rcv_fault_code = 0;
		return;
		}
	    }
	}

    // All commands in here are 3GL+ commands, so put us into dspRcvMode
    dspRcvMode = TRUE;

    status = EV_DSP_RCV_SUCCESS;
    switch ( funcNum )
        {
        case DSP_Rcv_clear_errors:
            {
#ifdef  DEBUG_CMD
            printf( "     >>>>> Cmd : ClearErrors()\n" );
#endif
            ClearDproError();
            break;
            }

        case DSP_Rcv_prepare_thread:
            {
            ThreadPinGroupCapt *pThrdInfo = (ThreadPinGroupCapt *)pMsg;

#ifdef  DEBUG_CMD
            printf("     >>>>> Cmd : PrepareThread( %#08x, %#08x )\n", pThrdInfo->seq_id, pThrdInfo->thrd_id);
#endif

            DBG_PREP(printf("Prepare thread Info :   seq %#08x  thrd %#08x  : num %d\n", 
                            pThrdInfo->seq_id, pThrdInfo->thrd_id, pThrdInfo->numCaptures));

            if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                {
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                return;
                }

            ReleaseMem((void **)(&cur_state.PrepareCapList));
            cur_state.PrepareCapList = (ThreadPinGroupCapt *)malloc(sizeof(ThreadPinGroupCapt) +
                                        (pThrdInfo->numCaptures - 1)*sizeof(PinGroupCapture));
            if (cur_state.PrepareCapList == (ThreadPinGroupCapt *)NULL)
                {
                sprintf(replyBuff, "\n\tWhile doing prepare_thread(%#08x, %#08x)\n\tunable to alloc thread capture memory", 
                        pThrdInfo->seq_id, pThrdInfo->thrd_id);
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_MEMORY, replyBuff);
                return;
                }

            // copy the struct from pMsg to our global version to preserve the data in case we need to re-prepare
            *(cur_state.PrepareCapList) = *pThrdInfo;   // struct copy (includes first capture)
            for (int loop = 1; loop < pThrdInfo->numCaptures; loop++)
                {
                cur_state.PrepareCapList->pinGrpCapt[loop] = pThrdInfo->pinGrpCapt[loop];
                }
#ifdef  DEBUG_PREP_MSG
            printf("  Selected captures to prepare:\n");
            for (int idx = 0; idx < pThrdInfo->numCaptures; idx++)
                {
                printf("       %d :  %s:%s : %s\n", 
                       idx + 1, pThrdInfo->pinGrpCapt[idx].pinGroup, pThrdInfo->pinGrpCapt[idx].captName, 
                       pThrdInfo->pinGrpCapt[idx].measMode ? "DVM/Mux" : "Std"  );
                }
            printf("\n");
#endif  /* DEBUG_PREP_MSG */

            // Now, prepare the selected thread/captures
            // we're using FALSE for strict_setup because prepare at this time does not
            // require all the pattern info to be present here, so we this will force those errors
            // to be ignored and set the NeedRePrepare flag if necessary
            if (PrepareThreadCaptures(cur_state.PrepareCapList, rplyPkt, FALSE) == FALSE)
                {
                return;  // replyPkt is set inside PrepareThreadCaptures, so just return here
                }

            break;
            }

        case DSP_Rcv_run_seq_thread:
            {
            ThreadPinGroupCapt *pThrdInfo = (ThreadPinGroupCapt *)pMsg;

#ifdef  DEBUG_CMD
            printf("     >>>>> Cmd : RunSeqThread( %#08x, %#08x )\n", pThrdInfo->seq_id, pThrdInfo->thrd_id );
#endif

            DBG_PREP(printf("RunSeqThread Info :   seq %#08x  thrd %#08x  : num %d\n", 
                            pThrdInfo->seq_id, pThrdInfo->thrd_id, pThrdInfo->numCaptures ));

            if (DPRO4EmuMode)
                {
                if (need_connect_retry)  // if we need to try to do "connect" again
                    {
                    // do retry, bail out if retry fails
                    if (dpro4_emu_retry_connect(rplyPkt) == FALSE)
                        {
#ifndef TMS_SIM
                        // clear out CPM to ensure no half-baked captures occur
                        resetCPM(FULL_RESET);
#endif

                        return;  // replyPkt with error msg is set inside PrepareThreadCaptures, so just return here
                        }
                    }

#ifndef TMS_SIM
                if (dpro4LoadCPM(pThrdInfo, rplyPkt) == FALSE)
                    {
                    return;  // replyPkt with error msg is set inside PrepareThreadCaptures, so just return here
                    }
#endif
                }
            else
                {
                // check thread that's running against the one that was prepared and UNprepare if not match
                if ((cur_state.PrepareCapList != (ThreadPinGroupCapt *)NULL) &&
                    (cur_state.PrepareCapList->seq_id == pThrdInfo->seq_id) &&
                    (cur_state.PrepareCapList->thrd_id == pThrdInfo->thrd_id))
                    {
                    // See if we think we're prepared, but need to re-prepare becuause of changes
                    if ((cur_state.PrepareDone == TRUE) && (cur_state.NeedRePrepare == TRUE))
                        {
                        DBG_PREP(printf("NeedRePrepare set - calling PrepareThreadCaptures\n"));
                        // rerun the previous prepare, with TRUE strict_setup because at this time, all
                        // the required pattern info must be present and we should fault if not.
                        if (PrepareThreadCaptures(cur_state.PrepareCapList, rplyPkt, TRUE) == FALSE)
                            {
                            return;  // replyPkt is set inside PrepareThreadCaptures, so just return here
                            }
                        cur_state.NeedRePrepare = FALSE;
                        }
                    else
                        {
                        DBG_PREP(printf("We're prepped and ready to go!\n"));
                        }
                    }
                else  // some thread we haven't selected/prepared for is running
                    {
                    // Note this is not an error condition, the user is just running some
                    // other pattern than the one we've prepped.  We must clear out our prep
                    // state so we don't get any bogus strobes/inbterrupts during this pattern.
                    DBG_PREP(printf("Pattern running that we haven't selected/prepared for, clearing prep state\n"));

                    resetPrepState(FAST_RESET);
                    resetSelections();           // clear out any selected captures
                    }
                }
            break;
            }

        case DSP_Rcv_set_int_variable:
        case DSP_Rcv_read_int_variable:
        case DSP_Rcv_set_flt_variable:
        case DSP_Rcv_read_flt_variable:
        case DSP_Rcv_set_dbl_variable:
        case DSP_Rcv_read_dbl_variable:
            {
            char *pinGroupName = pMsg;
            char  varExpr[256];

            if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                {
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                return;
                }

            ClearDproError();
            // look for the ending space character
            char *pchar   = strchr( pinGroupName, '#' );
            if ( NULL == pchar )
                {
                sprintf( replyBuff, "Error : Invalid format for Pin Group name : '%s'\n", pinGroupName );
                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                return;
                }
            *pchar = '\0';      // null terminate
            pchar++;

            // need to establish pin group
            PtrDproPG pCurrPG = GetDproPinGroup( pinGroupName );
            if ( NULL == pCurrPG )
                {
                sprintf( replyBuff, "Error : Pin Group '%s' does not exist !!\n", pinGroupName );
                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                return;
                }

            // need to establish site before looking for variable
            if ( ( siteInfo < 0 ) || ( siteInfo >= MAX_SITES ) )
                {
                sprintf( replyBuff, "    Invalid site number %d\n", siteInfo );
                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_SITE, replyBuff );
                return;
                }
            dpro_current_site = siteInfo;       // sets the site globally
            PtrDproPatrn  pCurrPat = GetCurrDproPatrn();

            char *pTerm = strchr( pchar, ';' );
            if ( NULL == pTerm )
                {
                sprintf( replyBuff,  "Error : Pin Group '%s' : Variable syntax '%s'\n", pinGroupName, pchar );
                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_VAR, replyBuff );
                return;
                }
            *(pTerm + 1) = '\0';    // null terminate the variable string

            memset( varExpr, 0, sizeof( varExpr ) );
            strcpy( varExpr, pchar );

            pchar = pTerm + 2;
            //advance pointer to the next 4 bytes boundary(LWORD)
            if ( ((int)pchar) & 3 )
                pchar += (4 - ((int)pchar) & 3);
            
            switch( funcNum )
                {
                case DSP_Rcv_set_flt_variable:
                    {
                    long  numDataPts = *((LWORD *)pchar);
                    pchar += 4;
                    FLOAT *pFData = (FLOAT *)pchar;
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : SetFltVariable ( %s, %s )\n", pinGroupName, varExpr );
#endif
#ifdef DEBUG_MSG_1
                    printf( "     Number of data pts : %d\n", numDataPts );
#endif
#ifdef DEBUG_MSG_2

					int  numPts = ( numDataPts > 100 ) ? 100 : numDataPts;
                    for ( int idx = 0; idx < numPts; idx++ )
                        {
                        printf( "         Val #%2d : %.5g : %x\n", idx + 1, 
								*(pFData + idx), *(unsigned int *)(pFData + idx));
                        }
                    printf( "\n" );
#endif
                    boolean ok = SetDproVariable( dpro_current_site, varExpr, pFData, numDataPts, DV_FLOAT_VAR );
                    if ( ! ok )
                        {
                        sprintf( replyBuff, "   While setting var '%s' : %s\n", varExpr, GetDproError() );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_VAR, replyBuff );
                        return;
                        }
                    break;
                    }

                case DSP_Rcv_set_int_variable:
                    {
                    long  numDataPts = *((LWORD *)pchar);
                    pchar += 4;
                    LWORD *pIData = (LWORD *)pchar;
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : SetIntVariable ( %s, %s )\n", pinGroupName, varExpr );
#endif
#ifdef DEBUG_MSG_1
                    printf( "     Number of data pts : %d\n", numDataPts );
#endif
#ifdef DEBUG_MSG_2
                    int  numPts = ( numDataPts > 100 ) ? 100 : numDataPts;
                    for ( int idx = 0; idx < numPts; idx++ )
                        {
                        printf( "         Val #%2d : %6d\n", idx + 1, *(pIData + idx) );
                        }
                    printf( "\n" );
#endif
                    boolean ok = SetDproVariable( dpro_current_site, varExpr, pIData, numDataPts, DV_INTEG_VAR );
                    if ( ! ok )
                        {
                        sprintf( replyBuff, "   While setting var '%s' : %s\n", varExpr, GetDproError() );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_VAR, replyBuff );
                        return;
                        }
                    break;
                    }

                case DSP_Rcv_set_dbl_variable:
                    {
                    long  numDataPts = *((LWORD *)pchar);
                    pchar += 4;
                    DOUBLE *pDData = (DOUBLE *)pchar;
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : SetDblVariable ( %s, %s )\n", pinGroupName, varExpr );
#endif
#ifdef DEBUG_MSG_1
                    printf( "     Number of data pts : %d\n", numDataPts );
#endif
#ifdef DEBUG_MSG_2
                    int  numPts = ( numDataPts > 100 ) ? 100 : numDataPts;
                    for ( int idx = 0; idx < numPts; idx++ )
                        {
                        printf( "         Val #%2d : %.5f\n", idx + 1, *(pDData + idx) );
                        }
                    printf( "\n" );
#endif
                    boolean ok = SetDproVariable( dpro_current_site, varExpr, pDData, numDataPts, DV_DOUBLE_VAR );
                    if ( ! ok )
                        {
                        sprintf( replyBuff, "   While setting var '%s' : %s\n", varExpr, GetDproError() );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_VAR, replyBuff );
                        return;
                        }
                    break;
                    }

                case DSP_Rcv_read_flt_variable:
                case DSP_Rcv_read_int_variable:
                case DSP_Rcv_read_dbl_variable:
                    {
                    VOID   *pVData;
                    LCOUNT  numDataPts;
                    WORD    dataType;
                    DataHeader3GLP  *pDproAction;
                    char *pTmsMsg;
                    LWORD  *pNext;
                    int  idx;

                    pVData = GetDproVariable( dpro_current_site, varExpr, &numDataPts, &dataType );
                    if (numDataPts==0)
                        {
                        sprintf( replyBuff, "   While getting var '%s' : %s\n", varExpr, GetDproError() );
                        printf("%s", replyBuff);
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_VAR, replyBuff );
                        return;
                        }

                    switch ( funcNum )
                        {
                        case DSP_Rcv_read_flt_variable:
						{
                            FLOAT  *pFData = (FLOAT *)pVData;;
#ifdef  DEBUG_CMD
                            printf( "     >>>>> Cmd : ReadFltVariable ( %s, %s )\n", pinGroupName, varExpr );
#endif
#ifdef DEBUG_MSG_1
                            printf( "     Number of data pts : %d  : Data type %d\n", numDataPts, dataType );
#endif
#ifdef DEBUG_MSG_2
                            int  numPts = ( numDataPts > 100 ) ? 100 : numDataPts;
#endif
                            pktLgth = DataHdr3GLPSz+(numDataPts*sizeof(FLOAT))+(2*sizeof(LWORD))+1;
                            pTmsMsg = (char *)malloc( pktLgth );
                            pDproAction = (DataHeader3GLP *)pTmsMsg;

                            //  create an action packet which executes a module
                            memset( pTmsMsg, 0, pktLgth );
                            pDproAction->packetClass = dspRcvPktClass;
                            pDproAction->function    = DSP_Rcv_read_flt_variable;
                            pDproAction->siteInfo    = dpro_current_site;
                            pDproAction->status      = 0;
                            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;
                            pNext = (LWORD *)(pTmsMsg + DataHdr3GLPSz);

                            *pNext = (LWORD)dataType;  // of type float
                            pNext++;
                            *pNext = numDataPts;        // how many data points
                            pNext++;

                            for ( idx = 0; idx < numDataPts; idx++ )
							{
									*(((FLOAT *)pNext) + idx) = *(pFData + idx );
#ifdef DEBUG_MSG_2
                            	if ( idx < numPts )
                                {
									printf( "        Val #%2d : %.5g : %8x\n", 
										idx + 1, *(pFData + idx), (unsigned int)(*(pFData + idx)) );
                                }
#endif
							}
                            break;
						}

                        case DSP_Rcv_read_int_variable:
                            {
                            LWORD  *pIData = (LWORD *)pVData;;
#ifdef  DEBUG_CMD
                            printf( "     >>>>> Cmd : ReadIntVariable ( %s, %s )\n", pinGroupName, varExpr );
#endif
#ifdef DEBUG_MSG_1
                            printf( "     Number of data pts : %d  : Data type %d\n", numDataPts, dataType );
#endif
#ifdef DEBUG_MSG_2
                            int  numPts = ( numDataPts > 100 ) ? 100 : numDataPts;
                            for ( idx = 0; idx < numPts; idx++ )
                                {
                                printf( "        Val #%2d : %6d\n", idx + 1, *(pIData + idx) );
                                }
                            printf( "\n" );
#endif
                            pktLgth = DataHdr3GLPSz+(numDataPts*sizeof(LWORD))+(2*sizeof(LWORD))+1;
                            pTmsMsg = (char *)malloc( pktLgth );
                            pDproAction = (DataHeader3GLP *)pTmsMsg;

                            //  create an action packet which executes a module
                            memset( pTmsMsg, 0, pktLgth );
                            pDproAction->packetClass = dspRcvPktClass;
                            pDproAction->function    = DSP_Rcv_read_int_variable;
                            pDproAction->siteInfo    = dpro_current_site;
                            pDproAction->status      = 0;
                            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;
                            pNext = (LWORD *)(pTmsMsg + DataHdr3GLPSz);

                            *pNext = (LWORD)dataType;  // of type integer
                            pNext++;
                            *pNext = numDataPts;        // how many data points
                            pNext++;

                            for ( idx = 0; idx < numDataPts; idx++ )
                                {
                                *(pNext + idx) = *(pIData + idx );
                                }
                            break;
                            }

                        case DSP_Rcv_read_dbl_variable:
                            {
                            DOUBLE  *pDData = (DOUBLE *)pVData;;
#ifdef  DEBUG_CMD
                            printf( "     >>>>> Cmd : ReadDblVariable ( %s, %s )\n", pinGroupName, varExpr );
#endif
#ifdef DEBUG_MSG_1
                            printf( "     Number of data pts : %d  : Data type %d\n", numDataPts, dataType );
#endif
#ifdef DEBUG_MSG_2
                            int  numPts = ( numDataPts > 100 ) ? 100 : numDataPts;
                            for ( idx = 0; idx < numPts; idx++ )
                                {
                                printf( "        Val #%2d : %.5f : %8x\n", 
										idx + 1, *(pDData + idx), (unsigned int)(*(pDData + idx)) );
                                }
                            printf( "\n" );
#endif
                            pktLgth = DataHdr3GLPSz+(numDataPts*sizeof(DOUBLE))+(2*sizeof(LWORD))+1;
                            pTmsMsg = (char *)malloc( pktLgth );
                            pDproAction = (DataHeader3GLP *)pTmsMsg;

                            //  create an action packet which executes a module
                            memset( pTmsMsg, 0, pktLgth );
                            pDproAction->packetClass = dspRcvPktClass;
                            pDproAction->function    = DSP_Rcv_read_dbl_variable;
                            pDproAction->siteInfo    = dpro_current_site;
                            pDproAction->status      = 0;
                            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;
                            pNext = (LWORD *)(pTmsMsg + DataHdr3GLPSz);

                            *((LWORD *)pNext) = (LWORD)dataType;  // of type double
                            pNext++;
                            *((LWORD *)pNext) = numDataPts;     // how many data points
                            pNext++;

                            for ( idx = 0; idx < numDataPts; idx++ )
                                {
                                *(((DOUBLE *)pNext) + idx) = *(pDData + idx );
                                }
                            break;
                            }
                        default :
                            break;
                        }
#ifdef  DEBUG_PACKET
                    char *pHere = (char *)pTmsMsg;
                    int  msgSize = ( pktLgth > 100 ) ? 100 : pktLgth;
                    for ( idx = 0; idx < msgSize; idx++, pHere++ )
                        {
                        printf( "   idx %2d :  %3d  %3x  %c\n", 
                                idx, *pHere, *pHere, isprint( *pHere ) ? *pHere : '-' );
                        }
#endif  /* #ifdef  DEBUG_PACKET */
                    rplyPkt.Add ( (DataHeader3GLP *)pTmsMsg );
                    free( pTmsMsg );
                    return;
                    }
                default:
                    break;
                }
            break;
            }

        case DSP_Rcv_execute_calc:
            {
            char *pinGroupName = pMsg;

            if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                {
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                return;
                }

            // look for the ending space character
            char *pchar   = strchr( pinGroupName, '#' );
            if ( NULL == pchar )
                {
                sprintf( replyBuff, "Error : Invalid format for Pin Group name : '%s'\n", pinGroupName );
                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                return;
                }
            *pchar = '\0';      // null terminate
            pchar++;

            PtrDproPG pCurr = GetDproPinGroup(pinGroupName);
            if (NULL == pCurr)
                {
                sprintf(replyBuff, "Error : Pin Group '%s'does not exist !!\n", pinGroupName);
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff);
                return;
                }

            char *calcName = pchar;

#ifdef  DEBUG_CMD
            printf("     >>>>> Cmd : ExecuteCalc ( %s, %s )\n", pinGroupName, calcName);
#endif

            CALC_QUEUE_REQ *pReq = (CALC_QUEUE_REQ *)malloc(sizeof(CALC_QUEUE_REQ));
            if (pReq == (CALC_QUEUE_REQ *)NULL)
                {
                sprintf(replyBuff, "Error : allocating memory for a CALC_QUEUE_REQ\n");
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_MEMORY, replyBuff);
                return;
                }

            if ((siteInfo >= 0) && (siteInfo < MAX_SITES))
                {
                dpro_current_site = siteInfo;

                PtrCalcObj pCalc = GetDproCalcByName(calcName);
                if (!pCalc)//Can't find Calc name, the user may use capture
                    {      //name instead.
                    //Look for capture name
                    PtrCaptObj pCapt=(PtrCaptObj)GetDproModObj(NULL, O_CAPTURE, (char *)calcName);
                    if (!pCapt) //Couldn't find either calc name or capture name
                        {       //with this name
                        sprintf(replyBuff, "Error : Can't find either Calc or Capture with name '%s'\n", calcName);
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_CALC_CAPT, replyBuff);
                        free(pReq);
                        return;
                        }
                    
                    if ((pCapt->calcName != (char *)NULL) && (*pCapt->calcName != '\0'))
                        {
                        pCalc = GetDproCalcByName(pCapt->calcName);
                        if (!pCalc)
                            {
                            sprintf(replyBuff, "Error : can't find calc name from capture name '%s'\n", pCapt->calcName);
                            ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_CALC_CAPT, replyBuff);
                            free(pReq);
                            return;
                            }
                        }
                    else // capture has no calc name associated with it!
                        {
                        sprintf(replyBuff, "Error: no calc name listed for specified capture\n");
                        // no calcname listed for this capture
                        ReturnStatus(rplyPkt, funcNum,EV_DSP_RCV_BAD_CALC , replyBuff);
                        free(pReq);
                        return; 
                        }
                    }
                pCalc->inProgress = TRUE;
                pCalc->complete = FALSE;

                pReq->pCalc = pCalc;

#ifdef VXWORKS
                DBG_TASK(printf(">>>queueing calc: '%s'  (site %d)\n", pReq->pCalc->name, dpro_current_site));

                if (msgToExecCalcQID)
                    {
                    //printf("queuing up calc for execution\n");
                    if (msgQSend(msgToExecCalcQID, (char *) &(pReq), sizeof(CALC_QUEUE_REQ *),
                                 NO_WAIT, MSG_PRI_NORMAL) == ERROR)
                        {
                        printf ("ERROR: DSP_Rcv_execute_calc:msgQSend failed\n");
                        }
                    }
                else
#endif /* VXWORKS */
                    {
                    DBG_TASK(printf("executing calc directly\n"));

                    BOOL ok = ExecCalcObj(pCalc);
                    if (!ok)
                        {
                        sprintf(replyBuff, "\n\tWhile executing calc '%s' :\n\t%s\n", calcName, GetDproError());
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_CALC, replyBuff);

                        pCalc->inProgress = FALSE;
                        pCalc->complete = FALSE;
                        free(pReq);
                        return;
                        }

                    pCalc->inProgress = FALSE;
                    pCalc->complete = TRUE;

                    free(pReq);
                    }
                }
            else  // bad site num
                {
                sprintf(replyBuff, "    Invalid site number %d\n", siteInfo);
                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_SITE, replyBuff);
                free(pReq);
                return;
                }

            break;
            }

        case DSP_Rcv_module_load:
        case DSP_Rcv_set_capture:
        case DSP_Rcv_set_pin_group_pins:
        case DSP_Rcv_add_capture_event:
        case DSP_Rcv_add_bank_sw_event:
        case DSP_Rcv_add_end_capture:
        case DSP_Rcv_wait_for_capture:
        case DSP_Rcv_wait_for_calc:
            {
            char *pinGroupName = pMsg;

            // look for the ending space character
            char *pchar   = strchr( pinGroupName, '#' );
            if ( NULL == pchar )
                {
                sprintf( replyBuff, "Error : Invalid format for Pin Group name : '%s'   (dpro%d)\n",
                         pinGroupName, dpro_bank);
                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                return;
                }
            *pchar = '\0';      // null terminate
            pchar++;

            // get pin group, create if it doesn't exist
            PtrDproPG pCurrPG = GetDproPinGroup(pinGroupName);

            if (pCurrPG == (PtrDproPG)NULL)
                {
                if (!AddDproPinGroup(pinGroupName))
                    {
                    sprintf( replyBuff, "\tError while trying to add Pin Group '%s' to DPRO   (dpro%d)\n",
                             pinGroupName, dpro_bank);
                    ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                    return;
                    }
                else
                    {
                    pCurrPG = GetDproPinGroup(pinGroupName);  // get PG ptr now that we've added it

                    if (pCurrPG == (PtrDproPG)NULL)  // paranoia check that it exists now
                        {
                        sprintf(replyBuff, "Error : Pin Group '%s' does not exist !!   (dpro%d)\n",
                                pinGroupName, dpro_bank);
                        printf("%s", replyBuff);
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff);
                        return;
                        }
                    }
                }

            switch (funcNum)
                {
                case DSP_Rcv_wait_for_capture:
                    {
                    char  *captName = pchar;
                    ev_DSP_Rcv_status wstatus = EV_DSP_RCV_SUCCESS;
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : WaitForCapture ( %s, %s )\n", pinGroupName, captName );
#endif
                    if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                        {
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                        return;
                        }

                    int  activeSites = GetActiveSitesWr();
                    dpro_current_site = siteInfo;

                    if ( activeSites & ( 1 << dpro_current_site ) )
                        {
                        LWORD firstPin = *(pCurrDPG->pPinList + ( dpro_current_site * pCurrPG->numPins ));
                        int   pin_bank = firstPin / EV_PINS_PER_DPRO;
#ifdef DEBUG_MSG_1
                        printf( "   site %d : dpro_bank %d : pin_bank %d : first pin %3d \n",
                                dpro_current_site + 1, dpro_bank, pin_bank, firstPin );
#endif  /* #ifdef  DEBUG_MSG_1 */
                        if ( dpro_bank == pin_bank )
                            {
                            PtrCaptObj pCapt=(PtrCaptObj)GetDproModObj(NULL, O_CAPTURE, (char *)captName);
                            if ( NULL == pCapt )
                                {
                                wstatus = EV_DSP_RCV_BAD_CAPTURE;    // could not find the capture
                                }
                            else
                                {
#ifdef TMS_SIM
                                wstatus = EV_DSP_RCV_SUCCESS;  // sim always returns success/done
#else  /* #ifdef TMS_SIM */
                                if (pCurrPG->bank_enabled == TRUE)
                                    {
                                    wstatus = !(pCapt->running) ? EV_DSP_RCV_SUCCESS :
                                        EV_DSP_RCV_CAPTURE_NOT_DONE;
                                    }
                                else  // this PG isn't active on this dpro bank
                                    {
                                    /*
                                    ** if PG isn't enabled on this bank, just say capture is done
                                    ** so we don't timeout on it
                                    */
                                    wstatus = EV_DSP_RCV_CAPTURE_NOT_ACTIVE;
                                    }
#endif  /* #ifdef TMS_SIM */
                                }
                            }
                        else  // site is not on this dpro bank
                            {
                            wstatus = EV_DSP_RCV_CAPTURE_NOT_ACTIVE;
                            }
                        }
                    else
                        {
                        wstatus = EV_DSP_RCV_BAD_SITE;   // this site is not active
                        }

                    pktLgth = DataHdr3GLPSz;
                    char *pTmsMsg = (char *)malloc( pktLgth );
                    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

                    //  create an action packet which executes a module
                    memset( pTmsMsg, 0, pktLgth );
                    pDproAction->packetClass = dspRcvPktClass;
                    pDproAction->function    = DSP_Rcv_wait_for_capture;
                    pDproAction->siteInfo    = dpro_current_site;
                    pDproAction->status      = wstatus;
                    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

                    rplyPkt.Add ( (DataHeader3GLP *)pTmsMsg );
                    free( pTmsMsg );

                    return;
                    }

                case DSP_Rcv_wait_for_calc:
                    {
                    char  *calcExpr = pchar;
                    char  *modName  = NULL;
                    char  *calcName = NULL;
                        
                    ev_DSP_Rcv_status wstatus = EV_DSP_RCV_SUCCESS;
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : WaitForCalc ( %s, %s )\n", pinGroupName, calcExpr );
#endif
                    if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                        {
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                        return;
                        }

                    pchar = strchr( pchar, ':' );
                    if ( pchar )
                        {
                        *pchar   = '\0';
                        modName  = calcExpr;
                        calcName = pchar + 1;
                        }
                    else
                        {
                        calcName = calcExpr;
                        }
#ifdef DEBUG_MSG_1
                    printf("     calc :  modName '%s' : calcName '%s'\n",
                           modName ? modName : "<none>", calcName);
#endif  /* #ifdef  DEBUG_MSG_1 */
                    int  activeSites = GetActiveSitesWr();
                    dpro_current_site = siteInfo;
                    if ( activeSites & ( 1 << dpro_current_site ) )
                        {
                        LWORD firstPin = *(pCurrDPG->pPinList + ( dpro_current_site * pCurrPG->numPins ));
                        int   pin_bank = firstPin / EV_PINS_PER_DPRO;
#ifdef DEBUG_MSG_1
                        printf( "   site %d : dpro_bank %d : pin_bank %d : first pin %3d \n",
                                dpro_current_site + 1, dpro_bank, pin_bank, firstPin );
#endif  /* #ifdef  DEBUG_MSG_1 */
                        if ( dpro_bank == pin_bank )
                            {
                            PtrCalcObj  pCalc = GetDproCalc( modName, calcName );
                            if (pCalc == NULL)  // if no calc by that name, see if it's a capture name
                                {
                                //printf("calc not found - checking if name matches a capture\n");
                                PtrCaptObj pCapt = (PtrCaptObj)GetDproModObj(NULL, O_CAPTURE, (char *)calcName);
                                if (pCapt == NULL)
                                    {
                                    printf("Error: no matching calc or capture name found\n");
                                    wstatus = EV_DSP_RCV_BAD_CALC;   // could not find a calc or capture name
                                    }
                                else  // found capture matching given calc name
                                    {
                                    //printf("%s is a capture name, looking up associated calc (if any)\n", calcName);
                                    if ((pCapt->calcName != (char *)NULL) && (*pCapt->calcName != '\0'))
                                        {
                                        PtrCalcObj pCaptCalc = GetDproCalcByName(pCapt->calcName);
                                        if (pCaptCalc !=  NULL)
                                            {
                                            //printf("For capture '%s', calc_name = '%s'\n",
                                            //       pCapt->name, pCapt->calcName);
#ifdef DEBUG_MSG_1
                                            printf("calc found, returning wstatus for site %d\n", dpro_current_site);
#endif
#ifdef TMS_SIM
                                            wstatus = EV_DSP_RCV_SUCCESS;  // sim always returns success/done
#else  /* TMS_SIM */
                                            if (pCurrPG->bank_enabled == TRUE)
                                                {
                                                wstatus = !(pCaptCalc->inProgress) ? EV_DSP_RCV_SUCCESS :
                                                    EV_DSP_RCV_CALC_NOT_DONE;
                                                //printf("wstatus = '%s'\n", pCalc->complete ? "DONE" : "NOT DONE");
                                                }
                                            else  // this PG isn't active on this dpro bank
                                                {
                                                /*
                                                ** if PG isn't enabled on this bank, just say calc is done
                                                ** so we don't timeout on it
                                                */
                                                wstatus = EV_DSP_RCV_CALC_NOT_ACTIVE;
                                                //printf("wstatus = 'NOT ACTIVE'\n");
                                                }
#endif  /* TMS_SIM */
                                            }
                                        else  // capture has no valid calc associated with it!
                                            {
                                            // note that we don't need to checl calc ptr here, because
                                            // that calc would have always showed up as a calc name and we wouldn't
                                            // have needed to check for a capture name and ended up here.
                                            printf("Error: capture calc '%s' not found\n", pCapt->calcName);
                                            wstatus = EV_DSP_RCV_BAD_CALC;   // capture's listed calc not found
                                            }
                                        }
                                    else // capture has no calc name associated with it!
                                        {
                                        printf("Error: no calcname listed for specified capture\n");
                                        wstatus = EV_DSP_RCV_BAD_CALC;   // no calcname listed for this capture
                                        }
                                    }
                                }
                            else  // calc found
                                {
#ifdef DEBUG_MSG_1
                                printf("calc found, returning wstatus for site %d\n", dpro_current_site);
#endif
#ifdef TMS_SIM
                                wstatus = EV_DSP_RCV_SUCCESS;  // sim always returns success/done
#else  /* TMS_SIM */
                                if (pCurrPG->bank_enabled == TRUE)
                                    {
                                    wstatus = pCalc->complete ? EV_DSP_RCV_SUCCESS : EV_DSP_RCV_CALC_NOT_DONE;
                                    //printf("wstatus = '%s'\n", pCalc->complete ? "DONE" : "NOT DONE");
                                    }
                                else  // this PG isn't active on this dpro bank
                                    {
                                    /*
                                    ** if PG isn't enabled on this bank, just say calc is done
                                    ** so we don't timeout on it
                                    */
                                    wstatus = EV_DSP_RCV_CALC_NOT_ACTIVE;
                                    //printf("wstatus = 'NOT ACTIVE'\n");
                                    }
#endif  /* TMS_SIM */
                                }
                            }
                        else  // site is not on this dpro bank
                            {
                            wstatus = EV_DSP_RCV_CALC_NOT_ACTIVE;
                            }
                        }
                    else  // invalid site specified
                        {
                        printf("Error: invalid site\n");
                        wstatus = EV_DSP_RCV_BAD_SITE;   // this site is not active
                        }

                    pktLgth = DataHdr3GLPSz;
                    char *pTmsMsg = (char *)malloc( pktLgth );
                    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

                    //  create an action packet which executes a module
                    memset( pTmsMsg, 0, pktLgth );
                    pDproAction->packetClass = dspRcvPktClass;
                    pDproAction->function    = DSP_Rcv_wait_for_calc;
                    pDproAction->siteInfo    = dpro_current_site;
                    pDproAction->status      = wstatus;
                    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;
                    //printf("sending reply wstatus: %d\n", wstatus);
                    rplyPkt.Add ( (DataHeader3GLP *)pTmsMsg );
                    free( pTmsMsg );
                    return;
                    }

                case DSP_Rcv_set_capture:
                    {
                    if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                        {
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                        return;
                        }

                    // This is a "dirty" flag, telling us that we need to re-prepare before we run
                    cur_state.NeedRePrepare = TRUE;
                    //printf("Setting NeedRePrepare = TRUE (set capture)\n");

                    char *captName = pchar;
                    pchar   = strchr( captName, '#' );
                    if ( NULL == pchar )
                        {
                        sprintf( replyBuff, "Error : Invalid format for Capture name \n" );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_CAPTURE, replyBuff );
                        return;
                        }
                    *pchar = '\0';      // null terminate
                    pchar++;

                    //advance pointer to the next 4 bytes boundary(LWORD)
                    if ( ((int)pchar) & 3 )
                        pchar += (4 - ((int)pchar) & 3);
                    
                    LWORD *pVal = (LWORD *)pchar;
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : SetCapture( %s, %s )\n", pinGroupName, captName );
#endif  /* #ifdef  DEBUG_MSG */
                    LWORD sampleSize  = *pVal;
                    pVal++;
                    LWORD wordSize    = *pVal;
                    pVal++;
                    LWORD orientation = *pVal;
                    pVal++;
                    LWORD histogram   = *pVal;
                    pVal++;

#ifdef DEBUG_MSG_1
                    printf( "               Samples : %ld\n", sampleSize  );
                    printf( "             Word Size : %ld\n", wordSize    );
                    printf( "           Orientation : %ld\n", orientation );
                    printf( "             Histogram : %ld\n", histogram   );
#endif  /* #ifdef  DEBUG_MSG_1 */

                    pchar   = strchr( (char *)pVal, '#' );
                    if (pchar==NULL)
                        {
                        sprintf(replyBuff, "Error : Invalid format for Calc name in DSP_Rcv_set_capture\n");
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_CALC, replyBuff);
                        return;
                        }
                    *pchar = '\0';      // null terminate

                    char calcName[ 128 ];
                    memset( calcName, 0, sizeof( calcName ) );
                    if ( isalpha( *((char *)pVal ) ) )
                        {
                        strcpy ( calcName, (char *)pVal );
                        }
#ifdef DEBUG_MSG_1
                    printf( "             Calc Name : %s\n", *calcName ? calcName : "<None>" );
#endif  /* #ifdef  DEBUG_MSG_1 */

                    char  captExpr[ 128 ];
                    memset( captExpr, 0, sizeof( captExpr ) );
                    strcpy( captExpr, captName );
                    strcat( captExpr, "; " );

                    int  loadedSites = GetLoadedSitesWr();
                    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
                        {
                        //printf("site %d    dpro_bank = %d   pgsites[].sitebank = %d\n", dpro_current_site,
                        //       dpro_bank, pCurrDPG->pgSites[dpro_current_site].sitebank);
                        // only add capture info for those sites that are loaded, and that are present
                        // on THIS dpro bank.  
                        //if ((loadedSites & ( 1 << dpro_current_site )) &&
                        //    (pCurrDPG->pgSites[dpro_current_site].sitebank == dpro_bank))
                        // Wait for capture queries all dpro banks for capture state, so all banks need to know
                        // about captures


                        if (loadedSites & (1 << dpro_current_site)) 
                            {
                            LWORD firstPin = *(pCurrDPG->pPinList + ( dpro_current_site * pCurrPG->numPins ));
                            int   pin_bank = firstPin / EV_PINS_PER_DPRO;
#ifdef DEBUG_MSG_1
                            printf( "   site %d : dpro_bank %d : pin_bank %d : first pin %3d \n",
                                    dpro_current_site + 1, dpro_bank, pin_bank, firstPin );
#endif  /* #ifdef  DEBUG_MSG_1 */
                            if ( dpro_bank != pin_bank )
                                {
                                continue;
                                }
#ifdef DEBUG_MSG_1
                            printf("\t----> adding site %d of capture '%s' to DPRO %d : first pin is %d\n", 
                                   dpro_current_site + 1, captName, dpro_bank, firstPin );
#endif  /* #ifdef  DEBUG_MSG_1 */
                            char  *pBuff = captExpr;
                            char **pNext = &pBuff;
                            BOOL newCapt = FALSE;
                            LWORD datasize;
                            if (histogram)
                                {
                                WORD nbits = pCurrDPG->numPins;
                                if (nbits > 18)
                                    {
                                    printf("Warning: invalid pin group size for histogram: %d\n", nbits);
                                    nbits = 18;
                                    }
                                datasize = (LWORD)pow(2.0, (double)nbits);
                                //printf("Histogram: datasize = %ld\n", datasize);
                                }
                            else
                                {
                                // If user specifies sample size of zero, we are supposed to
                                // collect however many samples the user takes, which can be
                                // up to 128K
                                if (sampleSize > 0)
                                    datasize = sampleSize;
                                else
                                    datasize = 132000;  // just over 128K
                                //printf("Capture: datasize = %ld\n", datasize);
                                }

                            //printf("dataize = %ld   bytes = %ld\n", datasize, datasize*sizeof(LWORD));
                            LWORD *pdata = (LWORD *)malloc(datasize*sizeof(LWORD));
                            if (pdata == (LWORD *)NULL)
                                {
                                sprintf(replyBuff, "\n\tWhile creating capture '%s'\n"
                                        "\tunable to alloc capture data memory (%d elems)",
                                        EV_NS( captName ), datasize);
                                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_CAPTURE, replyBuff );
                                return;
                                }

                            // look to see if it already exists
                            PtrObjHdr pObj = GetDproModObj(NULL, O_CAPTURE, (char *)captName);
                            if (pObj==NULL)
                                {
                                SetUpParseBuff(pBuff, strlen(pBuff) + 1);
                                // if not, then create it if possible
                                pObj = CreateDproModObj(NULL, O_CAPTURE, &newCapt, pBuff, pNext);
                                if (pObj==NULL)
                                    {
                                    sprintf( replyBuff, "\n\tWhile creating capture '%s'\n\t%s", 
                                             EV_NS( captName ), GetDproError() );
                                    ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_CAPTURE, replyBuff );
                                    return;
                                    }
                                }
                            if (newCapt)
                                {
                                BOOL ok = AddDproGlobObj(pObj);
                                if (!ok) 
                                    {
                                    sprintf(replyBuff, "\n\tWhile adding capture '%s'\n\t%s", 
                                            EV_NS(captName), GetDproError());
                                    ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_CAPTURE, replyBuff);
                                    return;
                                    }
                                }
                            PtrCaptObj pCapt = (PtrCaptObj)pObj;
                            pCapt->samples     = sampleSize;
                            if (!pCapt->pCaptData)
                                {
                                pCapt->pCaptData = pdata;   // assign data ptr
                                }
                            else
                                {
                                free(pCapt->pCaptData);  // free orig data ptr
                                pCapt->pCaptData   = pdata; 
                                }
                            pCapt->wordSize    = wordSize;
                            pCapt->orientation = orientation;
                            pCapt->histogram   = histogram;
                            pCapt->download_length = sampleSize;

                            pCapt->running = FALSE;
                            pCapt->dataCollected = FALSE;
                            pCapt->read_size = 0;
                            pCapt->cur_total_samples = 0;
                            pCapt->histogram_complete = FALSE;
                            
                            pCapt->pPG = pCurrDPG;  // set a pointer to the pin group this capture belongs to
                            // set site associated with this capture struct
                            pCapt->site = dpro_current_site;
                            // use site structs settings
                            pCapt->captbank = pCurrDPG->pgSites[dpro_current_site].sitebank;
                            // use site structs settings
                            pCapt->captsetrng = pCurrDPG->pgSites[dpro_current_site].sitesetrng; 
                            pCapt->captchan = DPRO_UNALLOCATED_CHAN;  // this is set at prepare time
                            // DPRO_LITE always runs in VX125 mode, even for VX250 patterns
                            pCapt->execmode = DPRO_VX125;  

                            if (pCurrDPG->numPins >1)  // parallel capture
                                {   
                                pCapt->captmode = DPRO_Parallel;
                                // the setup routine's "LSB" is actually MSB for our pin order
                                pCapt->bitorder = DPRO_LSB_First;  
                                }
                            else  // serial capture
                                {
                                pCapt->captmode = DPRO_Serial;
                                // the setup routine's "LSB" is actually MSB for our pin order
                                pCapt->bitorder = (pCapt->orientation) ? DPRO_MSB_First: DPRO_LSB_First;
                                }

                            if (calcName[ 0 ] == 0)
                                {
                                memset(pCapt->calcName, 0, sizeof(pCapt->calcName));
                                }
                            else
                                {
                                strcpy(pCapt->calcName, EV_NS(calcName));
                                }
#ifdef DEBUG_STRUCTS
                            printf( "\n    Site %d", dpro_current_site );
                            ShowDproDataObj( NULL, (char *)captName );
                            ShowDproGlobal( GetCurrDproPatrn() );
#endif  /* #ifdef DEBUG_STRUCTS */
                            }
                        }
                    break;
                    }

                case DSP_Rcv_add_capture_event:
                    {
#if ( defined DEBUG_CMD ) || ( defined DEBUG_MSG_3 )
                    printf( "     >>>>> Cmd : AddCaptureEvent( %s )\n", pinGroupName );
#endif  /* #if ( defined DEBUG_MSG ) || ( defined DEBUG_MSG_3 ) */

                    // This is a "dirty" flag, telling us that we need to re-prepare before we run
                    cur_state.NeedRePrepare = TRUE;
                    //printf("Setting NeedRePrepare = TRUE (add capture event)\n");

                    //advance pointer to the next 4 bytes boundary(LWORD)
                    if ( ((int)pchar) & 3 )
                        pchar += (4 - ((int)pchar) & 3);
            
                    LWORD *pVal = (LWORD *)pchar;

                    LWORD sequenceId = *pVal++;
                    LWORD threadId   = *pVal++;
                    LWORD patternId  = *pVal++;
                    LWORD dvmMuxAble = *pVal++;
                    LWORD numLoc     = *pVal++;
                    LWORD locSize = sizeof( ev_DSP_Rcv_location ) + ( ( numLoc - 1 ) * sizeof( LWORD ) );
                    int   idx;

                    ev_DSP_Rcv_location *pLoc = ( ev_DSP_Rcv_location *) malloc ( locSize );
                    pLoc->sequenceId = sequenceId;
                    pLoc->threadId   = threadId;
                    pLoc->patternId  = patternId;
                    pLoc->dvmMuxAble = dvmMuxAble;
                    pLoc->numLoc     = numLoc;
                    for ( idx = 0; idx < numLoc; idx++ )
                        {
                        pLoc->physAddr[ idx ] = *pVal++;
                        }
#ifdef  DEBUG_MSG_1
                    printf( "             locSize : %d\n", locSize );
                    printf( "          sequenceId : %#08x\n", pLoc->sequenceId );
                    printf( "            threadId : %#08x\n", pLoc->threadId );
                    printf( "           patternId : %d\n", pLoc->patternId );
                    printf( "        DVM Mux able : %d\n", pLoc->dvmMuxAble );
                    printf( "              numLoc : %d\n", pLoc->numLoc );
#ifdef  DEBUG_ALL_DATA
                    for ( idx = 0; idx < numLoc; idx++ )
					{
                        printf( "      physAddr[ %4d ] : %d", idx, pLoc->physAddr[ idx ] );
						if ( (idx % 4) == 3 ) printf( "\n" );
					}
                    printf( "\n" );
#endif
#endif  /* #ifdef  DEBUG_MSG_1 */
                    PtrDproPG  pCurr = GetDproPinGroup( pinGroupName );
                    if ( NULL == pCurr )
                        {
                        boolean ok = AddDproPinGroup( pinGroupName );
                        if ( ! ok )
                            {
                            sprintf( replyBuff, "\n\tWhile adding Pin Group '%s' to DPRO ", pinGroupName );
                            ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                            return;
                            }
                        pCurr = GetDproPinGroup( pinGroupName );
                        }
                    PtrDspRcvLoc pDRL = GetDspRcvLoc( pCurr->pStrbList, pLoc->sequenceId, pLoc->threadId );
                    if ( NULL != pDRL )
                        {
                        DeleteDspRcvLoc( &(pCurr->pStrbList), &(pCurr->numStrbList), pDRL );
                        }

                    // AddDspRcvLoc() now keeps pLoc, rather than making a copy, to avoid the extra
                    // malloc/free, since this routine was causing a lot of excess fragmentation
                    // (see spr 79231).
                    if ( ! AddDspRcvLoc( pCurr, L_CAPTURE, pLoc,  &(pCurr->pStrbList), &(pCurr->numStrbList) ) )
                        {
                        free(pLoc);  // free pLoc if AddDspRcvLoc failed
                        sprintf( replyBuff, "\n\tWhile adding capture strobe location(s) for '%s' ", pinGroupName );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_LOC, replyBuff );
                        return;
                        }
#ifdef DEBUG_MSG_3
                    pDRL = GetDspRcvLoc( pCurr->pStrbList, pLoc->sequenceId, pLoc->threadId );
                    printf( " ===> capture loc :  seq %#08x : thr %#08x : pat %d : dvmMuxAble : %c : numLoc %d : ", 
                            pDRL->loc->sequenceId, pDRL->loc->threadId, pDRL->loc->patternId, 
                            pDRL->loc->dvmMuxAble ? 'Y' : 'N', pDRL->loc->numLoc );
                    for ( idx = 0; idx < pDRL->loc->numLoc; idx++ )
                        {
                        printf( "  %d", pDRL->loc->physAddr[ idx ] );
                        }
                    printf( "\n" );
#endif  /* #ifdef  DEBUG_MSG_3 */

                    // we don't need to do this, because AddDspRcvLoc now just uses pLoc, rather than
                    // making a copy of it.
                    //// free up pLoc - previously it was getting leaked here.
                    //if (pLoc != NULL)
                    //    {
                    //    free(pLoc);
                    //    pLoc = NULL;
                    //    }

                    break;
                    }

                case DSP_Rcv_add_bank_sw_event:
                case DSP_Rcv_add_end_capture:
                    {
                    // This is a "dirty" flag, telling us that we need to re-prepare before we run
                    cur_state.NeedRePrepare = TRUE;
                    //printf("Setting NeedRePrepare = TRUE (add bs event/end cap)\n");

                    char *captName = pchar;
                    pchar   = strchr( captName, '#' );
                    if ( NULL == pchar )
                        {
                        sprintf( replyBuff, "Error : Invalid format for Capture name \n" );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_CAPTURE, replyBuff );
                        return;
                        }
                    *pchar = '\0';      // null terminate
                    pchar++;

                    //advance pointer to the next 4 bytes boundary(LWORD)
                    if ( ((int)pchar) & 3 )
                        pchar += (4 - ((int)pchar) & 3);
                    
                    LWORD *pVal = (LWORD *)pchar;

#if ( defined DEBUG_CMD ) || ( defined DEBUG_MSG_3 )
                    if ( DSP_Rcv_add_bank_sw_event == funcNum )
                        {
                        printf( "     >>>>> Cmd : SetBankSwEvent( %s, %s )\n", pinGroupName, captName );
                        }
                    if ( DSP_Rcv_add_end_capture == funcNum )
                        {
                        printf( "     >>>>> Cmd : SetEndCaptureEvent( %s, %s )\n", pinGroupName, captName );
                        }
#endif  /* #if ( defined DEBUG_MSG ) || ( defined DEBUG_MSG_3 ) */

                    LWORD sequenceId = *pVal++;
                    LWORD threadId   = *pVal++;
                    LWORD patternId  = *pVal++;
                    LWORD dvmMuxAble = *pVal++;
                    LWORD numLoc     = *pVal++;
                    LWORD locSize = sizeof( ev_DSP_Rcv_location ) + ( ( numLoc - 1 ) * sizeof( LWORD ) );
                    int   idx;

                    ev_DSP_Rcv_location *pLoc = ( ev_DSP_Rcv_location *) malloc ( locSize );
                    pLoc->sequenceId = sequenceId;
                    pLoc->threadId   = threadId;
                    pLoc->patternId  = patternId;
                    pLoc->dvmMuxAble = dvmMuxAble;
                    pLoc->numLoc     = numLoc;
                    for ( idx = 0; idx < numLoc; idx++ )
                        {
                        pLoc->physAddr[ idx ] = *pVal++;
                        }

#ifdef  DEBUG_MSG_1
                    printf( "             locSize : %d\n", locSize );
                    printf( "          sequenceId : %#08x\n", pLoc->sequenceId );
                    printf( "            threadId : %#08x\n", pLoc->threadId );
                    printf( "           patternId : %d\n", pLoc->patternId );
                    printf( "        DVM Mux able : %d\n", pLoc->dvmMuxAble );
                    printf( "              numLoc : %d\n", pLoc->numLoc );
#ifdef  DEBUG_ALL_DATA
                    for ( idx = 0; idx < numLoc; idx++ )
                        {
                        printf( "      physAddr[ %4d ] : %d", idx, pLoc->physAddr[ idx ] );
						if ( (idx % 4) == 3 ) printf( "\n" );
                        }
                    printf( "\n" );
#endif
#endif  /* #ifdef  DEBUG_MSG_1 */

                    PtrDproPG  pCurr = GetDproPinGroup( pinGroupName );
                    if ( NULL == pCurr )
                        {
                        boolean ok = AddDproPinGroup( pinGroupName );
                        if ( ! ok )
                            {
                            sprintf( replyBuff, "\n\tWhile adding Pin Group '%s' to DPRO ", pinGroupName );
                            ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                            return;
                            }
                        pCurr = GetDproPinGroup( pinGroupName );
                        }

                    PtrCaptMemEntry pCME = GetCaptMemEntry( pinGroupName, (char *)captName );
                    if ( NULL == pCME )
                        {
                        if ( ! AddCaptMemEntry( pinGroupName, (char *)captName ) ) 
                            {
                            sprintf( replyBuff, "\n\tWhile adding bank switch for '%s:%s'", pinGroupName, captName );
                            ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_CAPTURE, replyBuff );
                            return;
                            }
                        }
                    pCME = GetCaptMemEntry( pinGroupName, (char *)captName );

                    // if we're adding bank switch locs
                    if ( DSP_Rcv_add_bank_sw_event == funcNum )
                        {
                        PtrDspRcvLoc pDRL = GetDspRcvLoc( pCME->pBnkSwtchLocs, pLoc->sequenceId, pLoc->threadId );
                        if ( NULL != pDRL )
                            {
                            DeleteDspRcvLoc( &(pCME->pBnkSwtchLocs), &(pCME->numBnkSwtchLocs), pDRL );
                            }

                        // AddDspRcvLoc() now keeps pLoc, rather than making a copy, to avoid the extra
                        // malloc/free, since this routine was causing a lot of excess fragmentation
                        // (see spr 79231).
                        if (!AddDspRcvLoc(pCurr, L_BANK_SW, pLoc, &(pCME->pBnkSwtchLocs), &(pCME->numBnkSwtchLocs)))
                            {
                            free(pLoc);  // free pLoc if AddDspRcvLoc failed
                            sprintf( replyBuff, "\n\tWhile adding bank switch for '%s:%s'", pinGroupName, captName );
                            ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_LOC, replyBuff );
                            return;
                            }

#ifdef DEBUG_MSG_3
                        pDRL = GetDspRcvLoc( pCME->pBnkSwtchLocs, pLoc->sequenceId, pLoc->threadId );
                        printf( " ===> bnk sw loc :  seq %#08x : thr %#08x : pat %d : dvmMuxAble : %c : numLoc %d : ", 
                                pDRL->loc->sequenceId, pDRL->loc->threadId, pDRL->loc->patternId, 
                                pDRL->loc->dvmMuxAble ? 'Y' : 'N', pDRL->loc->numLoc );
                        for ( idx = 0; idx < pDRL->loc->numLoc; idx++ )
                            {
                            printf( "  %d", pDRL->loc->physAddr[ idx ] );
                            }
                        printf( "\n" );
#endif  /* #ifdef  DEBUG_MSG_3 */
                        }
                    else if ( DSP_Rcv_add_end_capture == funcNum )  // if we're adding end locs
                        {
                        PtrDspRcvLoc pDRL = GetDspRcvLoc( pCME->pEndCaptLocs, pLoc->sequenceId, pLoc->threadId );
                        if ( NULL != pDRL )
                            {
                            DeleteDspRcvLoc( &(pCME->pEndCaptLocs), &(pCME->numEndCaptLocs), pDRL );
                            }

                        // AddDspRcvLoc() now keeps pLoc, rather than making a copy, to avoid the extra
                        // malloc/free, since this routine was causing a lot of excess fragmentation
                        // (see spr 79231).
                        if (!AddDspRcvLoc(pCurr, L_END_CAP, pLoc, &(pCME->pEndCaptLocs), &(pCME->numEndCaptLocs)))
                            {
                            free(pLoc);  // free pLoc if AddDspRcvLoc failed
                            sprintf( replyBuff, "\n\tWhile adding bank switch for '%s:%s'", pinGroupName, captName );
                            ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_LOC, replyBuff );
                            return;
                            }

#ifdef DEBUG_MSG_3
                        pDRL = GetDspRcvLoc( pCME->pEndCaptLocs, pLoc->sequenceId, pLoc->threadId );
                        printf( " ===> end capt loc :  seq %#08x : thr %#08x : pat %d : dvmMuxAble : %c : numLoc %d : ", 
                                pDRL->loc->sequenceId, pDRL->loc->threadId, pDRL->loc->patternId, 
                                pDRL->loc->dvmMuxAble ? 'Y' : 'N', pDRL->loc->numLoc );
                        for ( idx = 0; idx < pDRL->loc->numLoc; idx++ )
                            {
                            printf( "  %d", pDRL->loc->physAddr[ idx ] );
                            }
                        printf( "\n" );
#endif  /* #ifdef  DEBUG_MSG_3 */
                        }

                    // we don't need to do this, because AddDspRcvLoc now just uses pLoc, rather than
                    // making a copy of it.
                    //// free up pLoc - previously it was getting leaked here.
                    //if (pLoc != NULL)
                    //    {
                    //    free(pLoc);
                    //    pLoc = NULL;
                    //    }

                    break;
                    }

                case DSP_Rcv_set_pin_group_pins:
                    {
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : SetPinGroupPins( %s )\n", pinGroupName );
#endif  /* #ifdef  DEBUG_MSG */

                    // This is a "dirty" flag, telling us that we need to re-prepare before we run
                    cur_state.NeedRePrepare = TRUE;
                    //printf("Setting NeedRePrepare = TRUE (set pg pins)\n");

                    //advance pointer to the next 4 bytes boundary(LWORD)
                    if ( ((int)pchar) & 3 )
                        pchar += (4 - ((int)pchar) & 3);
                    
                    LWORD *pVal = (LWORD *)pchar;

                    long pgid   = *pVal++;
                    long nSites = siteInfo;
                    long nPins  = *pVal++;
#ifdef  DEBUG_MSG_1
                    printf( "                     Pgid : %d\n", pgid );
                    printf( "          Number of Sites : %d\n", nSites );
                    printf( "          Number of Pins  : %d\n", nPins );
#endif  /* #ifdef  DEBUG_MSG_1 */

                    pCurrDPG->pgid = pgid;
                    pCurrDPG->numSites = nSites;
                    pCurrDPG->numPins = nPins;
                    pCurrDPG->pg_chans = DPRO_UNALLOCATED_CHAN;  // chan is allocated at prepare time
                    pCurrDPG->StrbsPrepped = FALSE;
                    pCurrDPG->bank_enabled = FALSE;

                    ReleaseMem( (void **)(&pCurrDPG->pPinList) );
                    pCurrDPG->pPinList = (LWORD *)malloc( nPins * nSites * sizeof( LWORD ) );  // allocate space
                    if ( NULL == pCurrDPG->pPinList )
                        {
                        sprintf( replyBuff, "\tError getting memory for pin list for Pin Group '%s'\n", pinGroupName );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_MEMORY, replyBuff );
                        return;
                        }

                    LWORD *pNxtVal = pCurrDPG->pPinList;
                    unsigned long pin = 0;
                    int site;
                    for ( site = 0; site < nSites; site++ )
                        {
                        /*
                        ** to determine pin_bank and pin_set_rng, we look at the first pin in the list for each
                        ** site.  All other pins in the site MUST match this, or else error
                        */
                        // pin_bank is which dpro board (bank) this site corresponds to
                        int pin_bank = *pVal/EV_PINS_PER_DPRO;
                        int pin_set_rng = (*pVal/(EV_PINS_PER_DPRO/2)) & 1;  // are we upper or lower 64 within a bank?
                        //printf("*pVal = %ld   EV_PINS_PER_DPRO = %ld   pin_bank = %ld\n", *pVal,
                        //       EV_PINS_PER_DPRO, pin_bank);
                        pCurrDPG->pgSites[site].sitebank = pin_bank;
                        pCurrDPG->pgSites[site].sitesetrng = pin_set_rng;
                        pCurrDPG->pgSites[site].sitechan = DPRO_UNALLOCATED_CHAN;  // chan is allocated at prepare time
                        pCurrDPG->pgSites[site].sitemempos = 0;  // init to 0, may change later for serial captures
                        pCurrDPG->pgSites[site].prepped_capture = (PtrCaptObj)NULL;  // no captures prepped yet
                        //printf("Site: %d  bank: %d  pin set: %s\n", site, pin_bank,
                        //       (pin_set_rng == 0) ? "0-63" : "64-127");
                        for ( int idx1 = 0; idx1 < nPins; idx1++, pNxtVal++ )
                            {
                            int test_bank = *pVal/EV_PINS_PER_DPRO;
                            int test_set_rng = (*pVal/(EV_PINS_PER_DPRO/2)) & 1;
                            if ((test_bank != pin_bank) || (test_set_rng != pin_set_rng))
                                {
                                ReleaseMem( (void **)(&pCurrDPG->pPinList) );
                                sprintf(replyBuff, "\tError on pg '%s' site %d: all pins on a site must belong to the same dpro bank/chan\n", pinGroupName, site);
                                ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                                return;
                                }
                                
                            //printf("%d ",*pVal);
                            *pNxtVal = *pVal++;
                            }
                        //printf("\n");
                        }

#ifdef  DEBUG_MSG_1
                    pNxtVal = pCurrDPG->pPinList;
                    for ( site = 0; site < nSites; site++ )
                        {
                        printf( "              Site %d Pins : ", site + 1 );
                        for ( int idx1 = 0; idx1 < nPins; idx1++, pNxtVal++ )
                            {
                            printf( "%5d", *pNxtVal );
                            }
                        printf( "\n" );
                        }
#endif  /* #ifdef  DEBUG_MSG_1 */
                    break;
                    }

                case DSP_Rcv_module_load:
                    {
                    if (DPRO4EmuMode)  // Make sure we're not in dpro4 mode
                        {
                        ReturnStatus(rplyPkt, funcNum, EV_DSP_RCV_IN_DPRO4_MODE, DPRO4EmuErrStr);
                        return;
                        }

                    // This is a "dirty" flag, telling us that we need to re-prepare before we run
                    cur_state.NeedRePrepare = TRUE;
                    //printf("Setting NeedRePrepare = TRUE (module load)\n");

                    char *modName = pchar;
                    pchar   = strchr( modName, '#' );
                    if ( NULL == pchar )
                        {
                        sprintf( replyBuff, "Error : Invalid format for Module name : '%s'\n", modName );
                        ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_MODULE, replyBuff );
                        return;
                        }
                    *pchar = '\0';      // null terminate
#ifdef  DEBUG_CMD
                    printf( "     >>>>> Cmd : LoadModule ( %s, %s )\n", pinGroupName, modName );
#endif  /* #ifdef  DEBUG_MSG */
                    char *pModText = pchar + 1;
                    // place the module source in the pattern structure head
                    strcpy( GetCurrDproTHPtr()->modText.name, modName );
                    GetCurrDproTHPtr()->modText.pBuff = pModText;
                    GetCurrDproTHPtr()->modText.size  = strlen( pModText + 1 );
                    GetCurrDproTHPtr()->modText.status = 0;

                    int  loadedSites = GetLoadedSitesWr();
                    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
                        {
                        if ( loadedSites & ( 1 << dpro_current_site ) )
                            {
                            LWORD firstPin = *(pCurrDPG->pPinList + ( dpro_current_site * pCurrPG->numPins ));
                            int   pin_bank = firstPin / EV_PINS_PER_DPRO;
#ifdef DEBUG_MSG_1
                            printf( "   site %d : dpro_bank %d : pin_bank %d : first pin %3d \n",
                                    dpro_current_site + 1, dpro_bank, pin_bank, firstPin );
#endif  /* #ifdef  DEBUG_MSG_1 */
                            if ( dpro_bank != pin_bank )
                                {
                                continue;
                                }
#ifdef DEBUG_MSG_1
                            printf("\t----> adding site %d of module '%s' to DPRO %d : first pin is %d\n", 
                                   dpro_current_site + 1, modName, dpro_bank, firstPin );
#endif  /* #ifdef  DEBUG_MSG_1 */
                            BOOL ok = BuildDproModule(pCurrPG, modName );
                            if ( ! ok )
                                {
                                printf( "   ERROR IN DPRO SIDE \n" );

                                sprintf( replyBuff, "\n\tWhile compiling module '%s'\n\t%s", modName, GetDproError() );
                                ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_MODULE, replyBuff );
                                return;
                                }
#ifdef  DEBUG_STRUCTS
                            printf( "\n   ########## Displaying Site %d for Pin Group %s ##########\n", 
                                    dpro_current_site + 1, pinGroupName );
                            ShowDproGlobal( GetCurrDproPatrn() );
                            ShowDproModule( GetCurrDproPatrn(), modName );
                            printf( "\n" );
#endif  /* #ifdef  DEBUG_STRUCTS */
                            }
                        }
                    break;
                    }

                default:
                    break;
                }
            break;
            }

        case DSP_Rcv_init_pin_group:
            {
            // This is a "dirty" flag, telling us that we need to re-prepare before we run
            cur_state.NeedRePrepare = TRUE;
            //printf("Setting NeedRePrepare = TRUE (init pg)\n");

            char *pinGroupName = pMsg;

#ifdef  DEBUG_CMD
            printf( "     >>>>> Cmd : Initialize( %s )\n", 
                    ( msgLgth > 0 ) ? pinGroupName : "<ALL>" );
#endif  /* #ifdef  DEBUG_MSG */
            if ( msgLgth > 0 )
                {
                DPRO4EmuMode = FALSE;  // turn off Dpro4 emulation mode
                InitDproPinGroups( pinGroupName );
                if ( ! AddDproPinGroup( pinGroupName ) )
                    {
                    sprintf( replyBuff, "\tError while trying to add Pin Group '%s' to DPRO\n",
                             pinGroupName );
                    ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_BAD_PGID, replyBuff );
                    break;
                    }
                }
            else  // we're supposed to init everything
                {
                DPRO4EmuMode = FALSE;  // turn off Dpro4 emulation mode

                // Initialize the board registers
                InitRegisters();

                init_dpro4_state(); // clear out dpro4 state setup, since it depends on some 3GL+ stuff too

                // Initialize the 3GL+ compiler
                ClearDproError();
                InitDproPinGroups(NULL);
                resetPrepState(FULL_RESET);  // clear CPM and state preparedness stuff
                resetSelections();           // clear out any selected captures
                }
            break;
            }

        case DSP_Rcv_delete_all_locations:
            {
            // This is a "dirty" flag, telling us that we need to re-prepare before we run
            cur_state.NeedRePrepare = TRUE;
            //printf("Setting NeedRePrepare = TRUE (del all loc)\n");

            long seq_id  = *((LWORD *)pMsg);
            long thrd_id = *((LWORD *)(pMsg + 4));
            char *pinGroupName = pMsg + 8;
            BOOL ResetAllPinGroups = TRUE;

            if ( *pinGroupName != 0 )       // if so, has the name of a pin group with it
                {
                ResetAllPinGroups = FALSE;
                }
                
#if (defined DEBUG_MSG ) || ( defined DEBUG_CMD ) || ( defined DEBUG_MSG_3 )
            int idx;
            printf( "     >>>>> Cmd : DeleteAllLocations( %s, %d, %d )\n", 
                    ( ! ResetAllPinGroups ) ? pinGroupName : "<ALL>", seq_id, thrd_id );
#endif  /* #if (defined DEBUG_MSG ) || ( defined DEBUG_MSG_3 ) */
            // look through for all pin groups
            PtrDproPG pDPG = GetCurrDproTHPtr()->pPinGroups;
            PtrDproPG pNextPG = NULL;
            for ( ; pDPG != NULL; pDPG = pNextPG )
                {
                pNextPG  = pDPG->pNext;         // save it in case it goes away

                // if single pin group, only go there, skip all others
                if ( ! ResetAllPinGroups && ( strcmp( pinGroupName, pDPG->name ) != 0 ) )
                    {
                    continue;
                    }

                if ( ( -1 == seq_id ) || ( -1 == thrd_id ) )
                    {
#ifdef  DEBUG_MSG_3
                    printf( "    =====>  Clear All Strobe Memory for Pin Group '%s'\n", pDPG->name );
#endif  /* #ifdef  DEBUG_MSG_3 */
                    // delete all sequences and threads
                    // deal with capture memories
                    InitDspRcvLocList ( &(pDPG->pStrbList), &(pDPG->numStrbList) );
                    InitCaptMemories  ( pDPG->name );
                    }
                else
                    {
#ifdef  DEBUG_MSG_3
                    printf( "    =====>  Clear Strobe Memory for Pin Group '%s' : seq %d / thrd %d\n", 
                            pDPG->name, seq_id, thrd_id );
#endif  /* #ifdef  DEBUG_MSG_3 */
                    // delete specific sequence and thread for all captures under pin group
                    PtrDspRcvLoc pDRL = GetDspRcvLoc( pDPG->pStrbList, seq_id, thrd_id ); 
#ifdef  DEBUG_MSG_3
                    printf( "   strbList %p <%d>\n",  pDPG->pStrbList,  pDPG->numStrbList );
#endif  /* #ifdef  DEBUG_MSG_3 */
                    if ( NULL != pDRL )
                        {
#ifdef  DEBUG_MSG_3
                        printf( " ===> capture loc :  seq %#08x : thr %#08x : pat %d : dvmMuxAble : %c : numLoc %d : ", 
                                pDRL->loc->sequenceId, pDRL->loc->threadId, pDRL->loc->patternId, 
                                pDRL->loc->dvmMuxAble ? 'Y' : 'N', pDRL->loc->numLoc );
                        for ( idx = 0; idx < pDRL->loc->numLoc; idx++ )
                            {
                            printf( "  %d", pDRL->loc->physAddr[ idx ] );
                            }
                        printf( "\n" );
#endif  /* #ifdef  DEBUG_MSG_3 */
                        DeleteDspRcvLoc( &(pDPG->pStrbList), &(pDPG->numStrbList), pDRL ); 
                        }
#ifdef  DEBUG_MSG_3
                    printf( "            %p <%d>\n",  pDPG->pStrbList,  pDPG->numStrbList );
#endif  /* #ifdef  DEBUG_MSG_3 */
                    PtrCaptMemEntry  pTmp = pDPG->pCaptMemList;
                    for ( ; pTmp != NULL; pTmp = pTmp->pNextCaptMem )
                        {
                        pDRL = GetDspRcvLoc( pTmp->pEndCaptLocs, seq_id, thrd_id ); 
#ifdef  DEBUG_MSG_3
                        printf( "    Got CaptMemEntry : %10s : %6p Prev %6p : Next %6p\n", 
                                pTmp->name, pTmp, pTmp->pPrevCaptMem, pTmp->pNextCaptMem );
                        printf( "   endCList %p <%d>\n",  pTmp->pEndCaptLocs,  pTmp->numEndCaptLocs );
#endif  /* #ifdef  DEBUG_MSG_3 */
                        if ( NULL != pDRL )
                            {
#ifdef  DEBUG_MSG_3
                            printf( " ===> end capt loc :  seq %#08x : thr %#08x : pat %d : dvmMuxAble : %c : numLoc %d : ", 
                                    pDRL->loc->sequenceId, pDRL->loc->threadId, pDRL->loc->patternId, 
                                    pDRL->loc->dvmMuxAble ? 'Y' : 'N', pDRL->loc->numLoc );
                            for ( idx = 0; idx < pDRL->loc->numLoc; idx++ )
                                {
                                printf( "  %d", pDRL->loc->physAddr[ idx ] );
                                }
                            printf( "\n" );
#endif  /* #ifdef  DEBUG_MSG_3 */
                            DeleteDspRcvLoc( &(pTmp->pEndCaptLocs), &(pTmp->numEndCaptLocs), pDRL ); 
                            }
                        pDRL = GetDspRcvLoc( pTmp->pBnkSwtchLocs, seq_id, thrd_id ); 
#ifdef  DEBUG_MSG_3
                        printf( "            %p <%d>\n",  pTmp->pEndCaptLocs,  pTmp->numEndCaptLocs );
                        printf( "   bkSwList %p <%d>\n",  pTmp->pBnkSwtchLocs,  pTmp->numBnkSwtchLocs );
#endif  /* #ifdef  DEBUG_MSG_3 */
                        if ( NULL != pDRL )
                            {
#ifdef  DEBUG_MSG_3
                            printf( " ===> bnk sw loc :  seq %#08x : thr %#08x : pat %d : dvmMuxAble : %c : numLoc %d : ", 
                                    pDRL->loc->sequenceId, pDRL->loc->threadId, pDRL->loc->patternId, 
                                    pDRL->loc->dvmMuxAble ? 'Y' : 'N', pDRL->loc->numLoc );
                            for ( idx = 0; idx < pDRL->loc->numLoc; idx++ )
                                {
                                printf( "  %d", pDRL->loc->physAddr[ idx ] );
                                }
                            printf( "\n" );
#endif  /* #ifdef  DEBUG_MSG_3 */
                            DeleteDspRcvLoc( &(pTmp->pBnkSwtchLocs), &(pTmp->numBnkSwtchLocs), pDRL ); 
                            }
#ifdef  DEBUG_MSG_3
                        printf( "            %p <%d>\n",  pTmp->pBnkSwtchLocs,  pTmp->numBnkSwtchLocs );
#endif  /* #ifdef  DEBUG_MSG_3 */
                        }
                    }
                }
            break;
            }

        case DSP_Rcv_set_loaded_sites:
            {
#ifdef  DEBUG_CMD
            printf( "     >>>>> Cmd : SetLoadedSites( %x )\n", siteInfo );
#endif  /* #ifdef  DEBUG_MSG */

            // This is a "dirty" flag, telling us that we need to re-prepare before we run
            cur_state.NeedRePrepare = TRUE;
            //printf("Setting NeedRePrepare = TRUE (set loaded sites)\n");

            SetLoadedSitesWr( siteInfo );
            break;
            }

        case DSP_Rcv_set_active_sites:
            {
#ifdef  DEBUG_CMD
            printf( "     >>>>> Cmd : SetActiveSites( %x )\n", siteInfo );
#endif  /* #ifdef  DEBUG_MSG */

            // This is a "dirty" flag, telling us that we need to re-prepare before we run
            cur_state.NeedRePrepare = TRUE;
            //printf("Setting NeedRePrepare = TRUE (set act sites)\n");

            SetActiveSitesWr( siteInfo );
            break;
            }

        case DSP_Rcv_noop:
            {
#ifdef  DEBUG_CMD
            printf( "     >>>>> Cmd : NoOp\n" );
#endif  /* #ifdef  DEBUG_MSG */
            break;
            }

        default:
            printf( "     >>>>> Cmd : ????????????\n" );
            break;
        }

    ReturnStatus( rplyPkt, funcNum, EV_DSP_RCV_SUCCESS, NULL );
    }


void ReturnStatus( evt_TMSActionPacket &rplyPkt, int funcNum, ev_DSP_Rcv_status status, const char *pStatusMsg )
    {
    DataHeader3GLP  *pDproAction;
    char *pTmsMsg;
    char *pNext;

    int  pktLgth = DataHdr3GLPSz + sizeof( long ) + 1;
    if ( pStatusMsg != NULL )
        {
        pktLgth += strlen( pStatusMsg ) + 1;
        }
    pTmsMsg = (char *)malloc( pktLgth );
    pDproAction = (DataHeader3GLP *)pTmsMsg;

    //  create an action packet which executes a module
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = funcNum;
    pDproAction->siteInfo    = dpro_current_site;
    pDproAction->status      = status;
    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;
    pNext = (pTmsMsg + DataHdr3GLPSz);

    if ( ( status != EV_DSP_RCV_SUCCESS ) && ( pStatusMsg != NULL ) )
        {
		printf( "    $$$$$$$$$$$$$$$$$$$$$$  ReturnStatus  with non-NULL pStatusMsg : '%s'\n", EV_NS( pStatusMsg ) );

        strcpy( pNext, pStatusMsg );
        }   

    rplyPkt.Add ( (DataHeader3GLP *)pTmsMsg );
    free( pTmsMsg );
    }


/*
** GetDPROBank()
**
** Reads DPRO bank number from id string 'newX' in register set at powerup
** from TPA.  X can be from 1-8, corresponding to DPRO banks 0-7.
*/
#ifndef TMS_SIM
int GetDPROBank(void)
#else
int GetDPROBank(char **argv)
#endif
    {
    int bank = 0;
#ifndef TMS_SIM
    volatile UINT32 *ptr = evHUGOADDR(0x30);
    char *pNum = (char *)(ptr)+3;
    //printf("ptr = %#x  *ptr = 0x%08x  *pNum = '%c'\n", ptr, *ptr, *pNum);
#else
    //printf("Simulator name: '%s'\n", argv[0]);
    //int len = strlen(argv[0]);
    char *lastslash = strrchr(argv[0], '/');
    char *firstdot = NULL;
    if (lastslash)
        firstdot = strchr(lastslash, '.'); //if the ".sim" is not there it may crash
    else
        firstdot = strchr(argv[0], '.'); //default to prevent crash
    if (!firstdot)
        {
        printf("Error: Argument error!\n");
        return -1; //bad bank
        }
    char *pNum = firstdot - 1;  // sim number is last char of name(before the .sim)
    if ( Global_PinNumber != -1 )
        {
        bank = ( Global_PinNumber / 128 ) ;
        return bank;
        }
#endif

    if ((*pNum >= '1') && (*pNum <= '8'))
        {
        bank = (int)(*pNum - '1');
        //printf("bank = %d\n", bank);
        }
    else
        {
        printf("Error: bank number out of range!\n");
        }

    return bank;
    }


void InitRegisters()
    {
#ifdef TMS_SIM
    return;
#else
    int iter, iter2;
    
    // Clear all registers
    HGCTRL.Write(0, 0xABAA44);
    HGCTRL.Write(0, 0xAAAA44);

    // Initialize registers to harmless values
    for(iter=0;iter<CBANKSEL_BANKS;iter++)
        {
        // Set the bank
        CBANKSEL.Write(0, iter);

        // Flush memory
        AMMSTART.Write(0,
                       AMMSTART_MMSTART_Set(0));  // Flush start at 0

        AMMSTOP.Write(0,
                      AMMSTOP_MMSTOP_Set(0x3FFFF));  // Flush stop to 256k

        AMODESEL.Write(0,
                       AMODESEL_INITOR_Set( 0 ) |                       // Don't OR with INIT
                       AMODESEL_FLUSH_Set( 1 ) |                        // Flush
                       AMODESEL_VXSEL_Set( AMODESEL_VXSEL_VX125 ) |     // Set to Vx125 mode
                       AMODESEL_SSELD1_Set( 1 ));                       // Set old register for backwards compat

        DMODESEL1.Write(0,
                        DMODESEL1_INITOR_Set(0));  // Don't OR with INIT
        
        ADEPEXPEN.Write(0,
                        ADEPEXPEN_DEXPEN0_Set(0x8 | ((iter & 0x2) >> 1)) |  // ADRC0 low block ID
                        ADEPEXPEN_DEXPEN1_Set(0x8 | ((iter & 0x2) >> 1)));  // ADRC1 high block ID

        ACPIPE.Write(0,
                     ACPIPE_STAGES_Set(0x2C)); // Set to match Farm data:  How do we know what to set this to?

        ARACNT.Write(0,
                     ARACNT_ADDR_Set(0) |      // Set the beginning address to 0
                     ARACNT_DEPTH_Set(0));    // ??? Set the depth expansion to start with block 0
        
        ARACNTMSK.Write(0,
                        ARACNTMSK_ADDR_Set(0x3FFFF));  // Wrap at 256k

        for(iter2=0;iter2<DXPT.Instances();iter2++)
            {
            DXPT.Write(iter2, DXPT_XPT_DISABLE);  // Disable the crosspoints
            }

        APACNT.Write(0,
                     APACNT_PACNT_Set(0) |                       // Set the Pack Counter to 0
                     APACNT_PACNTMSK_Set(APACNT_PACNTMSK_PAR) |  // Set the mask to parallel
                     APACNT_PACNTUPDN_Set(1));                   // Set it to increase
        }

    // Make sure we're done
    for(iter=0;iter<CBANKSEL_BANKS;iter++)
        {
        // Set the bank
        CBANKSEL.Write(0, iter);

        // Wait for each flush to be completed
        while( AMODESEL_FLUSH_Get(AMODESEL.Read(0)));
        }
#endif  /* #ifndef TMS_SIM */
    }


#ifdef TMS_SIM
void ParseArgs( int argc, char **argv )
    {
    int i;

    /* we need at least the tester name */
    if( argc < 3 ) goto arg_err;

    i=1;

    while( i<argc )
        {
        if( !strncmp( argv[i], "-tester", strlen(argv[i])) )
            {
            i++;
            if( i<argc )
                {
                //allow it specify the full tester name
                strcpy( tester_name, (strchr(argv[i], '/') ? (strrchr(argv[i], '/') + 1) : argv[i]));
                i++;
                continue;
                }
            else goto arg_err;
            }
        else if( !strncmp( argv[i], "-head", strlen(argv[i])) )
            {
            i++;
            if( i<argc )
                {
                head = atoi( argv[i] );
                if( head < 1 || head > 2 )
                    {
                    fprintf( stderr, "Error: Invalid head %d (Must be 1 or 2)\n", head );
                    exit(1);
                    }
                head--;
                i++;
                continue;
                }
            else goto arg_err;
            }
        else if( !strncmp( argv[i], "-pin", strlen(argv[i])) )
            {
            i++;
            if( i<argc )
                {
                HFLIP.Write(0, atoi( argv[i] ) );
                Global_PinNumber = atoi( argv [i] );
                i++;
                continue;
                }
            else goto arg_err;
            }
        else goto arg_err;
        }

    return;

    arg_err:
    fprintf( stderr, "%s called with wrong arguments\n", argv[0] );

    fprintf( stderr, "Command Line: ");
    for(int ii=0;ii<argc;ii++ )
        {
        fprintf( stderr, "%s ", argv[ii] );
        }
    fprintf( stderr, "\n" );

    fprintf( stderr, "Usage: %s -t[ester] <tester_name> -h[ead] <head number> "
             "-p[in] <starting pin>\n", argv[0] );
    exit(1);
    }


void SigHandler( int )
    {
    // Just call an exit (This makes Purify happy)

    exit(0);
    }


unsigned long *TMSSimMemoryMap( unsigned long *addr )
    {
    unsigned long address = (unsigned long)addr;
    unsigned segment = address >> 16;
    unsigned seg_offset;

    switch( segment )
        {
        case 0x2000:
            seg_offset = 0;
            break;

        case 0x2010:
        case 0x2011:
        case 0x2012:
        case 0x2013:
        case 0x2014:
        case 0x2015:
        case 0x2016:
        case 0x2017:
            seg_offset = segment - 0x2010 + 1;
            break;

        case 0x2020:
        case 0x2021:
        case 0x2022:
        case 0x2023:
            seg_offset = segment - 0x2020 + 9;
            break;

        case 0x2600:
        case 0x2700:
            seg_offset = ( ( segment - 0x2600 ) >> 8 ) + 13;
            break;

        default:
            return &dummy_location;
        }

    return (unsigned long*)( DPROLiteSimMem + ( ( seg_offset << 16 ) | ( address & 0xffff ) ) );
    }


#endif  /* #ifdef TMS_SIM */
