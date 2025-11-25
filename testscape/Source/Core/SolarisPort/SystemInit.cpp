#include "SystemInit.h"

#ifndef WIN32 //added for porting to ASLX
#include "IDrivers.h"
#include "StepDll.h"
#include "InitTester.h"
#include "TesterApi.h"
#include "ISharedMemory.h"
#include "Source/Core/SolarisPort/ISharedMemUnix.h"
#include "StiException.h"
#include "DdpSharedData.h"
#include "GDTShared.h"
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dlfcn.h>
#include <pthread.h>
#include <dirent.h>
#include <string>


#endif//WIN32 //added for porting to ASLX

static  StiSba      sba; // SPR155653 

EXTM_WRITE_DLOG wrapper_write_dlog = NULL;
EXTM_READ_WRITE wrapper_write_to_tester = NULL;
EXTM_READ_WRITE wrapper_read_from_tester = NULL;
EXTM_READ_WRITE wrapper_write_to_gui = NULL; /* 111930 add error routing to gdt */

// 122919 route to UTL_ReportError when it's unison session
EXTM_READ_WRITE wrapper_write_to_utl_report_error = NULL;

DCV_DLOG1_FUNC *dcv_DlogFunc1 = NULL;
DCV_DLOG2_FUNC *dcv_DlogFunc2 = NULL;
DCV_DLOG3_FUNC *dcv_DlogFunc3 = NULL;
DCV_DLOG_TITLE_FUNC *dcv_DlogTitleFunc = NULL;
DCV_DLOG_TITLE_FUNC *dcv_DlogSubtitleFunc = NULL;
DCV_DLOG_MESSAGE_FUNC *dcv_DLogMessageFunc = NULL;
DCV_DLOG_INFO_FUNC *dcv_DLogInfoFunc = NULL;
DCV_DLOG_FAIL_FUNC *dcv_DLogFailFunc = NULL;
DCV_DLOG_PASS_FUNC *dcv_DLogPassFunc = NULL; // SPR_166491
DCV_DLOG_SETCHANS_FUNC *dcv_DLogSetChansFunc = NULL;

int slot_Pechs[] = {14,20,13,21,46,52,45,53,78,84,77,85,110,116,109,117};

DRIVER_API void SetDcvDlog(
  DCV_DLOG1_FUNC          *func1,
  DCV_DLOG2_FUNC          *func2,
  DCV_DLOG3_FUNC          *func3,
  DCV_DLOG_TITLE_FUNC     *titleFunc,
  DCV_DLOG_TITLE_FUNC     *subtitleFunc,
  DCV_DLOG_MESSAGE_FUNC   *messageFunc,
  DCV_DLOG_INFO_FUNC      *infoFunc,
  DCV_DLOG_FAIL_FUNC      *failFunc,
  DCV_DLOG_PASS_FUNC      *passFunc,
  DCV_DLOG_SETCHANS_FUNC  *setchansFunc)
{
    dcv_DlogFunc1 = func1;
    dcv_DlogFunc2 = func2;
    dcv_DlogFunc3 = func3;
    dcv_DlogTitleFunc = titleFunc;
    dcv_DlogSubtitleFunc = subtitleFunc;
    dcv_DLogMessageFunc = messageFunc;
    dcv_DLogInfoFunc = infoFunc;
    dcv_DLogFailFunc = failFunc;
    dcv_DLogPassFunc = passFunc;
    dcv_DLogSetChansFunc = setchansFunc;
    if (func1!=NULL)
        StiDeviceTestObject::EnableExternalDlog(TRUE);
    else
        StiDeviceTestObject::EnableExternalDlog(FALSE);
}



DRIVER_API void SetExtmWriteToTester(EXTM_READ_WRITE func)
{
    wrapper_write_to_tester = func;
}


// 122919 only set when it's unison session
DRIVER_API void SetExtmWriteToUtlReportError(EXTM_READ_WRITE func)
{
    wrapper_write_to_utl_report_error = func;
}

DRIVER_API void SetExtmReadFromTester(EXTM_READ_WRITE func)
{
    wrapper_read_from_tester = func;
}

DRIVER_API void cx_write_to_tester(char * buf)
{
   char* temp = buf;

   // 122919 only set when it's unison session
   if( temp && ( strncmp( temp, "StiTraceForEnvision", 19 ) == 0 ))
   {
      temp = temp + 19;
      if( wrapper_write_to_gui )
      {
         (*wrapper_write_to_gui)(temp + 1);
         return;
      }
      else if( wrapper_write_to_utl_report_error )
      {
         (*wrapper_write_to_utl_report_error)(temp);
         return;
      }
      temp = temp + 1;
   }

    if (wrapper_write_to_gui) /* 111930 add error routing to gdt */
        (*wrapper_write_to_gui)(temp); 
    else if (wrapper_write_to_tester)
        (*wrapper_write_to_tester)(temp);
    else
        printf(temp);
}

DRIVER_API void cx_read_from_tester(char * buf)
{
    if (wrapper_read_from_tester)
        (*wrapper_read_from_tester)(buf);
    else
    {
        printf(buf);
        scanf("%254s",buf);
    }
}


typedef void       (*APPLOAD)    (StiDeviceTestObject*);
typedef void       (*APPSTART)   (void);
typedef CCV_STATE  (*CALSTART)   (int, VERIFY_TYPE);
typedef void       (*CALSETUP)   (int, VERIFY_TYPE);
typedef CCV_STATE  (*APPRUNTEST) (void);
typedef void       (*APPUNLOAD)  (void);
typedef CCV_STATE  (*APPEND)     (void);

static char stiCalibrationDir[512]=""; //in reality it is inventory dir!
static char stiPatternDir[512]="";
static char stiExtCalDir[512]="";
static char stiVarDir[512]="";
static char stiLocalVarDir[512]="";
static char stiDlogDir[512]="";
static char stiLtxDir[512]="/ltx/extm";
static StiInstrumentConfig empty;
static StiInstrumentConfig configPhx(TRUE);
static int stiIsEmulationForced=0;
static int stiIsSystemStarted=0;
static int stiIsSharedMemoryAllocationFailed=0;

StiMessageList m_messageList;
static StiDeviceTestObject testExec;
// static StiSharedMemory   sharedMemory;
static char * hs_status=NULL;
static char * hs_reg=NULL;

/* This is a result of the restart_tester <tname> -evtca -de switch debug_extm_inventory */
char *extm_debug_inv_flag = getenv("DISABLE_DEBUG_EXTM_INVENTORY");

#include "../../../Extm/mtp_endian.hxx"
#include <byteswap.h>

// Originally this structure is defined in extm_opcodes.h
#include "../../../Extm/extm_opcodes.h"

//typedef struct
//    {
//    unsigned short    crate;              /* The crate the board is installed in
//to */
//    unsigned short    slot;               /* The slot the board is installed int
//o */
//    unsigned short    pfx;                /* The 3-digit part # prefix */
//    unsigned short    id;                 /* The 4-digit part # id */
//    unsigned short    var;                /* The board variation */
//    unsigned short    rev   ;             /* The board revision (Two byte acii c
//har EX: 0x4142 (AB)*/     
//    unsigned int     snum;               /* The board serial number */
//    } EXTM_BOARD_ENTRY;

StiFlashHeader boardEEProm[OEM_TOTAL_HSS_SLOTS];
StiFlashHeader boxEEProm[OEM_BOXES];


DRIVER_API void SetEmulatorBoardEEProm(UINT slot, EXTM_BOARD_ENTRY * board)
{
    char buffer[512];

    if (!board)
        return;

    sprintf(buffer,"%2.2d",board->var);
    boardEEProm[slot].SetBoardVersion(buffer);

    sprintf(buffer, "%3.3d-%4.4d",board->pfx,board->id);
    boardEEProm[slot].SetPartNumber(buffer);

    unsigned short rev;
    rev = board->rev;
    SWAP_2_BYTES(rev);


    sprintf(buffer, "%c%c", (char)((rev & 0xFF00)>>8),(char)(rev &0xFF) );
    boardEEProm[slot].SetBoardRevision(buffer);

    sprintf(buffer, "%lu",board->snum);
    boardEEProm[slot].SetSerialNumber(buffer);

    if (::empty.GetTHBoardPtr(slot))
        ::empty.GetTHBoard(slot).SetEEProm(boardEEProm[slot]);
}

DRIVER_API StiFlashHeader* GetEmulatorBoardEEProm(UINT slot)
{
    return &(boardEEProm[slot]);
}

DRIVER_API StiFlashHeader* GetEmulatorBoxFlash(UINT box)
{
    return &(boxEEProm[box]);
}

DRIVER_API void SetEmulatorBoxFlash(UINT slot, EXTM_BOARD_ENTRY * board)
{
    char buffer[512];

    if (!board)
        return;

    sprintf(buffer,"%2.2d",board->var);
    boxEEProm[slot].SetBoardVersion(buffer);


    sprintf(buffer, "%3.3d-%4.4d",board->pfx,board->id);
    boxEEProm[slot].SetPartNumber(buffer);

    unsigned short rev;
    rev = board->rev;
    SWAP_2_BYTES(rev);
    sprintf(buffer, "%c%c", (char)((rev & 0xFF00)>>8),(char)(rev &0xFF) );
    boxEEProm[slot].SetBoardRevision(buffer);

    sprintf(buffer, "%lu",board->snum);
    boxEEProm[slot].SetSerialNumber(buffer);
}

TESTHEAD_SLOT_TYPE SlotTypeFromPartNumber (const char * partNumber)
{
    return StiInstrumentConfig::SlotTypeFromPartNumber(partNumber);
}

BOX_TYPE BoxTypeFromPartNumber (const char * partNumber)
{
    return StiInstrumentConfig::BoxTypeFromPartNumber(partNumber);
}

DRIVER_API int StartEmulation( int slots, void * param )
{
    LoadEmulationList(slots, param);
    EmulationStartup();
    return 0;
}

DRIVER_API int IsSystemStarted()
{
    return stiIsSystemStarted;
}

DRIVER_API int LoadEmulationList( int slots, void * param )
{
    int i;
    char partNum[20];
    char message[256];
    TESTHEAD_SLOT_TYPE slotType;
    BOX_TYPE boxType;
    EXTM_BOARD_ENTRY * boards;

    boards=(EXTM_BOARD_ENTRY*) param;

    for (i=0;i<slots;i++)
    {
        if (boards[i].crate==100) //boxes
        {
            sprintf(partNum,"%3.3d-%4.4d",boards[i].pfx,boards[i].id);
            boxType=BoxTypeFromPartNumber(partNum);
            if (boxType!=BOX_EMPTY)
            {    
                if ( (!extm_debug_inv_flag) || (strcmp (extm_debug_inv_flag, "TRUE") ) )
                    {
                    sprintf(message,"Box %s is emulated in box %d",partNum,boards[i].slot);
                    StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
                    }
                SetRequiredBox(boards[i].slot,boxType);     
                SetEmulatorBoxFlash(boards[i].slot,&boards[i]);
            }
            else
            {
                sprintf(message,"Unknown board %s is in slot %d",partNum,boards[i].slot);
                StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
            }
        }
        if (boards[i].crate==101) //testhead
        {
            sprintf(partNum,"%3.3d-%4.4d",boards[i].pfx,boards[i].id);
            slotType=SlotTypeFromPartNumber(partNum);
	    boolean valid = FALSE;
            if (slotType!=TH_SLOT_EMPTY)
            {
                if ( (!extm_debug_inv_flag) || (strcmp (extm_debug_inv_flag, "TRUE") ) )
                    {
		        if ( slotType == TH_SLOT_PECHS )  {
			    for (int j= 0; j < 16; j++) {
			        if ( boards[i].slot == slot_Pechs[j] ) {
				    valid = TRUE;
				    break;
				}
			    }
			}
			else {
			    valid = TRUE;
			}
			if (valid == FALSE) {
			    sprintf(message,"Warning: Board %s %s is invalid in slot %d.", StiInstrumentConfig::GetBoardTypeString(slotType), partNum, boards[i].slot);
			    StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
			}
			else {
			    if ( slotType == TH_SLOT_PECUNKNOWN ) {
			        sprintf(message,"Unknown board %s is in slot %d",partNum,boards[i].slot);
				StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
			    }
			    else {
			    sprintf(message,"Board %s is emulated in slot %d",partNum,boards[i].slot);
			    StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
			    }
			} 
		    }
		else {
                    sprintf(message,"Board %s is emulated in slot %d",partNum,boards[i].slot);
                    StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
                    }
                SetRequiredBoard(boards[i].slot,slotType);      
                SetEmulatorBoardEEProm(boards[i].slot,&boards[i]);
            }
            else
            {
                sprintf(message,"Unknown board %s is in slot %d",partNum,boards[i].slot);
                StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
            }
        }
    }
    // This should not be here.. but what can I do? Its because of the call to getSysType from Extm's
    ::empty.SetSysType(::empty.DetermineSysType()); // to set the correct System Type emulation
    StiIDriver::SetInstrumentConfig(&::empty);
    return 0;
}


DRIVER_API void CheckHssSequencerMemSize()
{	
	StiIDriver::CheckSequencerMemSize();	
}

DRIVER_API int SystemConnect()
{
    if (stiIsSystemStarted)
        return 0;
    stiIsSystemStarted=1;
    StiTesterApi::SetTestExec(&testExec);
    if (!stiIsEmulationForced)
    {
        SbiOpen ();
        EnableTraceMessages(STITRACE_DRIVER_STEPBUS,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_GENERAL,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_SBA,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_OVI,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_RF,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DDP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSPHR,STITRACE_ERRORS);
        m_messageList.SetTransportFilter(MESSAGE_FILTER_ALL);
    }
    else
    {
      DisableTraceMessages(STITRACE_DRIVER_STEPBUS);
        EnableTraceMessages(STITRACE_DRIVER_GENERAL,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_SBA,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_OVI,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_RF,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DDP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSPHR,STITRACE_ERRORS);
        m_messageList.SetTransportFilter(MESSAGE_FILTER_ERROR & MESSAGE_FILTER_WARNING 
                                        & MESSAGE_FILTER_FATAL & MESSAGE_FILTER_IDRIVER);
    }
    m_messageList.SetTransportMode(TRACE_MODE_IMMEDIATE);
    StiTesterApi::EnableTestPrompts (TRUE);
    ::SetDiagnosticFlags (INITIAL_DIAGS);
    ::SetMessageList(&m_messageList);
    umask(0); //setup umask for UNIX file I/O
    ConnectIDriversStandAlone();
    ::SetDiagnosticFlags (ALL_DIAGS_ON); //Default mode - check all read&writes against live hardware
    return stiIsSharedMemoryAllocationFailed;
}

DRIVER_API int ConnectEmulation()
{
    ReadTesterConfigFile(::empty); //for shared memory file
    stiIsEmulationForced=1;
    testExec.SetEmulating();
    return SystemConnect();
}


DRIVER_API int EmulationStartup()
{
//  if (empty.GetTHSlotType(100)!=TH_SLOT_RF16) //RF16 is not present - emulating RF8
//      SetRequiredBoard(0,TH_SLOT_RF);
//  SetRequiredBoard(1,TH_SLOT_SBA); //assuming that SBA is always present   

    ForceEmulation();
    ::empty.SetSysType(::empty.DetermineSysType()); // to set the correct System Type emulation
    SaveTesterConfig(::empty); //for shared memory file
    SystemStartup();
    return 0;
}


DRIVER_API void EnvisionSetCalibrationDir(char * dir)
{
    strcpy(stiExtCalDir,dir);
    if (strlen(stiCalibrationDir)==0) {
        strcpy(stiCalibrationDir,dir);
        strcpy(stiSharedMemDir,dir);
    }
}

DRIVER_API void EnvisionGetCalibrationDir(char * dir)
{
    strcpy(dir,stiExtCalDir);
}

DRIVER_API void EnvisionSetVarDir(char * dir)
{
    strcpy(stiVarDir,dir);
}

DRIVER_API void EnvisionGetVarDir(char * dir)
{
    strcpy(dir,stiVarDir);
}

DRIVER_API void EnvisionSetLocalVarDir(char * dir)
{
    strcpy(stiLocalVarDir,dir);
}

DRIVER_API void EnvisionGetLocalVarDir(char * dir)
{
    strcpy(dir,stiLocalVarDir);
}

DRIVER_API void EnvisionSetPatternDir(char * dir)
{
    strcpy(stiPatternDir,dir);
}


DRIVER_API void EnvisionSetLtxDir(char * dir)
{
    strcpy(stiLtxDir,dir);
}


DRIVER_API void EnvisionGetLtxDir(char * dir)
{
    strcpy(dir,stiLtxDir);
}

DRIVER_API void EnvisionSetInventoryDir(char * dir)
{
    strcpy(stiCalibrationDir,dir);
    strcpy(stiSharedMemDir,dir);
}

DRIVER_API void EnvisionGetInventoryDir(char * dir)
{
    const char * cal_path = getenv("CALFILES");
    if (cal_path != NULL)
    {
        strcpy(dir, cal_path);
        strcat(dir, "/");
        return;
    }
    // SPR158772:  stiCalibrationDir is apparently no longer supported in Unison.
    char ltx_tester[256] = "";
    if (getenv("LTX_TESTER") != 0) {
      strncpy(ltx_tester, getenv("LTX_TESTER"), sizeof(ltx_tester));
    }
    sprintf(dir, "/opt/ltx/testers/%s/calfiles/", ltx_tester);
}

DRIVER_API void EnvisionSetDlogDir(char * dir)
{
    strcpy(stiDlogDir,dir);
}

DRIVER_API void EnvisionGetDlogDir(char * dir)
{
    if (strlen(stiDlogDir)!=0)
        strcpy(dir,stiDlogDir);
    else
    {
        strcpy(dir,stiCalibrationDir);
        if (strstr(stiCalibrationDir, "/calfiles")!=NULL)
        {
            strncpy(dir, stiCalibrationDir, strstr(stiCalibrationDir, "/calfiles")-stiCalibrationDir);
            dir[strstr(stiCalibrationDir, "/calfiles")-stiCalibrationDir]='\0';
        }
        else
            strcpy(dir,"");
    }
}


DRIVER_API int CheckCalWriteAccess(char * driverName, UINT slot)
{
    char dir[512];
    char fileName[512];
    char warn[512];

    EnvisionGetInventoryDir(dir);
    sprintf(fileName,"%s%s-%d",dir,driverName,slot);

    if (!access(fileName, F_OK))
    {
        if (access(fileName, W_OK))
        {
            snprintf(warn, sizeof(warn), "WARNING: File %s closed for writing!\n",fileName);
            StiTraceForEnvision(warn);   
            return 0;
        }
    }
    else
    { // file doesn't exist yet
    	if (access(dir, W_OK))
	{
            snprintf(warn, sizeof(warn), "WARNING: File %s wasn't created - check directory permissions for %s!\n",fileName, dir);
            StiTraceForEnvision(warn);   
            return 0;
	}
    }
    return 1;
}


DRIVER_API void SetRequiredBoard (UINT slot, TESTHEAD_SLOT_TYPE slotType)
{
    // Setup minimum required configuration to run system
    // or system configuration during emulation
    ::empty.MakeTHBoard(slot, slotType);
} 

DRIVER_API void SetRequiredBox (UINT box, BOX_TYPE boxType)
{
    // Setup minimum required configuration to run system
    // or system configuration during emulation
    ::empty.MakeBox(box, boxType);
} 


void ReadUserConfigFile(StiInstrumentConfig& m_neededConfiguration)
{
    //Set minimal configuration needed to run the system
        m_neededConfiguration = ::empty;
}

void ReadTesterConfigFile(StiInstrumentConfig& m_testerConfiguration) //called from TPA and from ConnectConfiguration()
{
    char filename[512];
    StiInstrumentConfig empty;

    sprintf(filename,"%stester.oem",stiCalibrationDir);
    CArchive ar;
    ar.SetStoring(FALSE);
    try
    {
        ar.open(filename, std::ios::in | std::ios::binary );
        if (ar.good())
        {
            m_testerConfiguration.Serialize (ar);
            ar.close();
        }
        else
        {        
            m_testerConfiguration = empty;
        }
    }
    catch (StiFileVersionException &f)
    {
        m_testerConfiguration = empty;
        StiTraceForEnvision(f.GetMessage(), STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        StiTraceForEnvision("All calibration files are reset - you need to recalibrate the system.", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        ar.close();
    }
}

bool SaveTesterConfig(StiInstrumentConfig& m_testerConfiguration)
{
    char filename[512];
    char buff[1024];
    bool status = true;
    pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL); //thread can't be cancelled during file i/o to avoid file corruption

    sprintf(filename,"%stester.oem",stiCalibrationDir);
    CArchive ar;
    ar.SetStoring(TRUE);
    try
    {
        ar.open(filename, std::ios::out | std::ios::binary);
        chmod(filename,438);
        if (ar.good())
        {
            m_testerConfiguration.Serialize (ar);
            ar.close();
        }
        else
        {
            sprintf(buff, "ERROR: You do not have permissions to write to the file %s. Check file's permissions!", filename);
            cx_write_to_tester(buff);   
            status = false;
        }
    }
    catch (StiFileVersionException &f)
    {
        m_testerConfiguration = ::empty;
        StiTraceForEnvision(f.GetMessage(), STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        ar.close();
        status = false;
    }
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    return status;
}


DRIVER_API BOOL SystemStartup()
{
            // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "SystemStartup():  ENTERING\n");
        fflush(fp);
    }

    if (stiIsSystemStarted )
    {
        sba.AllBoardInit(); // SPR155653 -- SBA instrument goes into an unknown state after the HSS is issued a reset
        return true;
    }
    stiIsSystemStarted=1;
    StiTesterApi::SetTestExec(&testExec);
    if (!stiIsEmulationForced)
    {
        SbiOpen ();
        EnableTraceMessages(STITRACE_DRIVER_STEPBUS,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_GENERAL,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_SBA,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_OVI,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_RF,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DDP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSPHR,STITRACE_ERRORS);
        m_messageList.SetTransportFilter(MESSAGE_FILTER_ALL);
    }
    else
    {
      DisableTraceMessages(STITRACE_DRIVER_STEPBUS);
      // DisableTraceMessages(STITRACE_DRIVER_RF);
      // DisableTraceMessages(STITRACE_DRIVER_GENERAL);
      // DisableTraceMessages(STITRACE_DRIVER_SBA);
      //DisableTraceMessages(STITRACE_DRIVER_OVI);
      //DisableTraceMessages(STITRACE_DRIVER_DSP);
      //DisableTraceMessages(STITRACE_DRIVER_RF);
      //DisableTraceMessages(STITRACE_DRIVER_DDP);  
      //DisableTraceMessages(STITRACE_DRIVER_DSPHR);
        EnableTraceMessages(STITRACE_DRIVER_GENERAL,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_SBA,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_OVI,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_RF,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DDP,STITRACE_ERRORS);
        EnableTraceMessages(STITRACE_DRIVER_DSPHR,STITRACE_ERRORS);
        m_messageList.SetTransportFilter(MESSAGE_FILTER_ERROR & MESSAGE_FILTER_WARNING 
                                        & MESSAGE_FILTER_FATAL & MESSAGE_FILTER_IDRIVER);
    }
//  LoadEmulationList();
    m_messageList.SetTransportMode(TRACE_MODE_IMMEDIATE);
    StiTesterApi::EnableTestPrompts (TRUE);
    StiTesterApi::EnableFailsOnlyDlog (FALSE);
    ::SetDiagnosticFlags (INITIAL_DIAGS);
    ::SetMessageList(&m_messageList);
    umask(0); //setup umask for UNIX file I/O

    if ( (!InitializeConfiguration()) && (!stiIsEmulationForced) )
        {
        TraceInitialization ("Tester powerup failed, no hardware was detected", MESSAGE_TYPE_INFO);
            if( pwrUpDebug )
            {
                fprintf(fp, "SystemStartup():  if ( (!InitializeConfiguration()) && (!stiIsEmulationForced) )   EXITING\n");
                fclose(fp);
                fflush(fp);
            }
        return false;
        }

    LoadAndInitializeTestProgram(); 
    ::SetDiagnosticFlags (ALL_DIAGS_ON); //Default mode - check all read&writes against live hardware

    if( pwrUpDebug )
    {
        fprintf(fp, "SystemStartup():  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
    return true;
}

// Inspired from StartEmulation()
DRIVER_API BOOL PHX_XSystemStartup(BOOL isSim, int slots, void *param)
{
  if (stiIsSystemStarted)
    return true;
  stiIsSystemStarted = 1;

  // load/init instrument config, inspired from LoadEmulationList()
  EXTM_BOARD_ENTRY *boards = static_cast<EXTM_BOARD_ENTRY *>(param);
  for (int idx = 0; idx < slots; ++idx) {
    EXTM_BOARD_ENTRY &board(boards[idx]);
    UINT slot = board.slot;
    char partNum[20];
    char message[256];
    sprintf(partNum, "%3.3d-%4.4d", board.pfx, board.id);
    TESTHEAD_SLOT_TYPE slotType = SlotTypeFromPartNumber(partNum);
    //boolean valid = FALSE;
    if (slotType != TH_SLOT_EMPTY) {
      if (!extm_debug_inv_flag || strcmp(extm_debug_inv_flag, "TRUE")) {
        //valid = TRUE;
        if (isSim) {
          sprintf(message,"Board %s is emulated in slot %d", partNum, slot);
          StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
        }
        else {
          sprintf(message,"Board %s is loaded in slot %d", partNum, slot);
          StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
        }
      }
      configPhx.MakeTHBoard(slot, slotType);      

      // Inspired from SetEmulatorBoardEEProm()
      char buffer[512];
      sprintf(buffer, "%2.2d", board.var);
      StiFlashHeader &eeprom(boardEEProm[slot]);
      eeprom.SetBoardVersion(buffer);
      sprintf(buffer, "%3.3d-%4.4d", board.pfx, board.id);
      eeprom.SetPartNumber(buffer);
      unsigned short rev = board.rev;
      SWAP_2_BYTES(rev);
      sprintf(buffer, "%c%c", static_cast<char>((rev & 0xFF00) >> 8), static_cast<char>(rev & 0xFF));
      eeprom.SetBoardRevision(buffer);
      sprintf(buffer, "%lu",board.snum);
      eeprom.SetSerialNumber(buffer);
      StiTestHeadBoard &thboard(configPhx.GetTHBoard(slot));
      thboard.SetEEProm(eeprom);

      // Inspired from InventoryTesterConfiguration()
#ifndef WIN32
      CArchive ar; 
      ar.SetStoring(FALSE);
      configPhx.SerializeTHBoard(slot, ar);
#endif
#if 0
      if (!isSim) {
        // Board EEProm changed for this slot, but board ID is the same.
        // Here is where we have do deal with moving boards and their calibrations.
        // For now, just clear calibration.
        thboard.SetChecked   (CCV_NOT_RUN);
        thboard.SetCalibrated(CCV_NOT_RUN);
        thboard.SetVerified  (CCV_NOT_RUN);
      }
      if (strcmp(eeProm.GetPartNumber(), StiInstrumentConfig::GetBoardPartString(slotType))) {
        //	check for Kevin's special port expander
        if (230 == slot && !strcmp(eeProm.GetPartNumber(), StiInstrumentConfig::GetBoardPartString(TH_SLOT_RFEXP)))
          continue;

        int count = StiInstrumentConfig::BoardHasAltPartNumber(slotType);
        while (count && strcmp(eeProm.GetPartNumber(), StiInstrumentConfig::GetBoardAltPartString(slotType, count)))
          --count;
        if (!count) { // Check for known boards.
          sprintf(message, "EEProm part number %s on slot %d does not match board type %s.", eeProm.GetPartNumber(), slot, StiInstrumentConfig::GetBoardPartString(slotType));
          if (StiInstrumentConfig::BoardHasAltPartNumber(slotType)) {
            count = StiInstrumentConfig::BoardHasAltPartNumber(slotType);
            while (count) {
              strcat(message, " or ");
              strcat(message, StiInstrumentConfig::GetBoardAltPartString(slotType, count--));
            }
          }
          TraceInitialization(message);
        }
      }
      if (slotType == TH_SLOT_SBC) // TODO what is SBC? is rf16 supported on PHX?
        rf16.SetQuietMode(false);
#endif
    }
    else {
      sprintf(message,"Unknown board %s is in slot %d", partNum, slot);
      StiTraceForEnvision(message, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
    }

#if 0
    // Sets the type, maintenance status, serial number and restored state
    // of the detected boards.
    // The X_GetDetectedBoardType(), X_GetDetectedBoardMaintInfo(),
    // X_GetDetectedBoardRestoredState() functions provides
    // the access to this informations in the VATE.
#define AXIA_ID 0x04F8
		bool is_axia(AXIA_ID == StiIDriver::GetTestHeadBoardId(slot));
    configPhx.SetDetectedSlotType(slot, (is_axia) ? TH_SLOT_AXIA : slotType);
    if (slotType == TH_SLOT_EMPTY) {
      configPhx.SetDetectedSlotMaintInfo(slot, CCV_NOT_RUN, CCV_NOT_RUN, CCV_NOT_RUN);
      configPhx.SetSlotSerialNumber(slot, "00000000");
    }
    else {
      configPhx.SetDetectedSlotMaintInfo(slot, thboard.GetChecked(), thboard.GetCalibrated(), thboard.GetVerified());
      configPhx.SetSlotSerialNumber(slot, eeprom.GetSerialNumber());
    }
    configPhx.SetDetectedSlotRestoredState(slot, configPhx.BoardHasBeenRestored(slot, slotType));
#endif
  }
  // TODO only deals with RF16, RF16_EVEN, QTMU, TMBDFX, DSQ, SSBA so no use here?
  //InventoryOptional(configPhx);

  configPhx.SetSysType(SYS_EX); // force to EX
  StiIDriver::SetInstrumentConfig(&configPhx);

  if (isSim) {
    // from EmulationStartup()
    // from ForceEmulation()
    //SbiStartEmulation();
    if (!extm_debug_inv_flag || strcmp(extm_debug_inv_flag, "TRUE"))
      StiTraceForEnvision("System is forced to emulation mode.");
    stiIsEmulationForced = 1;
    testExec.SetEmulating();
    // from EmulationStartup()
    SaveTesterConfig(configPhx); //for shared memory file
  }

  // from SystemStartup()
  StiTesterApi::SetTestExec(&testExec);
  if (!stiIsEmulationForced) {
    //SbiOpen();
    //EnableTraceMessages(STITRACE_DRIVER_STEPBUS,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_GENERAL,STITRACE_ERRORS);
    //EnableTraceMessages(STITRACE_DRIVER_SBA,STITRACE_ERRORS);
    //EnableTraceMessages(STITRACE_DRIVER_OVI,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_DSP,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_RF,STITRACE_ERRORS);
    //EnableTraceMessages(STITRACE_DRIVER_DDP,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_DSPHR,STITRACE_ERRORS);
    m_messageList.SetTransportFilter(MESSAGE_FILTER_ALL);
  }
  else {
    //DisableTraceMessages(STITRACE_DRIVER_STEPBUS);
    EnableTraceMessages(STITRACE_DRIVER_GENERAL,STITRACE_ERRORS);
    //EnableTraceMessages(STITRACE_DRIVER_SBA,STITRACE_ERRORS);
    //EnableTraceMessages(STITRACE_DRIVER_OVI,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_DSP,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_RF,STITRACE_ERRORS);
    //EnableTraceMessages(STITRACE_DRIVER_DDP,STITRACE_ERRORS);
    EnableTraceMessages(STITRACE_DRIVER_DSPHR,STITRACE_ERRORS);
    m_messageList.SetTransportFilter(
      MESSAGE_FILTER_ERROR & MESSAGE_FILTER_WARNING &
      MESSAGE_FILTER_FATAL & MESSAGE_FILTER_IDRIVER);
  }

  m_messageList.SetTransportMode(TRACE_MODE_IMMEDIATE);
  StiTesterApi::EnableTestPrompts(TRUE);
  StiTesterApi::EnableFailsOnlyDlog(FALSE);
  ::SetDiagnosticFlags(INITIAL_DIAGS);
  ::SetMessageList(&m_messageList);
  umask(0); // setup umask for UNIX file I/O

  // Inspired from InitializeConfiguration()
  // Inspired from InitializeAndInventory()
  // Inspired from InitializeStepBus()
  StiTesterIO::GetTesterIO();
//	::CheckSequencerMemSize();
  if (!isSim) {
//    gpib.BoxInit(0);
//    gpib.BoxInit(0); //Temp for Linux
    InitializeAllDtts(&configPhx);
  }

  //if (!InitializeConfiguration() && !stiIsEmulationForced) {
  //  TraceInitialization("Tester powerup failed, no hardware was detected", MESSAGE_TYPE_INFO);
  //  return false;
  //}

  // Inspired from LoadAndInitializeTestProgram()
  SetupHardwareStatus(configPhx);
  StiIDriver::SetEmulating(isSim);
  // TODO comment out since it init digital boards only
  //InitializeIDrivers(configPhx); // Sets up board pointers.
  InitializeInstrumentBoards(); // Hardware Initialization, potentially long execution.
//	VPinMap::MapDefault();

  // this must be after InitializeStepBus() which sets some internals
  // required to talk to the HW
  for (int idx = 0; idx < slots; ++idx) {
    UINT slot = boards[idx].slot;
    TESTHEAD_SLOT_TYPE slotType = configPhx.GetTHSlotType(slot);
    if (slotType != TH_SLOT_EMPTY) {
      StiIDriver *iDriver(static_cast<StiIDriver *>(GetIDriverPointer(slotType)));
      StiTestHeadBoard &thboard(configPhx.GetTHBoard(slot));
      STEPREG fpgaRev((!iDriver) ? 0 : iDriver->ReadInterfaceFpgaRev(slot));
      if (fpgaRev != thboard.GetInterfaceFPGARev())
        thboard.SetInterfaceFPGARev(fpgaRev);
    }
  }

  ::SetDiagnosticFlags(ALL_DIAGS_ON); //Default mode - check all read&writes against live hardware
  return true;
}

// First call to SbiOpen() stops emulation mode!!!
DRIVER_API void ForceEmulation()
{
    SbiStartEmulation();
    if ( (!extm_debug_inv_flag) || (strcmp (extm_debug_inv_flag, "TRUE") ) )
        {
        StiTraceForEnvision("System is forced to emulation mode.");
        }
    stiIsEmulationForced=1;
    testExec.SetEmulating();
}


DRIVER_API void SystemShutdown()
{
    OnUnloadDutTest(); //clear sequencer
    if (dsq_count > 0)
        DdpBoardInit(0); //unload patterns
    UnInitializeIDrivers();
    SbiClose();
    stiIsSystemStarted=0;
}

DRIVER_API void SetDLogFile(FILE* fp)
{
    StiTesterApi::SetFile(fp);
}

void SetupRegistry()
{
    // do nothing
    return ;
}


void TraceInitialization (const char * messageText, TRACE_MESSAGE_TYPE type)
{
        StiTraceForEnvision(messageText, STITRACE_INVENTORY, STITRACE_STATUS_INFO);
}

#define MAX_TESTER_PINS 4095

void    SetupChannelMapShadow(void * void_hs)
{
    int* chan_num;
    CHANNEL_MAP* chanMap;
    char * hs = (char *) void_hs;
    
    int i;
    for (i = 0 ; i < TH_SLOT_MAX ; i++)
        if (StiInstrumentConfig::GetBoardIType((TESTHEAD_SLOT_TYPE) i) == ITYPE_CHANNEL)
            if ((TESTHEAD_SLOT_TYPE) i != TH_SLOT_VI16B)
            {
                StiIDriver* driver = (StiIDriver *) GetIDriverPointer((TESTHEAD_SLOT_TYPE) i);
                chan_num=(int*)hs;
                hs+=sizeof(int);
                chanMap=(CHANNEL_MAP*)hs;
                hs+=sizeof(CHANNEL_MAP)*MAX_TESTER_PINS;
                if (driver)
                    driver->SetupChannelMap (chanMap, chan_num,(TESTHEAD_SLOT_TYPE) i);
            }
}

static int CountChannelBasedDrivers() 
{   // This loop counts the number of X-series drivers that will need to be 
    // mapped in SetupChannelMap(), which uses same loop structure.
    int count = 0;
    int i;
    for (i = 0 ; i < TH_SLOT_MAX ; i++)
        if (StiInstrumentConfig::GetBoardIType((TESTHEAD_SLOT_TYPE) i) == ITYPE_CHANNEL)
            if ((TESTHEAD_SLOT_TYPE) i != TH_SLOT_VI16B)
                count++;
    return count;
}

void SetupHardwareStatus(StiInstrumentConfig& m_testerConfiguration)
{
    char * hs;
    char filename[512];
    int channelBasedDriverCount = CountChannelBasedDrivers();
	bool 	showErrors = true;
    
    sprintf(filename,"%stester.oem",stiCalibrationDir);
	if ( access( filename, F_OK ) != 0 ) //	if this is not X series
	{
		showErrors = false;
	}

    hs=(char*)sharedMemory.GetMemoryPointer(MEM_ID_BOARD_SHADOW); // if this is a second call - do not attempt to create memory again
    if (hs==NULL)
        hs=(char*)sharedMemory.CreateMemory(filename,MEM_ID_BOARD_SHADOW,sizeof(char[SLOT_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS]));
    if (hs==NULL) {
		if ( showErrors )
			StiTraceForEnvision("Connecting to instrument shadow shared memory.");
        hs=(char*)sharedMemory.AttachMemory(filename,MEM_ID_BOARD_SHADOW, FALSE);
    }
    if (hs==NULL)
    {
		if ( showErrors )
			StiTraceForEnvision("WARNING: Shared memory allocation failed - local memory heap is used.");
        if (hs_status==NULL)
            hs_status=new char[SLOT_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS];
        hs=hs_status;
    }
    m_testerConfiguration.SetupHardwareStatusData(hs, TRUE);

    hs=(char*)sharedMemory.GetMemoryPointer(MEM_ID_REGISTER_SHADOW); // if this is a second call - do not attempt to create memory again
    if (hs==NULL)
        hs=(char*)sharedMemory.CreateMemory(filename,MEM_ID_REGISTER_SHADOW,sizeof(char[REGISTER_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS]));
    if (hs==NULL) {
		if ( showErrors )
			StiTraceForEnvision("Connecting to register shadow shared memory.");
        hs=(char*)sharedMemory.AttachMemory(filename,MEM_ID_REGISTER_SHADOW, FALSE);
    }
    if (hs==NULL)
    {
		if ( showErrors )
			StiTraceForEnvision("WARNING: Shared memory allocation failed - local memory heap is used.");
        if (hs_reg==NULL)
            hs_reg=new char[REGISTER_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS];
        hs=hs_reg;
    }

    m_testerConfiguration.SetupRegisterShadow(hs, TRUE);

    hs=(char*)sharedMemory.GetMemoryPointer(MEM_ID_CHANNEL_MAP); // if this is a second call - do not attempt to create memory again
    if (hs==NULL)
        hs=(char*)sharedMemory.CreateMemory(filename,MEM_ID_CHANNEL_MAP,(sizeof(CHANNEL_MAP)*MAX_TESTER_PINS+sizeof(int))*channelBasedDriverCount);
    if (hs==NULL) {
		if ( showErrors )
			StiTraceForEnvision("Connecting to channel map shared memory.");
        hs=(char*)sharedMemory.AttachMemory(filename,MEM_ID_CHANNEL_MAP, FALSE);
    }

    SetupChannelMapShadow(hs);

    if (hs==NULL)
    {
		if ( showErrors )
			StiTraceForEnvision("WARNING: Shared memory allocation failed - local memory heap is used.");
        if (hs_reg==NULL)
            hs_reg=new char[sizeof(CHANNEL_MAP)*MAX_TESTER_PINS*channelBasedDriverCount+sizeof(int)];
        hs=hs_reg;
    }
    
    SharedDdpData::AttachSharedMemory();
    SharedDdpData::InitializeSharedMemory();
//SPR102604        StiTraceForEnvision("Connecting to SharedPinMapData from SetupHardwareStatus.");
        SharedPinMapData::AttachSharedMemory( showErrors );
        SharedPinMapData::InitializeSharedMemory();
}

void ConnectHardwareStatus(StiInstrumentConfig& m_testerConfiguration)
{
    char * hs;
    char filename[512];
    int channelBasedDriverCount = CountChannelBasedDrivers();
	bool 	showErrors = true;
    
    stiIsSharedMemoryAllocationFailed=0;
    sprintf(filename,"%stester.oem",stiCalibrationDir);
	if ( access( filename, F_OK ) != 0 ) //	if this is not X series
	{
		showErrors = false;
	}

    hs=(char*)sharedMemory.GetMemoryPointer(MEM_ID_BOARD_SHADOW); // if this is a second call - do not attempt to create memory again
    if (hs==NULL)
        hs=(char*)sharedMemory.CreateMemory(filename,MEM_ID_BOARD_SHADOW,sizeof(char[SLOT_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS]));
    if (hs==NULL) {
		if ( showErrors )
			StiTraceForEnvision("Connecting to instrument shadow shared memory.");
        hs=(char*)sharedMemory.AttachMemory(filename,MEM_ID_BOARD_SHADOW, FALSE);
    }
    if (hs==NULL)
    {
		if ( showErrors )
			StiTraceForEnvision("WARNING: Shared memory allocation failed - local memory heap is used.");
        stiIsSharedMemoryAllocationFailed=1;            

        if (hs_status==NULL)
            hs_status=new char[SLOT_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS];
        hs=hs_status;
    }
    m_testerConfiguration.SetupHardwareStatusData(hs, FALSE);

    hs=(char*)sharedMemory.GetMemoryPointer(MEM_ID_REGISTER_SHADOW); // if this is a second call - do not attempt to create memory again
    if (hs==NULL)
        hs=(char*)sharedMemory.CreateMemory(filename,MEM_ID_REGISTER_SHADOW,sizeof(char[REGISTER_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS]));
    if (hs==NULL) {
		if ( showErrors )
			StiTraceForEnvision("Connecting to register shadow shared memory.");
        hs=(char*)sharedMemory.AttachMemory(filename,MEM_ID_REGISTER_SHADOW, FALSE);
    }
    if (hs==NULL)
    {
		if ( showErrors )
			StiTraceForEnvision("WARNING: Shared memory allocation failed - local memory heap is used.");
        stiIsSharedMemoryAllocationFailed=1;            
        if (hs_reg==NULL)
            hs_reg=new char[REGISTER_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS];
        hs=hs_reg;
    }
    m_testerConfiguration.SetupRegisterShadow(hs, FALSE);

    hs=(char*)sharedMemory.GetMemoryPointer(MEM_ID_CHANNEL_MAP); // if this is a second call - do not attempt to create memory again
    if (hs==NULL)
        hs=(char*)sharedMemory.CreateMemory(filename,MEM_ID_CHANNEL_MAP,(sizeof(CHANNEL_MAP)*MAX_TESTER_PINS+sizeof(int))*channelBasedDriverCount);
    if (hs==NULL) {
		if ( showErrors )
			StiTraceForEnvision("Connecting to channel map shared memory.");
        hs=(char*)sharedMemory.AttachMemory(filename,MEM_ID_CHANNEL_MAP, FALSE);
    }

    if (hs==NULL)
    {
		if ( showErrors )
			StiTraceForEnvision("WARNING: Shared memory allocation failed - local memory heap is used.");
        stiIsSharedMemoryAllocationFailed=1;            
        if (hs_reg==NULL)
            hs_reg=new char[(sizeof(CHANNEL_MAP)*MAX_TESTER_PINS+sizeof(int))*channelBasedDriverCount];
        hs=hs_reg;
    }

    SetupChannelMapShadow(hs);

    SharedDdpData::AttachSharedMemory();
//SPR102604        StiTraceForEnvision("Connecting to SharedPinMapData from ConnectHardwareStatus.");
        SharedPinMapData::AttachSharedMemory( showErrors );
}

/*
// for use in checkers
DRIVER_API void TraceMessage (const char * message, const char * objectId = "Test Program")
{
    StiTraceForEnvision ( message, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
}
*/

// This function implements the precedence for combining
// the test results of multiple slots into a combined result.
//
// TBD: This could be moved to a shared location
static CCV_STATE combine_CCV_state(UINT state1, UINT state2)
{
	if       ((CCV_FAILED     == state1) || (CCV_FAILED     == state2)) {
		return CCV_FAILED;
	}
	if       ((CCV_INCOMPLETE == state1) || (CCV_INCOMPLETE == state2)) {
		return CCV_INCOMPLETE;
	}
	if       ((CCV_ABORTED    == state1) || (CCV_ABORTED    == state2)) {
		return CCV_ABORTED;
	}
	if       ((CCV_PASSED     == state1) || (CCV_PASSED     == state2)) {
		return CCV_PASSED;
	}
	if       ((CCV_NOT_RUN    == state1) || (CCV_NOT_RUN    == state2)) {
		return CCV_NOT_RUN;
	}
	if       ((CCV_NONE       == state1) && (CCV_NONE       == state2)) {
		return CCV_NONE;
	}
	return CCV_FAILED; // Both of the inputs were invalid enum values
}

struct DIAG_PARAMS
{
    char * name;
    void * handle;
    int slot;
    VERIFY_TYPE vtype;
};

static CCV_STATE checker_result;
static int threadRunning=0;
static int checkerLoopStateVariable = 0;

extern "C" void * CheckerLoop(void * p)
{

    if (!p)
        return NULL;

    DIAG_PARAMS *params = (DIAG_PARAMS*)p;
    char        *name   = params->name;
    void        *handle = params->handle;
    int          slot   = params->slot;
    VERIFY_TYPE  type   = params->vtype;

    checkerLoopStateVariable = 0;

    char buf2[2048];
    char buffer[1024];
    char e_dir[1024];
    char e_path[1024];
    char user_config_dir[1024];
    char user_config_path[1024];
    char filename[1024];
    char boardName[128];
    StiModeVariableList sequenceList;
    StiModeVariable* var;

    FILE * fp=NULL;
    BOOL saveDLog=FALSE;

    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL); 

    BOARDDRIVERLOAD loadBoardDriver     = (BOARDDRIVERLOAD) dlsym(handle, "LoadBoardDriver");
    BOXDRIVERLOAD   loadBoxDriver       = (BOXDRIVERLOAD)   dlsym(handle, "LoadBoxDriver");
    APPLOAD         initializeSystem    = (APPLOAD)         dlsym(handle, "InitializeSystem");
    APPSTART        initializeTest      = (APPSTART)        dlsym(handle, "InitializeTest");
    APPRUNTEST      runTest             = (APPRUNTEST)      dlsym(handle, "RunTest");
    APPEND          endTest             = (APPEND)          dlsym(handle, "EndTest");
    APPUNLOAD       unloadTest          = (APPUNLOAD)       dlsym(handle, "UnLoadTest");
    CALSTART        checkCalVerify      = (CALSTART)        dlsym(handle, "CheckCalVerify");
    CALSETUP        setupCheckCalVerify = (CALSETUP)        dlsym(handle, "SetupCheckCalVerify");

    if (loadBoardDriver==NULL || loadBoxDriver==NULL || initializeSystem==NULL || 
        initializeTest==NULL || endTest==NULL || unloadTest==NULL)
    {
        sprintf(buffer,"Can't get entry point");
        StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        checker_result = CCV_FAILED;
        threadRunning=0;
        return 0;
    }

    LoadIDriversInTestProgram (loadBoardDriver, loadBoxDriver);
    
    StiDeviceTestObject *testExec = new StiDeviceTestObject;

	// Bug fix: Simulation mode was not being set in testExec
	BOOL simulation = StiIDriver::IsEmulating();
	if (simulation) {
		testExec->SetEmulating();
	} else {
		testExec->ResetEmulating();
	}

    CCV_STATE slotResult = CCV_PASSED;

    char * varfile_dir;
    char varfile_buf[1024];
    BOOL varFileLoadSuccess=FALSE;

        EnvisionGetInventoryDir (user_config_dir);
        user_config_dir[strlen(user_config_dir)-9]='\0'; // temp hack
        strncat(user_config_dir,"pwrup/",6);
        sprintf(user_config_path, "%suser_config", user_config_dir);
        testExec->SetSysVarFile (user_config_path);

    // check if full path to test program was specified
    std::string filePath(name);
    size_t pos = filePath.find_last_of('/');
    if (std::string::npos != pos) {
      // we have full path, look for .var file there rather than in LTX_CXVARFILE dir
      strcpy(varfile_buf, filePath.substr(0, pos).c_str());
      varfile_dir = varfile_buf;
      name += (pos + 1);
    }
    else
      varfile_dir = getenv ("LTX_CXVARFILE");
    if (varfile_dir!=0) 
    {
       snprintf(e_path, 1024, "%s/%s.var", varfile_dir, name);
       testExec->SetModeVarFile (e_path);
       if (!(varFileLoadSuccess=sequenceList.LoadList(e_path,1)))
       {
           sprintf(buf2,"Failed to load sequence file from %s.",e_path);
           StiTraceForEnvision(buf2, STITRACE_INVENTORY, STITRACE_STATUS_DEBUG);

           EnvisionGetLocalVarDir(e_dir);
           sprintf(e_path, "%s%s.var", e_dir, name);
           testExec->SetModeVarFile (e_path);
           varFileLoadSuccess=sequenceList.LoadList(e_path,1);
       }
       if (varFileLoadSuccess)
       {
           sprintf(buf2,"Local sequence file from %s is used.",e_path);
           StiTraceForEnvision(buf2, STITRACE_INVENTORY, STITRACE_STATUS_DEBUG);
       }
    }

    if (!varFileLoadSuccess)
    { //local variables are not used
        EnvisionGetVarDir(e_dir);
        sprintf(e_path, "%s%s.var", e_dir, name);
        testExec->SetModeVarFile (e_path);
       // sprintf(buf2,"Global sequence file from %s is used.",e_path);
       // StiTraceForEnvision(buf2, STITRACE_INVENTORY, STITRACE_STATUS_DEBUG);
        if (!sequenceList.LoadList(e_path,1))
            StiTraceForEnvision("Sequence is not used.", STITRACE_INVENTORY, STITRACE_STATUS_DEBUG);
    }

    testExec->SetSequenceFile (e_path);
    //saveDLog=testExec->GetTesterVarBool("SaveDLog");
    if (type!=CCV_TEST)
    {
		boardName[0] = '\0';
        if (strstr(name, "Checker")!=NULL)
        {
            strncpy(boardName, name, strstr(name, "Checker")-name);
            boardName[strstr(name, "Checker")-name]='\0';
        }
        if (strstr(name, "Calibration")!=NULL)
        {
            strncpy(boardName, name, strstr(name, "Calibration")-name);
            boardName[strstr(name, "Calibration")-name]='\0';
        }
        if (strstr(name, "Verify")!=NULL)
        {
            strncpy(boardName, name, strstr(name, "Verify")-name);
            boardName[strstr(name, "Verify")-name]='\0';
        }
        for (UINT x = 0; (x < sizeof(boardName)) && (boardName[x] != '\0'); x++)
            boardName[x] = tolower(boardName[x]);
    }

    //temporary hack
    if (strstr(boardName,"pecfx")!=NULL)
        type=CCV_TEST;

    //
    // read var file Slot variable only if Operator variable Slot was 0
    //
    if (!slot) {
        slot = testExec->GetModeVarInt ("Slot");
    }

    TESTHEAD_SLOT_TYPE slotType = StiInstrumentConfig::BoardStringToType(boardName);
    if ((type==CCV_TEST) || (slotType==TH_SLOT_EMPTY))
    {
        var = sequenceList.GetHeadVar();
        if (runTest!=NULL || var!=NULL)
        {
            (*initializeSystem)(testExec);
            (*initializeTest)();

			// Pass the slot number to Connect_ck, for debugging bad slots
			if (setupCheckCalVerify)
				(*setupCheckCalVerify)(slot,type);

			if (var==NULL)
			{
				(*runTest)();
			}
            else
            {
                while (var!=NULL)
                {
                    if (var->GetIntValue()==1)
                    {
                        APPRUNTEST entryPoint = (APPRUNTEST)dlsym(handle, var->GetName());
                        if (entryPoint==NULL)
                        {
                            sprintf(buffer,"Can't get entry point %s for sequence.", var->GetName());
                            StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                        }
                        else
                            (*entryPoint)();
                    }
                    var = sequenceList.GetNextVar();    
                }
            }
            slotResult = (*endTest)();
            (*unloadTest)();
        }
        else
        {
			sprintf(buffer,"Sequence is not used and RunTest() is not present.");
            StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR); 
            slotResult = CCV_FAILED;
        }
        delete testExec;
        checker_result = slotResult;
        threadRunning=0;
        return 0;
    }
    (*initializeSystem)(testExec);

    int startSlot, endSlot;
    if (slot!=0) // if slot is not defined it'll loop through all slots
    {
        startSlot=slot;
        endSlot=slot+1;
    }
    else
    {
        startSlot=0;
        endSlot=OEM_TOTAL_HSS_SLOTS;
    }
    
    char buf[2048];
    sprintf(buf,"\n");
    checker_result = CCV_PASSED; // No slots failed yet
    for (slot = startSlot; slot < endSlot; slot++)
    {
		CCV_STATE slotResult = CCV_NONE;
        if (GetSlotType(slot)==slotType)
        {
            int yn = PBR_NO;
            StiTestHeadBoard& testBoard =  GetIDriverTesterConfig()->GetTHBoard(slot);

            if (type==CCV_CALIBRATION && !CheckCalWriteAccess(boardName, slot))
            {
                yn = testExec->PromptBox("You do not have permissions to save calibration data. Abort calibration?");
            }
            if (yn==PBR_NO)
            {
                if (saveDLog && !StiDeviceTestObject::ExternalDlogEnabled())
                {
                    EnvisionGetDlogDir(e_dir);
                    time_t curTime = time(0);
                    struct tm tmBuf;
                    struct tm* t = localtime_r(&curTime, &tmBuf);

                    sprintf(filename,"%scalibration",e_dir);
                    DIR *dp = opendir(filename);
                    if (dp!=NULL)
                        closedir(dp);
                    else 
                        if (mkdir(filename,511)==-1)
                        {
                            saveDLog=FALSE;
                            sprintf(buffer,"ERROR:Cannot create directory %s for writing DLog\n",filename);
                            StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                        }

                    
                    sprintf(filename,"%scalibration/%s",e_dir,boardName);
                    dp=opendir(filename);
                    if (dp!=NULL)
                        closedir(dp);
                    else 
                        if (mkdir(filename,511)==-1)
                        {
                            saveDLog=FALSE;
                            sprintf(buffer,"ERROR:Cannot create directory %s for writing DLog\n",filename);
                            StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                        }

                    sprintf(filename,"%scalibration/%s/%s%s",e_dir,boardName,boardName, testBoard.GetEEProm().GetSerialNumber());
                    dp=opendir(filename);
                    if (dp!=NULL)
                        closedir(dp);
                    else 
                        if (mkdir(filename,511)==-1)
                        {
                            saveDLog=FALSE;
                            sprintf(buffer,"ERROR:Cannot create directory %s for writing DLog\n",filename);
                            StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                        }
                
                    sprintf(filename,"%scalibration/%s/%s%s/%s-%s-%d-%d-%d-%d.txt",e_dir,boardName,boardName,   testBoard.GetEEProm().GetSerialNumber(),name,testBoard.GetEEProm().GetSerialNumber(),t->tm_hour,t->tm_min,t->tm_mon,t->tm_mday);
                    // do dlog file
                    fp=fopen(filename,"w");
                    if (fp==NULL)
                    {
                        sprintf(buffer,"ERROR:Cannot open file %s for writing DLog\n",filename);
                        StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                    }
                    else
                        SetDLogFile(fp);
                }
              //
                (*initializeTest)();
                if (setupCheckCalVerify==NULL)
                {
                    if (checkCalVerify==NULL)
                    {
                        sprintf(buffer,"Error: Sequence isn't used and CheckCalVerify not found!");
                        StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                        checker_result = CCV_FAILED;
                        threadRunning=0;
                        return 0;
                    }
                    slotResult = (*checkCalVerify)(slot,type);
                    (*endTest)();
                }
                else // SetupCheckCalVerify found - sequence should be used;
                {
                    (*setupCheckCalVerify)(slot,type);
                    var = sequenceList.GetHeadVar();
                    if (var==NULL)
                    {
                        sprintf(buffer,"Warning: Sequence list is empty!");
                        StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                        checker_result = CCV_FAILED;
                        threadRunning=0;
                        return 0;
                    }
                    while (var!=NULL)
                    {
                        if (var->GetIntValue()==1)
                        {
                            APPRUNTEST entryPoint = (APPRUNTEST)dlsym(handle, var->GetName());
                            if (entryPoint==NULL)
                            {
                                sprintf(buffer,"Can't get entry point %s for sequence.", var->GetName());
                                StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                            }
                            else
                                (*entryPoint)();
                        }
                        var = sequenceList.GetNextVar();
                    }           
                    slotResult = (*endTest)();
                    (*setupCheckCalVerify)(0,type);
                }           
                //close dlog file
                if (fp)
                {
                    SetDLogFile(NULL);
                    fclose (fp);
                }
                fp=NULL;
            }
            else
                slotResult = CCV_ABORTED;

			checker_result = combine_CCV_state(checker_result, slotResult);

            if (type == CCV_CALIBRATION)
            {
                if (!GetIDriverTesterConfig())
                {
					sprintf(buffer,"Internal error - can't get tester configuration");
                    StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
                    checker_result = CCV_FAILED;
                    threadRunning=0;
                    return 0;
                }
                
                    //GetIDriverPointer(slotType)->GetBoard(slot); 
                CCV_STATE calState = slotResult;

                if (((calState == CCV_PASSED) || (calState == CCV_INCOMPLETE)) && (&testBoard))
                {
                        testBoard.SetCalibrated(calState);
                        testBoard.SetLastCalTime();
                        testBoard.SetLastCalTemperature(IDriver::ReadTemperature(slot));
                        testExec->UpdateCalibration(slot);
                }
            } // end if (CCV_CALIBRATION)

            switch (slotResult)
            {
                case CCV_PASSED:
                    sprintf(&buf[strlen(buf)], "Slot %d passed.\n", slot);
                    break;

                case CCV_FAILED:
                    sprintf(&buf[strlen(buf)], "Slot %d failed.\n", slot);
                    break;

                case CCV_ABORTED:
                    sprintf(&buf[strlen(buf)], "Slot %d aborted.\n", slot);
                    break;

                case CCV_INCOMPLETE:
                    sprintf(&buf[strlen(buf)], "Slot %d incomplete.\n", slot);
                    break;

                case CCV_NOT_RUN:
                    sprintf(&buf[strlen(buf)], "Error: Slot %d returned CCV_NOT_RUN (%d).\n", slot, slotResult);
                    break;

                case CCV_NONE:
                    sprintf(&buf[strlen(buf)], "Error: Slot %d returned CCV_NONE (%d).\n", slot, slotResult);
                    break;

                default:
                    sprintf(&buf[strlen(buf)], "Error: Slot %d returned invalid CCV_STATE (%d).\n", slot, slotResult);
                    break;
            }

        } else {
            if ( (endSlot - startSlot) == 1) {
				// Single slot specified, but that slot is not the right instrument
                checker_result = CCV_ABORTED;
            //    sprintf(&buf[strlen(buf)], "Slot %d aborted.Incorrect Instrument in slot: %s\n", slot, GetSlotType(slot));
            }   
        }   

    } // end for (slot)

    StiTraceForEnvision ( buf, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
    (*unloadTest)();
    checkerLoopStateVariable = 11;

    delete testExec;

    threadRunning=0;
    return 0;
}


//dut site power-cycle - where to detect?

DRIVER_API int StartDiag (char *diag_name, int slot, VERIFY_TYPE vtype,unsigned int * extm_abort_flag)
{
     void       *handle;
     char *extm_dir;
     char load_file[512];
     char buffer[2048];
     char module_name[128];
     char ltx_dir[1024];


     if (strlen(diag_name)<128)
        strcpy (module_name, diag_name);
     else
     {
        strncpy (module_name, diag_name, 127);
        module_name[127]='\0';
        StiTraceForEnvision("WARNING: StartDiag - maximum string length exceeded!" , STITRACE_INVENTORY, STITRACE_STATUS_ERROR);        
     }


	char *entry = strstr(module_name, " ");
	if (entry)
        *entry = 0; //Getting rid of second parameter (UnixEntry) - obsolete syntax

// if the module name begins with "/" don't use any prefix for the file path
// so we can load any file and not only from /ltx/extm/cx/lib
    if (*module_name == '/')
        strcpy (load_file, module_name);
    else 
    {
        extm_dir = getenv ("LTX_EXTMLIB");
        if (extm_dir == 0)
        {
            EnvisionGetLtxDir(ltx_dir);
            extm_dir=ltx_dir; // "/ltx/extm";
        }
    
        snprintf(load_file, 512, "%s/cx/lib/%s", extm_dir, module_name);
    }

    handle = dlopen(load_file, RTLD_NOW);

    if( handle == NULL )
    {
        sprintf(buffer, "dlopen failed to open %s file, error: %s\n", load_file, dlerror());
        StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);     
        return (0);
    }

     /* find the address of function and data objects */
     typedef CCV_STATE  (*UNIXENTRY)  (int, int, unsigned int *);
     UNIXENTRY fptr;
     fptr = (UNIXENTRY) dlsym(handle, "UnixEntry"); // checking for old syntax
     if (fptr != NULL)
     {
         IDriver::SetTIP (TRUE);
        /* invoke function, passing args ... */
		checker_result = (*fptr)(slot, vtype, NULL/*extm_abort_flag*/);
        IDriver::SetTIP (FALSE);
     }
     else
     {
        OnInitializeDutTest();
        pthread_t thread;
        DIAG_PARAMS p;
        void *statusp;
        p.name=module_name;
        p.handle=handle;
        p.slot=slot;
        p.vtype=(VERIFY_TYPE)(vtype & 0xff); // to remove CCV_FXDIAG flag.

        {
            CheckerLoop(&p);
        }

        //sprintf(buffer, "Ending thread - result: %d", checker_result);
        //StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);       

        OnEndDutTest();
        OnUnloadDutTest();
     }
     dlclose (handle);
     return checker_result;
}

void GetTempDir(char* tempDir)
{
    strcpy(tempDir, "/tmp/");
}

