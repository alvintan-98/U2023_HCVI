///////////////////////////////////////////////////////
//
//              System X SERIES DRIVER
//
///////////////////////////////////////////////////////

#include "Sba/Sba.h" // this is a testscape header - must include before UTL headers

// TODO: temporary workaround - need to remove once header files are fixed
#undef min
#undef max

//#include "Unison.h"
//#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"  // trying to include this in UnisonDriver.h broke
                                // compilation of /vobs/idrivers/cbit/cbit_adapter
#include "dev/UTLDspSupport.h"
#include "system_x.h"
#include "InitTester.h" // for GetIDriverPointer
#include "dev/UTLSystem.h"
#include "Sequencer.h" // for IsSeqRecording()
#include "dev/UTLConnectionManager.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDriver.h"

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h" // for CommonSys::LoadBoardHandler
#include "config/infrastructures/XseriesInfrastruc/loadboard/XseriesLoadBoard.h"
#include "cosmlib/autolog/AutoLog.h"

#include "config/rack_hp34401/DMMGlobals.h"
#include "pwrup.h" // ltx_libs/include for TYPE_CX_TESTHEAD, TYPE_DMX_TESTHEAD, etc
#include "SystemInit.h" // testscape/Source/Core/SolarisPort
#include "classlib/tester.hxx" // ltx_libs for GetTesterDir
#include "extm_opcodes.h" // ltx_drivers/include for EXTM_BOARD_ENTRY
#include "utl_PinML.h"
extern int CX_TH_TYPE;
extern bool LtxSoftwareUnitTest;

#include "MeterMan/MeterMan.h"

#include "target_name.h"
#include "dev/UTLSystemSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLSyncReference.h"
#include "UTL_CosmosExceptions.h"

#include "cap/area/CapArea.h"

/*
//#include "include/xs/XS_Resource.h"
// Needed for PowerUpInitialize
#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
extern int ev_i_am_utlrt;
*/
#include "testerbus/manager/InstrumentTable.h"

using namespace std;
using namespace LTXC;
using namespace UTL;

namespace {
  UTL_DELAY_MANAGER	*delayMgr	= NULL;
  int first_abus_instance = 0;
int const MAX_TRIG_IN_XS(8);
int const MAX_TRIG_OUT_XS(8);

typedef utl_IRWDataM1DIter<SV_STRING> utl_IRWStringM1DIter;

static std::string idPromToString(DUTBoardIDPromS const &IDProm)
{
  switch (IDProm) {
  case DUT_BOARD_MAIN: return "DUT_BOARD_MAIN";
  case DUT_BOARD_AUX1: return "DUT_BOARD_AUX1";
  case DUT_BOARD_AUX2: return "DUT_BOARD_AUX2";
  case DUT_BOARD_AUX3: return "DUT_BOARD_AUX3";
  case DUT_BOARD_AUX4: return "DUT_BOARD_AUX4";
  case DUT_BOARD_AUX5: return "DUT_BOARD_AUX5";
  case DUT_BOARD_AUX6: return "DUT_BOARD_AUX6";
  case DUT_BOARD_AUX7: return "DUT_BOARD_AUX7";
  default: return "Unexpected IDProm";
  }
}

  SYSTEM_X_DRIVER *SYSTEMXDriver = NULL; // Ptr to Unison Driver
  UTL_PROPERTY_MANAGER *systemPropMan = NULL;
  UTL_PROPERTY_MANAGER *viPropMan = NULL;
  UTL_PROPERTY_MANAGER *digitalPropMan = NULL;
  UTL_PROPERTY_MANAGER *dspPropMan = NULL;
  UTL_PROPERTY_MANAGER *dmmPropMgr = NULL;
  SYSTEM_BUS_IO_SETUP_STRUCT *busReadSetup = NULL;
  SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT *noPinBusReadSetup = NULL;
  SYSTEM_DUT_BOARD_DATA_STRUCT *dutBoardReadSetup = NULL;

  //XSystemWrapper class is created to assist in the timely removal of the shared memory segments (that are created inside SystemStartup() function)
  class XSystemWrapper
  {
  public:
    XSystemWrapper() : isSystemStarted(false) {}
    ~XSystemWrapper() {
      if (isSystemStarted)
        ::SystemShutdown();
    }

    bool SystemStartup() {
      isSystemStarted = true;
      return ::SystemStartup();
    }
    int StartEmulation(int slots, void *param) {
      isSystemStarted = true;
      return ::StartEmulation(slots, param);
    }

  private:
    bool isSystemStarted;
  };
  XSystemWrapper systemWrapper;

void UTL_XInit()
{
        // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "UTL_XInit:  ENTERING\n");
        fflush(fp);
    }

  //TODO need to be thread safe
  static bool isDone(false);
  if (isDone)
    return;

  // if here we are on a Xseries (no need to check for it)
  std::string const &testerType(Core::TesterBusIf().getSystemTypeName());
  CX_TH_TYPE = ((!testerType.compare("RX")) ? 1 :
                (!testerType.compare("EX")) ? 2 :
                (!testerType.compare("DX")) ? 3 :
                (!testerType.compare("MX")) ? 4 :
                (!testerType.compare("MX20C")) ? 5 :
                (!testerType.compare("LX")) ? 6 :
                                             0); // default is CX

  // Init Xseries system Environment
  char *ltx_extmlib;
  char *ltx_path;
  char *tester_name;
  char *calibration_dir;
  char dir[4096];
  if (!LtxSoftwareUnitTest) {
    tester_name     = getenv("LTX_TESTER"); // ptomashe_cx_sim
    calibration_dir = getenv("CALFILES"); // /opt/ltx/releases/pt_124941/i686_linux_2.6.9/testers/ptomashe_qfvi_mx_fx_sim/calfiles
    ltx_path        = getenv("LTXHOME");
    ltx_extmlib     = getenv("LTX_EXTMLIB");// if LTX_EXTMLIB exists - use it to load pattertn files

    if (ltx_extmlib == 0)
      snprintf(dir, 4096, "%s/extm/cx/bin/patterns/",ltx_path);
    else
      snprintf(dir, 4096, "%s/cx/bin/patterns/",ltx_extmlib);
    EnvisionSetPatternDir(dir);

    if (ltx_extmlib == 0)
      snprintf(dir, 4096, "%s/extm/cx/cx_data/",ltx_path);
    else
      snprintf(dir, 4096, "%s/cx/cx_data/",ltx_extmlib);
    EnvisionSetVarDir(dir);

    snprintf(dir, 4096, "%s/cx_data/",calibration_dir);
    EnvisionSetCalibrationDir(dir);

    snprintf(dir, 4096, "%s/cx_var/",calibration_dir);
    EnvisionSetLocalVarDir(dir);

    snprintf(dir, 4096, "%s/",calibration_dir);
    EnvisionSetInventoryDir(dir);

    sprintf(dir, "%s/dlog/",GetTesterDir(tester_name)); // defined in tester.hxx
    EnvisionSetDlogDir(dir);

    if (ltx_extmlib == 0)
      snprintf(dir, 4096, "%s/extm",ltx_path);
    else
      snprintf(dir, 4096, "%s",ltx_extmlib);
    EnvisionSetLtxDir(dir);

    // For simulator we need to read user_config to get a testhead type
    sprintf(dir,"%s/pwrup/user_config",GetTesterDir(tester_name)); // defined in tester.hxx
  }
  else {
    // Use current directory for everything
    sprintf(dir,".");

    EnvisionSetCalibrationDir(dir);
    EnvisionSetLocalVarDir(dir);
    EnvisionSetInventoryDir(dir);
    EnvisionSetDlogDir(dir);

    ltx_path = getenv("CUSTOMER_DIR");
    if (ltx_path) {
      snprintf(dir, 4096, "%s/extm",ltx_path);
      EnvisionSetLtxDir(dir);

      snprintf(dir, 4096, "%s/extm/cx/bin/patterns/",ltx_path);
      EnvisionSetPatternDir(dir);

      snprintf(dir, 4096, "%s/extm/cx/cx_data/",ltx_path);
      EnvisionSetVarDir(dir);
    }
    else {
      EnvisionSetLtxDir(dir);
      EnvisionSetPatternDir(dir);
      EnvisionSetVarDir(dir);
    }
  }
  isDone = true;

    if( pwrUpDebug )
    {
        fprintf(fp, "UTL_XInit:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
}


//=========================================================================================================================// 
// SYSTEM_X_DUTBUS_IO_GDT_Instrument CLASS 
//=========================================================================================================================// 
class SYSTEM_X_DUTBUS_IO_GDT_Instrument: public SYSTEM_DUTBUS_IO_GDT_Instrument 
{ 
private:
    enum SYSTEM_X_DUTBUS_IO_GDT_PANEL
    {
        SYSTEM_X_DUTBUS_IO_GDT_PANEL_MAIN,
    };
  
public: 
    SYSTEM_X_DUTBUS_IO_GDT_Instrument(int hwType) : SYSTEM_DUTBUS_IO_GDT_Instrument(hwType) 
    {
        #ifdef TRACE_SYSGDT
        printf("TRACE[SYSGDT] =====> Created SYSTEM_X_DUTBUS_IO_GDT_INSTRUMENT hwType=%d\n", hwType);
        #endif 
	
    } 

    ~SYSTEM_X_DUTBUS_IO_GDT_Instrument() 
    {
    } 
        
    virtual void InitializeSpecific()    
    { 
        #ifdef TRACE_SYSGDT
        printf("TRACE[SYSGDT] => Entering SYSTEM_X_DUTBUS_IO_GDT_Instrument::InitializeSpecific ()\n"); 
        #endif 
 
        if ( GetHardwareType() == SYSTEMXDriver->HWTypeSYS_XIO )
        {
            //Register GDT panel for XIO
            RegisterPanel("system_x",                 // "ssbi"
                          SYSTEM_X_DUTBUS_IO_GDT_PANEL_MAIN,
                          new UTL_GDT_PANEL("GDT_XIO_Link", "system_io.xml", "XIO", SYSTEMXDriver->HWTypeSYS_XIO));

            #ifdef TRACE_SYSGDT
            printf("TRACE[SYSGDT] ==> SYSTEM_X_DUTBUS_IO_GDT_Instrument::InitializeSpecific () -- Registered GDT Panel for XIO\n"); 
            #endif 

            
        }

        #ifdef TRACE_SYSGDT
	printf("TRACE[SYSGDT] => Leaving SYSTEM_X_DUTBUS_IO_GDT_Instrument::InitializeSpecific\n"); 
        #endif 
    
    } 
}; 

// -----------------------------------------------------------------------------------------------


// Waits user answer (usually one letter) from input stream of DataViewer
// Stack of calls of this function is:
//    /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp -    cx_read_from_tester
//    /vobs/testscape/Source/Core/DataCore/DeviceTestObject.cpp - StiDeviceTestObject::PromptBox
//    /vobs/testscape/Source/IDrivers/TesterApi.cpp -             StiTesterApi::PromptBox
//
// pointer to this function is initiated by calling SetExtmReadFromTester(read_from_tester_uop)
// See /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp for SetExtmReadFromTester
void read_from_tester_uop(char* buff)
{
     StringS s;
     printf(buff);
     IO.Scan (IO.Stdin, "%s", s);  
     if (s.Length() > 255)  // parameter buff has length 256
         strncpy(buff,(const char*)s,255);
     else    
         strcpy (buff, (const char*)s);
}

  // helper to minimize slow instantiation of CapArea ita
  Cosmos::CapArea::Pointer &getItaConnectSyncCapArea() {
    static Cosmos::CapArea::Pointer ita;
    if (!ita.valid()) {
      ita = Cosmos::CapArea::rootArea(""); // rootArea "" forces cap connection to current process if any
      ita->setAreaName("Ita.Connect.Sync");
    }
    return ita;
  }
}  // end namespace

int SYSTEM_X_DRIVER::hwTypeDMM34401A = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_X_DRIVER::hwTypeDMM34461A = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_X_DRIVER::hwTypeDMM3458A = UTL_INVALID_HARDWARE_TYPE;

void SYSTEM_X_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "SYSTEM_X_DRIVER::SetBoardIDs:  ENTERING\n");
        fflush(fp);
    }

  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.compare("Xseries"))
  {
    if( pwrUpDebug )
    {
        fprintf(fp, "SYSTEM_X_DRIVER::SetBoardIDs:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
    return; // no tester type found (when no user_config) or not supported here
  }

	//const char *xDigitalName = "TH_PECFX";
	//const char *xDigitalName = "TH_FACFX";

	// The possible SSBA adapter names are:
	// STEPBUSII_ADAP
	// STEPBUSII_ADAP_NEW
	// STEPBUSII_ADAP_TERM
        // STEPBUSIII
  char const *xSystemName = "STEPBUSII"; // Also matches STEPBUSIII

  // Go through the passed boards and set flag to false if it finds boards this driver can
  // control. Otherwise this driver will end up loaded on HF/HFi and it will try to talk to
  // X-series hardware.
  OkayToUnload = true;
  for (UTL_BOARD_ENTRY_LIST::const_iterator bItr(crate_board_info.begin()), bEnd(crate_board_info.end()); OkayToUnload && bItr != bEnd ; ++bItr) {
    char const *brdName(bItr->brd_name);
    if (strlen(brdName) > 0 && strstr(brdName, xSystemName)) {
      OkayToUnload = false;
      UTL_XInit();
      if (UTL_DRIVER_MANAGER::isSimulator()) {
        // one extra entry is needed for the backplane information
        EXTM_BOARD_ENTRY* board_array = new EXTM_BOARD_ENTRY[crate_board_info.size()+1];
        int board;
        for (board = 0; board < crate_board_info.size(); ++board) {
          board_array[board].crate      = crate_board_info[board].crate;
          board_array[board].slot       = crate_board_info[board].slot;
          board_array[board].pfx        = crate_board_info[board].pfx;
          board_array[board].id         = crate_board_info[board].id;
          board_array[board].var        = crate_board_info[board].var;
          board_array[board].rev        = crate_board_info[board].rev;
          board_array[board].bank       = crate_board_info[board].bank;
          board_array[board].spare      = crate_board_info[board].spare;
          board_array[board].snum       = crate_board_info[board].snum;
          board_array[board].hssptr     = NULL;
          board_array[board].hss_offset = 0;
        }

        // create the entry for the testhead 
        board_array[board].crate = 101;
        board_array[board].slot = 0;
        board_array[board].pfx = 956;
        board_array[board].bank = 0;
        board_array[board].spare = 0;
        board_array[board].snum = 0xffffffff;
        board_array[board].hssptr = NULL;
        board_array[board].hss_offset = 0;
        switch (CX_TH_TYPE) {
        case 0: // CX
          board_array[board].id = TYPE_CX_TESTHEAD;
          board_array[board].var = 0;
          board_array[board].rev = 0x4141;
          break;
        case 1: //AMX
          board_array[board].id = TYPE_AMX_TESTHEAD;
          board_array[board].var = 0;
          board_array[board].rev = 0x4141;
          break;
        case 2: // EX
          board_array[board].id = TYPE_EX_TESTHEAD;
          board_array[board].var = 1;
          board_array[board].rev = 0x4141;
          break;
        case 3: // DX
          board_array[board].id = TYPE_DMX_TESTHEAD;
          board_array[board].var = 0;
          board_array[board].rev = 0x4141;
          break;
        case 4: // MX
        case 6: // LX
          board_array[board].id = TYPE_MX_TESTHEAD;
          board_array[board].var = 0;
          board_array[board].rev = 0x4141;
          break;
        case 5: // MX20C
          board_array[board].id = TYPE_MX20C_TESTHEAD;
          board_array[board].var = 20;
          board_array[board].rev = 0x4141;
          break;
        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Thesthead not recognized. EX assumed.",
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);

          board_array[board].id = TYPE_EX_TESTHEAD;
          board_array[board].var = 1;
          board_array[board].rev = 0x4141;
        }

        systemWrapper.StartEmulation(crate_board_info.size()+1, board_array);
#ifdef SYSTEM_X_DEBUG
std::cout << "board_array[" << (crate_board_info.size()+1)
          << "]\ncrate slot pfx-idnn-var-rev-snum   bank spare hssptr hss_offset\n";
for (board = 0; board <= crate_board_info.size(); ++board)
  std::cout << " " << board_array[board].crate
            << std::setw(6) << board_array[board].slot
            << std::setw(4) << board_array[board].pfx << "-" << board_array[board].id << "-" << board_array[board].var
            << "-" << board_array[board].rev << "-" << board_array[board].snum
            << std::setw(5) << board_array[board].bank
            << std::setw(5) << board_array[board].spare
            << std::setw(6) << board_array[board].hssptr
            << std::setw(5) << board_array[board].hss_offset <<std::endl;
#endif
        delete[] board_array;
      }
      else {
          //        if (!systemWrapper.SystemStartup()) {
          Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("SystemXDriver.SetBoardId.SystemStartup"));
          bool stat(systemWrapper.SystemStartup());
          Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("SystemXDriver.SetBoardId.end-SystemStartup"));
          if (!stat) {

          OkayToUnload = true;

    if( pwrUpDebug )
    {
        fprintf(fp, "SYSTEM_X_DRIVER::SetBoardIDs:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }


          return;
        }
      }

      if (!LtxSoftwareUnitTest) {
        // For correct working of "PromtBox" function
        // is needed to initiate the pointer to function in the file
        // /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp
        SetExtmReadFromTester(read_from_tester_uop);
        /*
          SetExtmWriteDlog(utl_write_dlog);
          if (ta_write_to_tester)
            SetExtmWriteToTester(write_to_tester);
          if (ta_read_from_tester)
            SetExtmReadFromTester(read_from_tester);
        */
      }
    }
  }

      if( pwrUpDebug )
    {
        fprintf(fp, "SYSTEM_X_DRIVER::SetBoardIDs:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
}

UTL_DRIVER::UTL_BOARD_ENTRY_LIST &SYSTEM_X_DRIVER::GetBoardIDs(bool &OkayToUnload) const
{
  BoardIDs.clear();
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.compare("Xseries")) {
    OkayToUnload = true;
    return BoardIDs; // no tester type found (when no user_config) or not supported here
  }

  if (IsSystemStarted()) {
    int slot;

    StiTestHeadBoard* board;
    for (slot = 0 ; slot < OEM_TOTAL_HSS_SLOTS ; ++slot) {
      board = StiIDriver::GetBaseBoard(slot);
      if (board) {
        UTL_BOARD_ENTRY board_data;
        // fill the board_info_array structure
        board_data.crate = 101;
        board_data.slot  = slot;
        board_data.pfx   = atoi(board->GetEEProm().GetPartNumber());
        board_data.id    = atoi(&(board->GetEEProm().GetPartNumber()[4]));
        board_data.var   = atoi(board->GetEEProm().GetBoardVersion());
        board_data.rev   = board->GetEEProm().GetBoardRevision()[0] * 256 + board->GetEEProm().GetBoardRevision()[1];

        board_data.bank = 0;
        board_data.spare = 0;
        board_data.snum = atoi(board->GetEEProm().GetSerialNumber());
//      board_data.hssptr = NULL;
        board_data.hss_offset = 0;
        strncpy(board_data.brd_name, "", MAX_BRD_NAME_LEN);
        BoardIDs.push_back(board_data);
      }
    }
  }

  OkayToUnload = BoardIDs.empty();
  return BoardIDs;
}

////

static int SYSTEM_X_DEBUG_FLAG = 0;

// TODO: revise this
//class SYSTEM_ABUS_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<SYS_CONNECT_PATH> {
//public:
//    SYSTEM_ABUS_PR_CONNECT_STATE( );
//    void Write(const utl_IPinML& pins, const SYSConnectPathS& value);
//};

// constructor creates single object
SYSTEM_X_DRIVER::SYSTEM_X_DRIVER() :
  UTL_DRIVER(SYSTEM_X_NAME, SYSTEM_NAME, SYSTEM_X_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  HWTypeSYS_ABUS        = RegisterHardwareType("ABUS");
  hwTypeDMM34401A   = RegisterHardwareType(UTL_DMM_HWTYPE_DMM34401A);
  hwTypeDMM3458A    = RegisterHardwareType(UTL_DMM_HWTYPE_DMM3458A);
  hwTypeDMM34461A   = RegisterHardwareType(UTL_DMM_HWTYPE_DMM34461A);
#if 0
  HWTypeSYS_DMMURV5     = RegisterHardwareType("DMMURV5");
#endif
  HWTypeSYS_SSBASYNC    = RegisterHardwareType("SSBASYNC");
  HWTypeSYS_PXISYNC     = RegisterHardwareType("PXISYNC");
  HWTypeSYSX_TRIGGERIN  = RegisterHardwareType("SYSTRIGIN");
  HWTypeSYSX_TRIGGEROUT = RegisterHardwareType("SYSTRIGOUT");
  HWTypeSYS_XIO         = RegisterHardwareType("XIO");
  HWTypeOVI             = RegisterHardwareType("OVI");              //  <-- why do we need this

  HWTypeSYS_PINLESS     = RegisterPinlessHardwareType("SYSTEM");
}

SYNCBUS_LINE SYSTEM_X_DRIVER::GetTriggerSyncLine(UINT instance)
{
  if (SeqTriggerSyncLines.find(instance) != SeqTriggerSyncLines.end())
    return ((SYNCBUS_LINE)(SeqTriggerSyncLines[instance] & 0xF));
  else 
    return SYNCBUS_LINE_DISABLED;
}

UINT SYSTEM_X_DRIVER::GetTriggerSource(UINT instance)
{
    if (SeqTriggerSyncLines.find(instance) != SeqTriggerSyncLines.end())
    {
      if ( (SeqTriggerSyncLines[instance] >> 4) == SYNC_REF_SOURCE_CPU )
        return (UINT)SYNC_REF_SOURCE_CPU;
      else if ( (SeqTriggerSyncLines[instance] >> 4) == SYNC_REF_SOURCE_SEQUENCE )
        return (UINT)SYNC_REF_SOURCE_SEQUENCE;
    }

    // if we ever reach here; just default to _SOURCE_CPU
    return (UINT)SYNC_REF_SOURCE_CPU;
}

void SYSTEM_X_DRIVER::SetTriggerSyncLine(UINT instance, UINT line)
{
        SeqTriggerSyncLines[instance] = line;
}

void SYSTEM_X_DRIVER::DeleteTriggerSyncLine(UINT instance)
{
        SeqTriggerSyncLines.erase(instance);
}

void SYSTEM_X_DRIVER::InitializeEntirePropertyCache ()
{
        SeqTriggerSyncLines.clear();
    for (int i = 0 ; i < GetPropertiesNum() ; i++)
        if (GetProperty (i))
            GetProperty (i)->InitializeCache();
}


void SYSTEM_X_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
  UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
  StiSba                     *ssba     = static_cast<StiSba *>(GetIDriverPointer(TH_SLOT_SSBA));
  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    InitializeEntirePropertyCache();
    UTL_XS_SystemDriver(UTL_XS_SYSTEM_DRIVER_PRE_LOAD);
    break;
  case UTL_DRIVER_EVENT_POWER_CYCLED:
      ssba->InitDutSite();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
  case UTL_DRIVER_EVENT_PROGRAM_START:
  case UTL_DRIVER_EVENT_FOCUS_CAL_START:
  {
// upon program start we check to see if the dut power is on and if it has been cycled
// we report an error to the user if the power is off
// if the power was cycled we call UTL_DRIVER_MANAGER::ProcessEvent(UTL_DRIVER_EVENT_POWER_CYCLED);
// DetectDutPowerCycle()
// Return values:
//   0 = Dut Site or Testhead power is currently off.
//   1 = No Interruption in power
//  -1 = Power was off, but is on again.
//  -2 = Bus fault ... (restart tester required)
    if (!UTL_DRIVER_MANAGER::isSimulator())
    {
      int dut_sts = DetectDutPowerCycle();
      if (dut_sts == -1)
      {
         UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
         dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_POWER_CYCLED);
      }
      else if (dut_sts == 0 && driver_event != UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD) // if we try to report an error on post unload the tester hangs
      {
         UTL_ReportError(UTL_ERR_GENERIC_CRITICAL , "DUT POWER OFF: Please turn the dut power on",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
    }


    break;
  }
//  case UTL_DRIVER_EVENT_PROGRAM_RESET:
//  case UTL_DRIVER_EVENT_SYSTEM_RESET:
//    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
#if 0
    ssba->SyncBusInit(1);
    ssba->SyncBusInit(33);
    ssba->SyncBusInit(65);
    ssba->SyncBusInit(97);
    for ( int idx = 0; idx < 8; ++idx) {
      ssba->SeqTriggerDisableSysSyncBusLine((SYNCBUS_LINE)idx); // disconnect output trigger
      ssba->CPUTriggerDisableSysSyncBusLine((SYNCBUS_LINE)idx); // disconnect cpu trigger
    }
#endif
    if (IsSeqRecording()) {
      ssba->EndSequenceRecording();
    }
    UTL_XS_SystemDriver(UTL_XS_SYSTEM_DRIVER_POST_LOAD);
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
#if 0
    ssba->SyncBusInit(TH_SLOT_SSBA);
#endif
    if (IsSeqRecording()) {
      ssba->EndSequenceRecording();
    }
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST:
    if (IsSeqRecording()) {
      UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CloseStoredState();
      ssba->EndSequenceRecording();
    }
    SysSyncReferenceMgr::Instance()->clearAllSyncRefBySectionNum();
    UTL_XS_SystemDriver(UTL_XS_SYSTEM_DRIVER_END_OF_TEST);
		UTL_WAVEFORM_MANAGER::GetDSPInstance()->SetPrepared(false);
		UTL_WAVEFORM_MANAGER::GetSERDESInstance()->SetPrepared(false);
		UTL_WAVEFORM_MANAGER::GetVIInstance()->SetPrepared(false);
    break;
  case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
    break;
  case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
    break;
  case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
    break;
  case UTL_DRIVER_EVENT_POST_INITIALIZE:
  {
    // Call TPA initialization
    UTL_XS_SystemDriver(UTL_XS_SYSTEM_DRIVER_INIT_TPA);
    // Initialize PXISyncs if they exist
    try {
      static std::string const pxiSyncRsrcName("PXISYNC");
      if (Core::Resource(pxiSyncRsrcName).any()) {
        Cosmos::CapArea::Pointer &ita(getItaConnectSyncCapArea());
        if (ita.valid()) {
          ita->setS("HwContext.Resource", pxiSyncRsrcName);
          // Assure all PXISYNC SyncLines clear in PXISyncConnect::makeConn
          for (int line=0; line<8; ++line) {
            ita->setI("Generator",   ~line);
            ita->setI("Destination", ~line);
          }
        }
      }
    }
    // UTL_COSMOS_HANDLE_EXCEPTIONS handles exceptions thrown by lc-comp Cosmos/Core methods
    // and reports them to UTL_ReportError. Cap area throws lc-comp/cosmos exceptions.
    // Throw exception if there is an error initializing (disconnecting) PXISYNC SyncRef
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, StringS("SYSTEM_X_DRIVER::ProcessEvent(): Error initializing PXISYNC trigger lines"));
    break;
  }
  default:
    break;
  } // switch (driver_event)
} // SYSTEM_X_DRIVER::ProcessEvent()

//
//              keep instance name below lower case
//
extern "C" UTL_DRIVER* get_system_x_driver_instance()
{
  if (!SYSTEMXDriver) {
    SYSTEMXDriver = new SYSTEM_X_DRIVER();
  }
  return SYSTEMXDriver;
}


//##############################################################################
//##############################################################################
//##
//##   SYSTEM CONNECT DRIVER
//##
//##############################################################################
//##############################################################################


DMMMeasureModeS SysModetoDvmMode (SYSConnectModeS mode)
    {
    switch (mode)
        {
        case SYS_DMM_MODE_MEASURE_V:   return (DMM_MODE_MEASURE_V);
        case SYS_DMM_MODE_MEASURE_I:   return (DMM_MODE_MEASURE_I);
        case SYS_DMM_MODE_MEASURE_R2W:   return (DMM_MODE_MEASURE_R2W);
        case SYS_DMM_MODE_MEASURE_R4W:   return (DMM_MODE_MEASURE_R4W);
        default: return (DMM_MODE_MEASURE_V);
        }
    }

bool isDvmMode(SYSConnectModeS& mode)
    {
    if ( (SYS_DMM_MODE_MEASURE_V == mode)
         || (SYS_DMM_MODE_MEASURE_I == mode)
         || (SYS_DMM_MODE_MEASURE_R2W == mode)
         || (SYS_DMM_MODE_MEASURE_R4W == mode) )
        return(true);
    return(false);
    }

UTL_SYS_BUS SlotToBus(int slot)
    {
    
    int cage = slot/32;

    // Set up the cage enumerations
    if      (cage == 0) return (UTL_SYS_BUS_CAGE1_ABUS);
    else if (cage == 1) return (UTL_SYS_BUS_CAGE2_ABUS);
    else if (cage == 2) return (UTL_SYS_BUS_CAGE3_ABUS);
    else return (UTL_SYS_BUS_CAGE4_ABUS);
    }

//================================================================================
// FIND THE BEST CONNECTION
//
// The best connection is the first connection found that has the smallest mismatch.
// The mismatch is the OR of the connection points minus the AND of the points.  A
// perfect match will result in 0 mismatch
//================================================================================
void GetBestConnection(SITE s1, SITE s2, int p1, int p2,
                       UTL_ABUS_CONNECT_QUERY_STRUCT& connect_1,
                       UTL_ABUS_CONNECT_QUERY_STRUCT& connect_2,
                       unsigned usage1, unsigned usage2, unsigned usage_sys,
                       int& cindex1, int& cindex2, int& cmismatch, 
                       unsigned& rcp1, unsigned& rcp2)
    {
    unsigned cp1 = 0;
    unsigned cp2 = 0;
    int tmismatch = 0;
    bool cross_bus_match = false;
    
    unsigned tmp1, tmp2;
    unsigned save1 = 0;
    unsigned save2 = 0;
    
    int conn_num1 = connect_1.ConnectionNum[s1][p1];
    int conn_num2 = connect_2.ConnectionNum[s2][p2];
    
    cindex1 = -1;
    cindex2 = -1;
    cmismatch = 10000;  // Not magic, just bigger than 32 so anything calculated is less
    
    for (int ci1 = 0; ci1 < conn_num1; ci1++)
        {
        for (int ci2 = 0; ci2 < conn_num2; ci2++)
            {
            cp1 = connect_1.ConnectionPoints[s1][p1][ci1];
            cp2 = connect_2.ConnectionPoints[s2][p2][ci2];
            
            // First check to make sure there is no conflict with previous usage
            if (((cp1 & usage1) == 0) && ((cp2 & usage2) == 0) && (((cp1 | cp2) & usage_sys) == 0))   
                {
                // Then see if there is a match using same buses
                if (cp1 & cp2)
                    {
                    unsigned data = ((cp1 | cp2) & ~(cp1 & cp2));
                    
                    for ( tmismatch = 0; data; data &= (data-1))
                        tmismatch++;  // Number of mismatches
                    
                    // Check for a previous best match and compare
                    if (cindex1 != -1)
                        {
                        if (tmismatch < cmismatch)  // New smaller than previous
                            {
                            // New best match
                            rcp1 = cp1;     // Return connection in case calbus->abus bits added
                            rcp2 = cp2; 
                            cindex1 = ci1;
                            cindex2 = ci2;
                            cmismatch = tmismatch;
                            }
                        }
                    else  // No previous best match
                        {
                        // New best match
                        rcp1 = cp1;     // Return connection in case calbus->abus bits added
                        rcp2 = cp2; 
                        cindex1 = ci1;
                        cindex2 = ci2;
                        cmismatch = tmismatch;
                        }
                    }
                }
            }
        }
    if (cindex1 == -1)  // If we didn't find a connection yet try again with calbus->abus
        {
        for (int ci1 = 0; ci1 < conn_num1; ci1++)
            {
            for (int ci2 = 0; ci2 < conn_num2; ci2++)
                {
                cp1 = connect_1.ConnectionPoints[s1][p1][ci1];
                cp2 = connect_2.ConnectionPoints[s2][p2][ci2];
                
                // First check to make sure there is no conflict with previous usage
                if (((cp1 & usage1) == 0) && ((cp2 & usage2) == 0) && (((cp1 | cp2) & usage_sys) == 0))   
                    {
                    // Any calbus connection points that can be connected to
                    // abus and abus connections on the other pin?
                    if ((cp1 & UTL_ANY_CALBUS_TO_ANA) && (cp2 & UTL_ANY_ABUS))   
                        {
                        // Convert the calbus bits in cp1 to the abus bits they can be connected to.
                        tmp1 = cp1;
                        if(tmp1 & UTL_CALBUS_HF)
                            tmp1 = (tmp1 & ~UTL_CALBUS_HF) | (UTL_ABUS_3 | UTL_CAL_HF_ANA3);
                        if(tmp1 & UTL_CALBUS_LS) 
                            tmp1 = (tmp1 & ~UTL_CALBUS_HS) | (UTL_ABUS_4 | UTL_CAL_HS_ANA4);
                        if(tmp1 & UTL_CALBUS_LF) 
                            tmp1 = (tmp1 & ~UTL_CALBUS_LF) | (UTL_ABUS_1 | UTL_CAL_LF_ANA1);
                        if(tmp1 & UTL_CALBUS_LS) 
                            tmp1 = (tmp1 & ~UTL_CALBUS_LS) | (UTL_ABUS_2 | UTL_CAL_LS_ANA2);
                        
                        // Make sure the abus connections are available and match
                        if (((tmp1 & usage1) == 0) && ((tmp1 & usage_sys) == 0) && ((tmp1 & cp2) != 0))
                            {
                            tmp2 = tmp1 & ~UTL_ANY_ANA_TO_CALBUS; // Remove the cal to abus bits for lower mistmatch
                            unsigned data = ((tmp2 | cp2) & ~(tmp2 & cp2));
                            
                            for ( tmismatch = 0; data; data &= (data-1))
                                tmismatch++;  // Number of 1's in mismatch
                            
                            // Check for a previous best match and compare
                            if (cindex1 != -1)
                                {
                                if (tmismatch < cmismatch)  // New smaller than previous
                                    {
                                    // New best match
                                    rcp1 = cp1 | (tmp1 & UTL_ANY_ANA_TO_CALBUS); 
                                    rcp2 = cp2; 
                                    cindex1 = ci1;
                                    cindex2 = ci2;
                                    save1 = tmp1;
                                    cmismatch = tmismatch;
                                    }
                                }
                            else  // No previous best match
                                {
                                // New best match
                                rcp1 = cp1 | (tmp1 & UTL_ANY_ANA_TO_CALBUS); 
                                rcp2 = cp2; 
                                cindex1 = ci1;
                                cindex2 = ci2;
                                cmismatch = tmismatch;
                                }
                            }
                        }
                    // See if cp2 has the cal entries
                    else if ((cp2 & UTL_ANY_CALBUS_TO_ANA) && (cp1 & UTL_ANY_ABUS))   
                        {
                        // Convert the calbus bits in cp1 to the abus bits they can be connected to.
                        tmp1 = cp2;
                        if(tmp1 & UTL_CALBUS_HF)
                            tmp1 = (tmp1 & ~UTL_CALBUS_HF) | (UTL_ABUS_3 | UTL_CAL_HF_ANA3);
                        if(tmp1 & UTL_CALBUS_LS) 
                            tmp1 = (tmp1 & ~UTL_CALBUS_HS) | (UTL_ABUS_4 | UTL_CAL_HS_ANA4);
                        if(tmp1 & UTL_CALBUS_LF) 
                            tmp1 = (tmp1 & ~UTL_CALBUS_LF) | (UTL_ABUS_1 | UTL_CAL_LF_ANA1);
                        if(tmp1 & UTL_CALBUS_LS) 
                            tmp1 = (tmp1 & ~UTL_CALBUS_LS) | (UTL_ABUS_2 | UTL_CAL_LS_ANA2);
                        
                        // Make sure the abus connections are available and match
                        if (((tmp1 & usage1) == 0) && ((tmp1 & usage_sys) == 0) && ((tmp1 & cp1) != 0))
                            {
                            tmp2 = tmp1 & ~UTL_ANY_ANA_TO_CALBUS; // Remove the cal to abus bits for lower mistmatch
                            unsigned data = ((tmp2 | cp1) & ~(tmp2 & cp1));
                            
                            for ( tmismatch = 0; data; data &= (data-1))
                                tmismatch++;  // Number of 1's in mismatch
                            
                            // Check for a previous best match and compare
                            if (cindex1 != -1)
                                {
                                if (tmismatch < cmismatch)  // New smaller than previous
                                    {
                                    // New best match
                                    rcp1 = cp1; 
                                    rcp2 = cp2 | (tmp1 & UTL_ANY_ANA_TO_CALBUS); 
                                    cindex1 = ci1;
                                    cindex2 = ci2;
                                    save1 = tmp1;
                                    cmismatch = tmismatch;
                                    }
                                }
                            else  // No previous best match
                                {
                                // New best match
                                rcp1 = cp1; 
                                rcp2 = cp2 | (tmp1 & UTL_ANY_ANA_TO_CALBUS); 
                                cindex1 = ci1;
                                cindex2 = ci2;
                                cmismatch = tmismatch;
                                }
                            }
                        }
                    }
                }
            }
        }
    }



const char* mode_to_string(SYSConnectModeS mode)
    {
    switch (mode)
        {
        case SYS_DSP_MODE_SE:   return ("SYS_DSP_MODE_SE");
        case SYS_DSP_MODE_SE_SHORTED:   return ("SYS_DSP_MODE_SE_SHORTED");
        case SYS_DSP_MODE_DIFF:   return ("SYS_DSP_MODE_DIFF");
        case SYS_DSP_MODE_DIFF_SHORTED:   return ("SYS_DSP_MODE_DIFF_SHORTED");
        case SYS_DSP_MODE_DIFF_AC:   return ("SYS_DSP_MODE_DIFF_AC");
        case SYS_DSP_MODE_DIFF_AC_SHORTED:   return ("SYS_DSP_MODE_DIFF_AC_SHORTED");
        case SYS_DSP_MODE_PSEUDO_DIFF:   return ("SYS_DSP_MODE_PSEUDO_DIFF");
        case SYS_VI_MODE_LOCAL:   return ("SYS_VI_MODE_LOCAL");
        case SYS_VI_MODE_REMOTE:   return ("SYS_VI_MODE_REMOTE");
        case SYS_VI_MODE_REMOTE_HIZ:   return ("SYS_VI_MODE_REMOTE_HIZ");
        case SYS_VI_MODE_VM:   return ("SYS_VI_MODE_VM");
        case SYS_VI_MODE_SE:   return ("SYS_VI_MODE_SE");
        case SYS_VI_MODE_DIFF:   return ("SYS_VI_MODE_DIFF");
        case SYS_DIGITAL_MODE_SE_SHORTED:   return ("SYS_DIGITAL_MODE_SE_SHORTED");
	case SYS_DIGITAL_MODE_LOCAL:   return ("SYS_DIGITAL_MODE_LOCAL");
        case SYS_DMM_MODE_MEASURE_V:   return ("SYS_DMM_MODE_MEASURE_V");
        case SYS_DMM_MODE_MEASURE_I:   return ("SYS_DMM_MODE_MEASURE_I");
        case SYS_DMM_MODE_MEASURE_R2W:   return ("SYS_DMM_MODE_MEASURE_R2W");
        case SYS_DMM_MODE_MEASURE_R4W:   return ("SYS_DMM_MODE_MEASURE_R4W");
        case SYS_MODE_ABUS:   return ("SYS_MODE_ABUS");
        default: return ("unknown mode");
        }
    }

const char* path_to_string(SYSConnectPathS mode)
    {
    switch (mode)
        {
        case SYS_PATH_INSTRUMENT:   return ("Instrument");
        case SYS_PATH_DUT:          return ("DUT");
        case SYS_PATH_RIPPLE:       return ("Ripple");
        default: return ("unknown path");
        }
    }

const char* bus_to_string(UTL_SYS_BUS bus)
    {
    switch (bus)
        {
        case UTL_SYS_BUS_SYSTEM_ABUS:   return ("System Bus");
        case UTL_SYS_BUS_CAGE0_ABUS:    return ("cage0");
        case UTL_SYS_BUS_CAGE1_ABUS:    return ("cage1");
        case UTL_SYS_BUS_CAGE2_ABUS:    return ("cage2");
        case UTL_SYS_BUS_CAGE3_ABUS:    return ("cage3");
        case UTL_SYS_BUS_CAGE4_ABUS:    return ("cage4");
        default: return ("unknown bus");
        }
    }

MULTI_CAGE bus_to_multicage(UTL_SYS_BUS bus)
    {
    switch (bus)
        {
        case UTL_SYS_BUS_SYSTEM_ABUS:   return (CAGES_0);  // What should it be?
        case UTL_SYS_BUS_CAGE0_ABUS:    return (CAGES_0);
        case UTL_SYS_BUS_CAGE1_ABUS:    return (CAGES_1);
        case UTL_SYS_BUS_CAGE2_ABUS:    return (CAGES_2);
        case UTL_SYS_BUS_CAGE3_ABUS:    return (CAGES_3);
        case UTL_SYS_BUS_CAGE4_ABUS:    return (CAGES_4);
        default: return (CAGES_0);
        }
    }

SINGLE_CAGE bus_to_singlecage(UTL_SYS_BUS bus)
    {
    switch (bus)
        {
        case UTL_SYS_BUS_SYSTEM_ABUS:   return (CAGE_0);  // What should it be?
        case UTL_SYS_BUS_CAGE0_ABUS:    return (CAGE_0);
        case UTL_SYS_BUS_CAGE1_ABUS:    return (CAGE_1);
        case UTL_SYS_BUS_CAGE2_ABUS:    return (CAGE_2);
        case UTL_SYS_BUS_CAGE3_ABUS:    return (CAGE_3);
        case UTL_SYS_BUS_CAGE4_ABUS:    return (CAGE_4);
        default: return (CAGE_0);
        }
    }


void dump_connect_query(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, const char* note)
    {
    printf ("Connect query struct: %s:   Path: %s, Mode: %s\n", note, path_to_string(qs.Path), mode_to_string(qs.Mode));
    int s = qs.ConnectionNum.GetSize();
    
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
        for (int c = 0; c < s; c++)
            {
            int s2 = qs.ConnectionNum[*siter][c];
            printf ("ConnectionNum[Site %d][%d] = %d\n",int(*siter), c, qs.ConnectionNum[*siter][c]);
            for (int c2 = 0; c2 < s2; c2++)
                {
                printf ("\tConnectionID[Site %d][%d][%d] = %d    ",int(*siter), c, c2,
                        qs.ConnectionID[*siter][c][c2]);
                printf ("ConnectionPoints[Site %d][%d][%d] = 0X%0X\n",int(*siter), c, c2,
                        qs.ConnectionPoints[*siter][c][c2]);
                
                }
            }
        }
    }

void dump_bus_usage(const char* note)
    {
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    int usage = 0;
    printf ("==============================================\n");
    printf ("   Bus Usage %s\n", (note == 0 ? "": note));
    printf ("==============================================\n");
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_SYSTEM_ABUS);
    printf ("System bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE0_ABUS);
    printf ("Cage 0 bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE1_ABUS);
    printf ("Cage 1 bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE2_ABUS);
    printf ("Cage 2 bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE3_ABUS);
    printf ("Cage 3 bus = 0x%0X\n",usage); 
    printf ("==============================================\n");
    }


int mode_to_prop_mgr (SYSConnectModeS mode, UTL_PROPERTY_MANAGER*& pmgr, int& ConnProp, int& QueryProp, const char*& PMgr_name)
    {
    switch (mode)
        {
        case SYS_DSP_MODE_SE:                       // Single-ended
        case SYS_DSP_MODE_SE_SHORTED:               // Single-ended on two analog bus lines
        case SYS_DSP_MODE_DIFF:                     // Differential
        case SYS_DSP_MODE_DIFF_SHORTED:             // Differential on four lines
        case SYS_DSP_MODE_DIFF_AC:                  // AC differential
        case SYS_DSP_MODE_DIFF_AC_SHORTED:          // AC differential on four lines
        case SYS_DSP_MODE_PSEUDO_DIFF:              // Pseudo-differential
            // Save the Property Mgr prt and property for connect WriteProperty.
            pmgr = dspPropMan;
            ConnProp = UTL_DSP_PR_ABUS_CONNECT_SETUP;
            QueryProp = UTL_DSP_PR_ABUS_CONNECT_QUERY;
            PMgr_name = "DSP Property Manager";
            return (1);  
                    
        case SYS_VI_MODE_LOCAL:                     // Local
        case SYS_VI_MODE_REMOTE:                    // Remote
        case SYS_VI_MODE_REMOTE_HIZ:                // Remote with high impedance
        case SYS_VI_MODE_VM:                        // Voltmeter
        case SYS_VI_MODE_SE:                        // Single-ended for VIs
        case SYS_VI_MODE_DIFF:                      // Differential for VIs
            // Save the Property Mgr prt and property for connect WriteProperty.
            pmgr = viPropMan;
            ConnProp = VI_PR_ABUS_CONNECT_SETUP;
            QueryProp = VI_PR_ABUS_CONNECT_QUERY;
            PMgr_name = "VI Property Manager";
            return (1);
                    
        case SYS_DIGITAL_MODE_SE_SHORTED:   
            pmgr = digitalPropMan;
            ConnProp = DIGITAL_PR_ABUS_CONNECT_SETUP;
            QueryProp = DIGITAL_PR_ABUS_CONNECT_QUERY;
            PMgr_name = "DIG Property Manager";
            return (1);
                
        case SYS_DMM_MODE_MEASURE_V:                // Measure voltage
        case SYS_DMM_MODE_MEASURE_I:                // Measure current
        case SYS_DMM_MODE_MEASURE_R2W:              // Measure resistance: 2-wire
        case SYS_DMM_MODE_MEASURE_R4W:              // Measure resistance: 4-wire
        case SYS_MODE_ABUS:                         // DUT to ABUS
            // Save the Property Mgr prt and property for connect WriteProperty.
            pmgr = systemPropMan;
            ConnProp = SYSTEM_PR_ABUS_CONNECT_SETUP;
            QueryProp = SYSTEM_PR_ABUS_CONNECT_QUERY;
            PMgr_name = "SYSTEM Property Manager";
            return (1);
                    
        case SYS_DIGITAL_MODE_LOCAL:   
            pmgr = digitalPropMan;
            ConnProp = DIGITAL_PR_ABUS_CONNECT_SETUP;
            QueryProp = DIGITAL_PR_ABUS_CONNECT_QUERY;
            PMgr_name = "DIG Property Manager";
            return (1);
                
        default:
            
            break;
                
            }
    return(0);
    }
UINT ConnectCalToABus (UTL_SYS_BUS bus1, unsigned cp1)
    {
    UINT stistatus = 0;
    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);

    if(SYSTEM_X_DEBUG_FLAG)
        {
        printf ("**********************************************************************\n");
        printf ("System Cal to ABus Connection: from %s using lines 0x%0x\n",
                bus_to_string(bus1), cp1);
        }
    if (cp1 & UTL_CAL_LF_ANA1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cal LF to ABus1 on %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_1, CAL_FORCE_LOW );
        }

    if (cp1 & UTL_CAL_LS_ANA2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cal LS to ABus2 on %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_2, CAL_SENSE_LOW );
        }

    if (cp1 & UTL_CAL_HF_ANA1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cal HF to ABus1 on %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_1, CAL_FORCE_HIGH );
        }

    if (cp1 & UTL_CAL_HS_ANA2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cal HS to ABus2 on %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_2, CAL_SENSE_HIGH );
        }

    if (cp1 & UTL_CAL_HF_ANA3)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cal HF to ABus3 on %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_3, CAL_FORCE_HIGH );
        }

    if (cp1 & UTL_CAL_HS_ANA4)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cal HS to ABus4 on %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_4, CAL_SENSE_HIGH );
        }

    if(SYSTEM_X_DEBUG_FLAG)
        printf ("**********************************************************************\n");

    return (stistatus);
    }

UINT DisconnectCalToABus (UTL_SYS_BUS bus1, unsigned cp1)
    {
    UINT stistatus = 0;
    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);

    if(SYSTEM_X_DEBUG_FLAG)
        {
        printf ("**********************************************************************\n");
        printf ("System Cal to ABus Disconnection: from %s using lines 0x%0x\n",
                bus_to_string(bus1), cp1);
        }
    if (cp1 & UTL_CAL_LF_ANA1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cal LF to ABus1 on %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_1, CAL_FORCE_LOW );
        }

    if (cp1 & UTL_CAL_LS_ANA2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cal LS to ABus2 on %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_2, CAL_SENSE_LOW );
        }

    if (cp1 & UTL_CAL_HF_ANA1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cal HF to ABus1 on %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_1, CAL_FORCE_HIGH );
        }

    if (cp1 & UTL_CAL_HS_ANA2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cal HS to ABus2 on %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_2, CAL_SENSE_HIGH );
        }

    if (cp1 & UTL_CAL_HF_ANA3)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cal HF to ABus3 on %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_3, CAL_FORCE_HIGH );
        }

    if (cp1 & UTL_CAL_HS_ANA4)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cal HS to ABus4 on %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectAnalogToCal(bus_to_singlecage(bus1), ABUS_LINE_4, CAL_SENSE_HIGH );
        }

    if(SYSTEM_X_DEBUG_FLAG)
        printf ("**********************************************************************\n");

    return (stistatus);
    }


UINT ConnectSysBus (UTL_SYS_BUS bus1, UTL_SYS_BUS bus2, unsigned cp1, unsigned cp2)
    {
    UINT stistatus = 0;
    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);

    if(SYSTEM_X_DEBUG_FLAG)
        {
        printf ("**********************************************************************\n");
        printf ("System Bus Connection: from %s to %s using lines 0x%0x to 0x%0x\n",
                bus_to_string(bus1), bus_to_string(bus2), cp1, cp2);
        }
    if (cp1 & UTL_ABUS_1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus1 to %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_1);
        }
    if (cp1 & UTL_ABUS_2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus2 to %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_2);
        }
    if (cp1 & UTL_ABUS_3)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus3 to %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_3);
        }
    if (cp1 & UTL_ABUS_4)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus4 to %s\n", bus_to_string(bus1));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_4);
        }
    if (cp2 & UTL_ABUS_1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus1 to %s\n", bus_to_string(bus2));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_1);
        }
    if (cp2 & UTL_ABUS_2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus2 to %s\n", bus_to_string(bus2));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_2);
        }
    if (cp2 & UTL_ABUS_3)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus3 to %s\n", bus_to_string(bus2));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_3);
        }
    if (cp2 & UTL_ABUS_4)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tconnect cx abus4 to %s\n", bus_to_string(bus2));
        stistatus = ssba->ConnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_4);
        }

    if(SYSTEM_X_DEBUG_FLAG)
        printf ("**********************************************************************\n");

    return (stistatus);
    }

UINT DisconnectSysBus (UTL_SYS_BUS bus1, UTL_SYS_BUS bus2, unsigned cp1, unsigned cp2)
    {
    UINT stistatus = 0;
    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
   
    if(SYSTEM_X_DEBUG_FLAG)
        {
        printf ("**********************************************************************\n");
        printf ("System Bus Disconnection: from %s to %s using lines 0x%0x to 0x%0x\n",
                bus_to_string(bus1), bus_to_string(bus2), cp1, cp2);
        }
    if (cp1 & UTL_ABUS_1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus1 to %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_1);
        }
    if (cp1 & UTL_ABUS_2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus2 to %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_2);
        }
    if (cp1 & UTL_ABUS_3)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus3 to %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_3);
        }
    if (cp1 & UTL_ABUS_4)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus4 to %s\n", bus_to_string(bus1));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus1), ABUS_LINE_4);
        }
    if (cp2 & UTL_ABUS_1)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus1 to %s\n", bus_to_string(bus2));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_1);
        }
    if (cp2 & UTL_ABUS_2)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus2 to %s\n", bus_to_string(bus2));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_2);
        }
    if (cp2 & UTL_ABUS_3)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus3 to %s\n", bus_to_string(bus2));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_3);
        }
    if (cp2 & UTL_ABUS_4)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\tdisconnect cx abus4 to %s\n", bus_to_string(bus2));
        stistatus = ssba->DisconnectSysAnalog(bus_to_multicage(bus2), ABUS_LINE_4);
        }

    if(SYSTEM_X_DEBUG_FLAG)
        printf ("**********************************************************************\n");

    return (stistatus);
    }



//================================================================================
//    DISCONNECT
//================================================================================

void Disconnect(const UTL_SYS_CONNECTION& conn, int conn_index)
    {
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    UTL_PROPERTY_MANAGER *tmpPM1, *tmpPM2;
    UTL_ABUS_CONNECT_SETUP_TASK atask =  UTL_ABUS_DISCONNECT_TASK;
   
    int ConnProperty1, ConnProperty2, QueryProperty1, QueryProperty2;
    int success = 0;
    int HWTypeOVI = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("OVI");
    
    const char * tmp_c1_str;
    const char * tmp_c2_str;
    
    SYSConnectPathS tmpPath1, tmpPath2;
    SYSConnectModeS tmpMode1, tmpMode2;
    UnsignedM1D tmpConnectionID1, tmpConnectionID2;
    UnsignedM1D tmpConnectionPoints1, tmpConnectionPoints2;
    
    int conn_saved = 0;
    UINT stistatus = 0;
    
    utl_IPinMLIter piter1, piter2;
    
    //----------------------------------------------------------------------
    // Disconnect side 1
    //----------------------------------------------------------------------
    tmpPath1 = conn.GetPath1();
    tmpMode1 = conn.GetMode1();
    tmpConnectionID1 = conn.GetConnectionID1();
    tmpConnectionPoints1 = conn.GetConnectionPoints1();
    success = mode_to_prop_mgr (tmpMode1, tmpPM1, ConnProperty1, QueryProperty1, tmp_c1_str);
    if (!success) 
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to convert connection mode",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
        }
    
    // Write property to disconnect side 1
    if ((tmpConnectionPoints1 & UTL_ABUS_LOCAL) == UTL_ABUS_LOCAL)
        atask = UTL_ABUS_DISCONNECT_LOCAL_TASK;
    
    UTL_ABUS_CONNECT_SETUP_STRUCT cs1(atask, tmpPath1, tmpMode1, tmpConnectionID1, tmpConnectionPoints1, conn.GetPin2());
    tmpPM1->WriteProperty (ConnProperty1, conn.GetPin1(), cs1);
    
    //----------------------------------------------------------------------
    // Disconnect side 2
    //----------------------------------------------------------------------
    tmpPath2 = conn.GetPath2();
    tmpMode2 = conn.GetMode2();
    tmpConnectionID2 = conn.GetConnectionID2();
    tmpConnectionPoints2 = conn.GetConnectionPoints2();
    success = mode_to_prop_mgr (tmpMode2, tmpPM2, ConnProperty2, QueryProperty2, tmp_c2_str);
    if (!success) 
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to convert connection mode",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
        }
    
    // Write property to disconnect side 2
    UTL_ABUS_CONNECT_SETUP_STRUCT cs2(atask, tmpPath2, tmpMode2, tmpConnectionID2, tmpConnectionPoints2, conn.GetPin2());
    tmpPM2->WriteProperty (ConnProperty2, conn.GetPin2(), cs2);
    
    //----------------------------------------------------------------------
    //    Now update the usage data and check for system interconnects to remove.
    //----------------------------------------------------------------------
    utl_IPinML ipins1(UTL_GetInternalPinML(conn.GetPin1()));
    utl_IPinML ipins2(UTL_GetInternalPinML(conn.GetPin2()));
    for (piter1 = ipins1.Begin(), piter2 = ipins2.Begin();
         !(piter1.End() || piter2.End()); piter1++, piter2++)
        {
        SITE s1 = (*piter1).GetSite();
        SITE s2 = (*piter2).GetSite();
        int pin_index1 = (*piter1).GetPinIndex();
        int pin_index2 = (*piter2).GetPinIndex();
        int slot1 = (*piter1).GetBoardSlot();
        int slot2 = (*piter2).GetBoardSlot();
            
        // Check for DVM connection and use other pin's slot if dvm
        // same cage.
        if (isDvmMode(tmpMode1))  // 1st connection is dvm
            slot1 = slot2;
        if (isDvmMode(tmpMode2))  // 2nd connection is dvm
            slot2 = slot1;
        
        UTL_SYS_BUS bus1 = SlotToBus(slot1);
        UTL_SYS_BUS bus2 = SlotToBus(slot2);

        unsigned cp1 = tmpConnectionPoints1[s1][pin_index1];
        unsigned cp2 = tmpConnectionPoints2[s2][pin_index2];
        
        // Check for system bus conflicts
        //printf("Connection was site %d is %x using %s to %x using %s\n", s1,
        //       cp1, tmp_c1_str, cp2, tmp_c2_str);
        
        // Check for System Abus connection need.  Can't connect cal bus here.
#if 0
        if ((bus1 != bus2) && !(cp1 & UTL_ANY_CALBUS) && !(cp2 & UTL_ANY_CALBUS))
#else
        if ( !(cp1 & UTL_ANY_CALBUS) && !(cp2 & UTL_ANY_CALBUS) )
#endif
            {
            conn_mgr->RemoveBusUsage(UTL_SYS_BUS_SYSTEM_ABUS, (cp1 | cp2));
            stistatus = DisconnectSysBus(bus1, bus2, cp1, cp2);
            }
            
        // Check for CalBus to Abus connection here.
        if (cp1 & UTL_ANY_ANA_TO_CALBUS)
            stistatus = DisconnectCalToABus(bus1, cp1);              
        else if (cp2 & UTL_ANY_ANA_TO_CALBUS)
            stistatus = DisconnectCalToABus(bus2, cp2);        

        // Disconnect the local connections
        conn_mgr->RemoveBusUsage(bus1, cp1);
        conn_mgr->RemoveBusUsage(bus2, cp2);
        }
        
        conn_mgr->DeleteConnection(conn_index);
        }

void SysDisconnect(const SYSTEM_CONNECT_PIN_SETUP_STRUCT &connectStruct)
    {
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    UTL_PROPERTY_MANAGER *tmpPM1, *tmpPM2;

    int ConnProperty1, ConnProperty2, QueryProperty1, QueryProperty2;
    int success = 0;

    const char * tmp_c1_str;
    const char * tmp_c2_str;
    
    SYSConnectPathS tmpPath1, tmpPath2;
    SYSConnectModeS tmpMode1, tmpMode2;
    UnsignedM1D tmpConnectionID1, tmpConnectionID2;    
    UnsignedM1D tmpConnectionPoints1, tmpConnectionPoints2;    

    const UTL_SYS_CONNECTION *conn;
    
    int conn_index = 0;
    
    int conn_saved = 0;
    int conn_match = -1;
    bool found = false;

    bool pinmatch1, pinmatch2, is_cpmu;
    
    UINT stistatus = 0;

    utl_IPinMLIter piter1, piter2;
    
    if(SYSTEM_X_DEBUG_FLAG)
        {
        dump_bus_usage ("\n\t ##################### Start of SysDisconnect");
        conn_mgr->DumpConnection(-1);
        }
    
    // Make sure there are some connections to disconnect

    conn_saved = conn_mgr->GetConnectionNum();

    if (conn_saved == 0)
        {
        //printf ("SysDisconnect: No connections logged to disconnect\n");
        // TODO Generate error
        return;
        }

    // For each connection, look for a matching set of pin lists
    // Search backwards so we can remove connections without restarting the search

    for (conn_match = -1, conn_index = conn_saved; conn_index; conn_index--)
        {
        found = false;
        conn = &(conn_mgr->GetConnection(conn_index - 1));
        
        // If it's a Cpmu connection, only the Pins2 part of the connection may
        // match since the Pins1 connection is dynamic and may differ from call
        // to call. The connection order should not be reversed so the digital
        // pins should always be the Pins2 connection.

        is_cpmu = conn->GetCpmuConnection();
        pinmatch1 = (connectStruct.Pins1 == conn->GetPin1());
        pinmatch2 = (connectStruct.Pins2 == conn->GetPin2());
        
        if (connectStruct.Task == SYSTEM_DISCONNECT_CPMU_PIN_TASK)
            {
            if ((conn->GetCpmuConnection()) && (connectStruct.Pins2 == conn->GetPin2()))
                found = true;
            }
        // Regular user connection
        
        else if (((connectStruct.Pins1 == conn->GetPin1()) && (connectStruct.Pins2 == conn->GetPin2())) ||
                 ((connectStruct.Pins1 == conn->GetPin2()) && (connectStruct.Pins2 == conn->GetPin1())))
            found = true;

        if (found)
            {
            conn_match = conn_index - 1;
            Disconnect(*conn, conn_match);
#if 0
            printf ("Found connection to disconnect.  Index = %d\n", conn_index - 1);
#endif
            }

        //if (conn_match == -1)
        //    printf ("SysDisconnect: No connections logged to disconnect\n");

        if(SYSTEM_X_DEBUG_FLAG)
            {
            dump_bus_usage ("\n\t ##################### End of SysDisconnect");
            conn_mgr->DumpConnection(-1);
            }
        }
    }

void SysDisconnectAll(const SYSTEM_CONNECT_PIN_SETUP_STRUCT &connectStruct)
{
  UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
  UTL_PROPERTY_MANAGER *tmpPM1, *tmpPM2;

  int ConnProperty1, ConnProperty2, QueryProperty1, QueryProperty2;
  int success = 0;

  int HWTypeOVI = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("OVI");

  const char * tmp_c1_str;
  const char * tmp_c2_str;

  SYSConnectPathS tmpPath1, tmpPath2;
  SYSConnectModeS tmpMode1, tmpMode2;
  UnsignedM1D tmpConnectionID1, tmpConnectionID2;
  UnsignedM1D tmpConnectionPoints1, tmpConnectionPoints2;

  int conn_index = 0;
  int conn_saved = 0;
  UINT stistatus = 0;

  utl_IPinMLIter piter1, piter2;

    if(SYSTEM_X_DEBUG_FLAG)
        {
    dump_bus_usage ("\n\t ##################### Start of disconnect all");
    conn_mgr->DumpConnection(-1);
  }

  // Make sure there are some connections to disconnect

  conn_saved = conn_mgr->GetConnectionNum();

    if (conn_saved == 0)
        {
        if(SYSTEM_X_DEBUG_FLAG)
            printf ("SysDisconnect: No connections logged to disconnect\n");
        
      // Make sure the bus usage is clear also
        conn_mgr->ClearConnections();
        return;
        }
    
    //printf ("Disconnect.  There are %d connections to check\n", conn_saved);
    
    UTL_SYS_CONNECTION conn = conn_mgr->GetConnection(0);
    
    // For each connection, look for a matching set of pin lists
    // Search backwards so we can remove connections without restarting the search
    
    for (conn_index = conn_saved; conn_index; conn_index--)
        {
    conn = conn_mgr->GetConnection(conn_index - 1);

    Disconnect(conn, conn_index - 1);
    // No test for matches... all connections disconnected
  }

    // Just in case something is out of sync, clear the bus usage also
    conn_mgr->ClearConnections();

    //if (conn_match == -1)
    //printf ("SysDisconnect: No connections logged to disconnect\n");
    
    if(SYSTEM_X_DEBUG_FLAG) 
        {
    dump_bus_usage ("\n\t ##################### End of disconnect all");
    conn_mgr->DumpConnection(-1);
  }
}


/////////////////////////////////////////////////////////////////////////////////
//
//  Property:  SYSTEM_PR_CONNECT_PIN_SETUP
//
////////////////////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_CONNECT_PIN_SETUP: public UTL_PROPERTY_STRUCT
{
public:
    SYSTEM_X_PR_CONNECT_PIN_SETUP() :
        UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_CONNECT_PIN_SETUP, (UTL_PROPERTY_DESCRIPTION)
                            (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
        {}
    ~SYSTEM_X_PR_CONNECT_PIN_SETUP()
        {}
    void Write(const UTL_GENERIC_STRUCT &Value);
    bool Validate(const UTL_GENERIC_STRUCT &Value) const;
};


bool SYSTEM_X_PR_CONNECT_PIN_SETUP::Validate(const UTL_GENERIC_STRUCT &value) const
    {
    const SYSTEM_CONNECT_PIN_SETUP_STRUCT& connectStruct = (const SYSTEM_CONNECT_PIN_SETUP_STRUCT&)value;
    
    bool valid = false;

    // Pins are UTL_VOIDS on DisconnectAll
    if (connectStruct.Task == SYSTEM_DISCONNECT_ALL_TASK)
        return true;

    if (connectStruct.Pins1.Valid() && connectStruct.Pins2.Valid())
        {
        if ((connectStruct.Pins1.GetNumPins() == connectStruct.Pins2.GetNumPins()) ||
            (connectStruct.Pins1.GetNumPins() == 1 )|| (connectStruct.Pins2.GetNumPins() == 1))
            {
            if (connectStruct.Task == SYSTEM_DISCONNECT_PIN_TASK)
                valid = true;
            else
                {
                // Valid mode values are between 0 and SYS_LAST_CONNECT_MODE
                if ((connectStruct.Mode1 >= SYS_DSP_MODE_SE ) && (connectStruct.Mode1 < SYS_MODE_LAST) &&
                    (connectStruct.Mode2 >= SYS_DSP_MODE_SE ) && (connectStruct.Mode2 < SYS_MODE_LAST))
                    {
                    if ((connectStruct.Path1 >= SYS_PATH_INSTRUMENT ) && (connectStruct.Path1 <= SYS_PATH_RIPPLE ) &&
                        (connectStruct.Path2 >= SYS_PATH_INSTRUMENT ) && (connectStruct.Path2 <= SYS_PATH_RIPPLE ))
                        {
                        valid = true;
                        }
                    else
                        UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid SYS.Connect Path", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                else
                    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid SYS.Connect Mode", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                } 
            }
        else
            UTL_ReportError(UTL_ERR_INVALID_PIN, "SYS.Connect requires the number of pins to be equal, or one pinlist to have one pin", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    else
        UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid SYS.Connect pin", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return valid;
    }


bool internal_single_pin_connect(const UTL_GENERIC_STRUCT &value)
    {
    const SYSTEM_CONNECT_PIN_SETUP_STRUCT& connectStruct = (const SYSTEM_CONNECT_PIN_SETUP_STRUCT&)value;
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    
    UTL_PROPERTY_MANAGER *tmpPM1, *tmpPM2;
    int ConnProperty1, ConnProperty2, QueryProperty1, QueryProperty2;

    bool ret_status = true;

    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
   
    if (connectStruct.Task == SYSTEM_DISCONNECT_PIN_TASK ||
        connectStruct.Task == SYSTEM_DISCONNECT_CPMU_PIN_TASK)
        {
        SysDisconnect(connectStruct);
        return (ret_status);
        }
    if (connectStruct.Task == SYSTEM_DISCONNECT_ALL_TASK)
        {
        SysDisconnectAll(connectStruct);
        return (ret_status);
        }

    if(SYSTEM_X_DEBUG_FLAG)
        {
        dump_bus_usage ("\n\t ################  Start of connect");
        conn_mgr->DumpConnection(-1);
        }
    
    // If this is true, then only the 2nd pin can be used for conn_mgr calls
    bool is_cpmu = (connectStruct.Task == SYSTEM_CONNECT_CPMU_PIN_TASK);
    bool is_local_dig = false;
    
    const char * tmp_c1_str;
    const char * tmp_c2_str;
    
    SYSConnectPathS tmpPath1 = connectStruct.Path1; 
    SYSConnectModeS tmpMode1 = connectStruct.Mode1; 
    
    int num_pins1 = connectStruct.Pins1.GetNumPins();
    int num_pins2 = connectStruct.Pins2.GetNumPins();
    int num1 = 0;
    int num2 = 0;
    int success = 0;
    UINT stistatus = 0;
    int dvm_slot = -1;
    int dvm_cage = -1;

    utl_IPinML IPins1 = UTL_GetInternalPinML(connectStruct.Pins1);
    utl_IPinML IPins2 = UTL_GetInternalPinML(connectStruct.Pins2);
    utl_IPinMLIter piter1, piter2, piterx;
    utl_IRUnsignedM1DIter cniter1, cniter2;

#if 0
    for (piter1 = IPins1.Begin(); !piter1.End(); ++piter1)
	{
        int 	instance 	= (*piter1).GetInstance();
        UINT 	channel 	= (*piter1).GetBoardChannel();
        UINT 	slot 		= (*piter1).GetBoardSlot();
        int  	res 		= (*piter1).GetResource();
        SITE 	site 		= (*piter1).GetSite();
        int  	pin_index 	= (*piter1).GetPinIndex();
        int 	cage 		= slot/32;

		printf( "\t   $$$$$   Pins1 I%5d  Ca%5d Sl%5d Ch%5d Re%5d Si%5d PI%5d\n", instance, cage, slot, channel, res, (int)site, pin_index ); 
	}

    for (piter2 = IPins2.Begin(); !piter2.End(); ++piter2)
	{
        int 	instance 	= (*piter2).GetInstance();
        UINT 	channel 	= (*piter2).GetBoardChannel();
        UINT 	slot 		= (*piter2).GetBoardSlot();
        int  	res 		= (*piter2).GetResource();
        SITE 	site 		= (*piter2).GetSite();
        int  	pin_index 	= (*piter2).GetPinIndex();
        int 	cage 		= slot/32;

		printf( "\t   $$$$$   Pins2 I%5d  Ca%5d Sl%5d Ch%5d Re%5d Si%5d PI%5d\n", instance, cage, slot, channel, res, (int)site, pin_index ); 
	}
#endif

    UnsignedM1D tmpConnectionID1(num_pins1, 0);    
    UnsignedM1D tmpConnectionID2(num_pins2, 0);
    UnsignedM1D tmpConnectionPoints1(num_pins1, 0);    
    UnsignedM1D tmpConnectionPoints2(num_pins2, 0);
    
    // Reserve space for 5 connections:
    UnsignedM1D tmpCNum1(num_pins1, 1);
    UnsignedM2D tmpCPts1(num_pins1, 5, 2);
    UnsignedM2D tmpCID1 (num_pins1, 5, 3);
    
    UTL_ABUS_CONNECT_QUERY_STRUCT connect_1(tmpPath1, tmpMode1, tmpCPts1, tmpCNum1, tmpCID1);
    
    // Reserve space for 5 connections:
    UnsignedM1D tmpCNum2(num_pins2, 4);
    UnsignedM2D tmpCPts2(num_pins2, 5, 5);
    UnsignedM2D tmpCID2 (num_pins2, 5, 6);
    
    SYSConnectPathS tmpPath2 = connectStruct.Path2; 
    SYSConnectModeS tmpMode2 = connectStruct.Mode2; 
    UTL_ABUS_CONNECT_QUERY_STRUCT connect_2(tmpPath2, tmpMode2, tmpCPts2, tmpCNum2, tmpCID2);
    

    // Check for existing connection and exit if it already exists
    int prev_conn2 = conn_mgr->GetPinConnectionNum(connectStruct.Pins2);
    int prev_conn1 = is_cpmu ? prev_conn2 : conn_mgr->GetPinConnectionNum(connectStruct.Pins1);

    // Set to true if this is a duplicate connection to skip all error checking
    bool dup_conn = false;

    // If both pins have a previous connection, check to see if the whole
    // connection is being repeated.
    if ((prev_conn1 != 0) && (prev_conn2 != 0))
        {
        if (conn_mgr->IsConnected(connectStruct.Pins1, connectStruct.Pins2, tmpPath1, tmpPath2, tmpMode1, tmpMode2))
            {
            if(SYSTEM_X_DEBUG_FLAG)
                printf("------------------------------Connection already exists\n");
            dup_conn = true;
            }
        }

    success = mode_to_prop_mgr (connectStruct.Mode1, tmpPM1, ConnProperty1, QueryProperty1, tmp_c1_str);
    if (!success) 
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to convert connection mode",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
        }
    
    success = mode_to_prop_mgr (connectStruct.Mode2, tmpPM2, ConnProperty2, QueryProperty2, tmp_c2_str);
    if (!success) 
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to convert connection mode",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
        }
    

    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //%%%%%%%%%%%  START OF DIGITAL LOCAL CONNECTION %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //------------------------------------------------------------------------------
    //  Before sending out queries check for local dig bus connection.
    //  Requires both pins be digital and in same slot per site.
    //------------------------------------------------------------------------------
    // Check that it's a digital connection
    std::vector<int> slotv;
    std::vector<int>::iterator sv;
    
    if ((connectStruct.Mode1 == SYS_DIGITAL_MODE_SE_SHORTED) && (connectStruct.Mode2 == SYS_DIGITAL_MODE_SE_SHORTED))
        {
        is_local_dig = true;

        for (piter1 = IPins1.Begin(), piter2 = IPins2.Begin(); !(piter1.End() || piter2.End()); piter1++, piter2++)
            {
            SITE s1 =      (*piter1).GetSite();
            SITE s2 =      (*piter2).GetSite();
            int  pindex1 = (*piter1).GetPinIndex();
            int  pindex2 = (*piter2).GetPinIndex();
            
            int slot1 = (*piter1).GetBoardSlot();
            int slot2 = (*piter2).GetBoardSlot();
            
            if (slot1 != slot2)
                {
                is_local_dig = false;
                break;
                }
            if(SYSTEM_X_DEBUG_FLAG)
                std::cout << "** Local dig connection for slot " << slot1 << " to " << slot2 << std::endl;
            

            // See if this slot has already been used
            for (sv = slotv.begin(); sv != slotv.end(); sv++)
                {
                if (*sv == slot1)   // Has this slot been used?
                    {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No valid connection found - digital slot in use",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return(false);
                    }
                }

            // Otherwise add it to the list of used slots
            slotv.push_back(slot1);

            tmpConnectionID1[s1][pindex1] = slot1;
            tmpConnectionID2[s2][pindex2] = slot1;
            tmpConnectionPoints1[s1][pindex1] = UTL_ABUS_LOCAL;
            tmpConnectionPoints2[s2][pindex2] = UTL_ABUS_LOCAL;
            }

        if (is_local_dig)
            {
            if(SYSTEM_X_DEBUG_FLAG)
                std::cout << "** Using local dig connection for " << connectStruct.Pins1 << " to " << connectStruct.Pins2 << std::endl;
            
            // Check for existing connection with either pin.  If either pin is
            // already connected, it already owns the local bus.
            if ((prev_conn1 == 0) && (prev_conn2 == 0))
                {
                // See if this slot has already been used
                for (sv = slotv.begin(); sv != slotv.end(); sv++)
                    {
                    // Check for slot in use by other pins... error if this is the case
                    if (conn_mgr->GetSlotConnectionNum(*sv))
                        {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No valid connection found - digital slot in use",
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return(false);
                        }
                    }
                }
            
            // Everything should be all set.  If there were no failed connections
            conn_mgr->AddConnection(connectStruct.Pins1, connectStruct.Pins2,
                                    connectStruct.Path1, connectStruct.Path2, 
                                    connectStruct.Mode1, connectStruct.Mode2, 
                                    tmpConnectionID1, tmpConnectionID2,
                                    tmpConnectionPoints1, tmpConnectionPoints2,
                                    ActiveSites, BoolS(false));
            
            // At this point, take the connect1 and connect2 and see if there are
            // logical connections.  i.e. Abus1 to Abus1 or CalBus to Calbus, or Abus to
            // CalBus.  If there is, write to the <DEVICE>_PR_ABUS_CONNECT_SETUP
            // properties of the appropriate property manager for each end of the
            // connection, and then do the backplane connections if necessary.
            
            UTL_ABUS_CONNECT_SETUP_STRUCT cs1(UTL_ABUS_CONNECT_LOCAL_TASK, tmpPath1, tmpMode1,
                                              tmpConnectionID1, tmpConnectionPoints1, connectStruct.Pins2);
            tmpPM1->WriteProperty (ConnProperty1, connectStruct.Pins1, cs1);
            
            UTL_ABUS_CONNECT_SETUP_STRUCT cs2(UTL_ABUS_CONNECT_LOCAL_TASK, tmpPath2, tmpMode2,
                                              tmpConnectionID2, tmpConnectionPoints2, connectStruct.Pins2);
            tmpPM2->WriteProperty (ConnProperty2, connectStruct.Pins2, cs2);
            
            if(SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\t ################  End of connect");
                conn_mgr->DumpConnection(-1);
                }
            return (ret_status);
            }
        }
    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //%%%%%%%%%%%  END OF DIGITAL LOCAL CONNECTION %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


    tmpPM1->ReadProperty (QueryProperty1, connectStruct.Pins1, connect_1);
    if(SYSTEM_X_DEBUG_FLAG)
        dump_connect_query(connect_1, tmp_c1_str);
    
    tmpPM2->ReadProperty (QueryProperty2, connectStruct.Pins2, connect_2);
    if(SYSTEM_X_DEBUG_FLAG)
        dump_connect_query(connect_2, tmp_c2_str);
    
    // Check for valid pin counts. 1 to 1, 1 to many, many to 1, many to many
    // If many to many is used, then the number of pins must be equal. (DONE IN VALIDATE)
    
    int pin_num1 = connect_1.ConnectionNum.GetSize();  //Sized by number of pins
    int pin_num2 = connect_2.ConnectionNum.GetSize();  //Sized by number of pins
    
    int conn_num1 = 0;
    int conn_num2 = 0;
    unsigned cp1 = 0;
    unsigned cp2 = 0;


    // Best connection identifiers
    int cindex1 = -1;
    int cindex2 = -1;
    int cmismatch = -1;
    
    int conn_saved = 0;
    int failed_connections = 0;
    
    unsigned usage1 = 0;
    unsigned usage2 = 0;
    unsigned current_usage = 0;

    // Some pins can collide with previous pins.  These keep track of usage
    // of earlier best connections.
    unsigned prev_usage1[UTL_SYS_BUS_NUM];
    unsigned prev_usage2[UTL_SYS_BUS_NUM];
    unsigned prev_usage_sys = 0;

    //################################################################################
    // Loop to see if there are any errors
    //################################################################################

    for (int id = 0; id < UTL_SYS_BUS_NUM; ++id)
        {
        prev_usage1[id] = 0;
        prev_usage2[id] = 0;
        }
    
    if ((pin_num1 == 1) && (pin_num2 == 1))
        {
        int p1 = 0;
        int p2 = 0;

        for (piter1 = IPins1.Begin(), piter2 = IPins2.Begin(); !(piter1.End() || piter2.End()); piter1++, piter2++)
            {
            SITE s1 = (*piter1).GetSite();
            SITE s2 = (*piter2).GetSite();
            int slot1 = (*piter1).GetBoardSlot();
            int slot2 = (*piter2).GetBoardSlot();
            int cage1 = slot1/32;
            int cage2 = slot2/32;
            UTL_SYS_BUS bus1 = SlotToBus(slot1);
            UTL_SYS_BUS bus2 = SlotToBus(slot2);

            // Check for DVM connection and make sure all connections are the
            // same cage.
            if (isDvmMode(tmpMode1))  // 1st connection is dvm
                {
                dvm_slot = slot2;
                bus1 = bus2;
                if (dvm_cage == -1)
                    dvm_cage = cage2;
                else if (dvm_cage != cage2)
                    {
                    failed_connections++;
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DVM connection to multiple cages", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return(false);
                    }
                }
            if (isDvmMode(tmpMode2))  // 2nd connection is dvm
                {
                dvm_slot = slot1;
                bus2 = bus1;
                if (dvm_cage == -1)
                    dvm_cage = cage1;
                else if (dvm_cage != cage1)
                    {
                    failed_connections++;
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DVM connection to multiple cages", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return(false);
                    }
                }


            conn_num1 = connect_1.ConnectionNum[s1][p1];  // number of connections
            conn_num2 = connect_2.ConnectionNum[s2][p2];


            // Check for an already allocated connection on these pins
            for (piterx = IPins1.Begin(); piterx != piter1; piterx++)
                {
                if ((*piterx).GetInstance() == (*piter1).GetInstance())
                    prev_conn1++;
                }
            for (piterx = IPins2.Begin(); piterx != piter2; piterx++)
                {
                if ((*piterx).GetInstance() == (*piter2).GetInstance())
                    prev_conn2++;
                }

            if(SYSTEM_X_DEBUG_FLAG)
                printf("Prev_conn1 = %08x, prev_conn2 = %08x\n", prev_conn1, prev_conn2);

            if (s1 != s2)
                {
                // printf("1-1p########## ERROR ########## - Sites got out of sync!\n");
                failed_connections++;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Connection sites out of sync", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return(false);
                }
            
            if ((conn_num1 == 0) || (conn_num2 == 0))
                {
                //printf("1-1p########## ERROR ########## - A connection count is 0\n");
                failed_connections++;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Inconsistent connection counts", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return(false);
                }

            // If there is a previous connection on a pin, then usage is
            // disregarded, so set it to 0
            if ((prev_conn1 + prev_conn2) > 0)
                {
                usage1 = 0;
                usage2 = 0;
                current_usage = 0;
                }
            else
                {
                usage1 = (conn_mgr->GetBusUsage(bus1) | prev_usage1[bus1]);
                usage2 = (conn_mgr->GetBusUsage(bus2) | prev_usage2[bus2]);
                current_usage = (conn_mgr->GetBusUsage(UTL_SYS_BUS_SYSTEM_ABUS) | prev_usage_sys);
                }


            GetBestConnection(s1, s2, p1, p2, connect_1, connect_2, usage1, usage2, 
                              (bus1 == bus2) ? 0 : current_usage, cindex1, cindex2, cmismatch, cp1, cp2);

            // Check if a valid connection was found.
            if (cindex1 == -1)
                {
#if 0
                printf("1-1p##### 1 ##### ERROR ########## - No valid connection found\n");
#endif
                failed_connections++;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,  "No valid connection found", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return(false);
                }

            usage1 = cp1;
            usage2 = cp2;
            prev_usage1[bus1] |= usage1;
            prev_usage2[bus2] |= usage2;
            prev_usage_sys |= (bus1 == bus2)? 0 : (usage1 | usage2);
            }
        }
    else // Handle multi pin cases
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,  "Pin lists not supported", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (ret_status);
        }
    
    //################################################################################
    //       OPTIMIZED FOR ONE PIN TO ONE PIN
    //################################################################################
    
    int instance1, instance2, channel1, channel2, slot1, slot2;

    if ((pin_num1 == 1) && (pin_num2 == 1))
        {
        int p1 = 0;
        int p2 = 0;
        
        if(SYSTEM_X_DEBUG_FLAG)
            printf("\n\t ################  Single-Single connection\n");
        
        for (piter1 = IPins1.Begin(), piter2 = IPins2.Begin();
                     !(piter1.End() || piter2.End()); piter1++, piter2++)
            {
            // A lot of these are just to support print statements.
            SITE s1 = (*piter1).GetSite();
            SITE s2 = (*piter2).GetSite();
            conn_num1 = connect_1.ConnectionNum[s1][p1];  // number of connections
            conn_num2 = connect_2.ConnectionNum[s2][p2];
            int instance1 = (*piter1).GetInstance();
            int channel1 = (*piter1).GetBoardChannel();
            int slot1 = (*piter1).GetBoardSlot();
            int instance2 = (*piter2).GetInstance();
            int channel2 = (*piter2).GetBoardChannel();
            int slot2 = (*piter2).GetBoardSlot();
            // Check for DVM connection and use other pin's slot if dvm
            // same cage. Set DMM.MeasureMode to mode
            if (isDvmMode(tmpMode1))  // 1st connection is dvm
                {
                slot1 = slot2;
                DMMMeasureModeM1D mode(1, DMMMeasureModeM(SysModetoDvmMode(tmpMode1)));
                dmmPropMgr->WriteProperty(DMM_PR_MEASURE_MODE,
                    connectStruct.Pins1[0], mode);
                }
            if (isDvmMode(tmpMode2))  // 2nd connection is dvm
                {
                slot2 = slot1;
                DMMMeasureModeM1D mode(1, DMMMeasureModeM(SysModetoDvmMode(tmpMode2)));
                dmmPropMgr->WriteProperty(DMM_PR_MEASURE_MODE,
                    connectStruct.Pins2[0], mode);
                }

            UTL_SYS_BUS bus1 = SlotToBus(slot1);
            UTL_SYS_BUS bus2 = SlotToBus(slot2);

            // If there is a previous connection on a pin, then usage is
            // disregarded, so set it to 0
            if ((prev_conn1 + prev_conn2) > 0)
                {
                usage1 = 0;
                usage2 = 0;
                current_usage = 0;
                }
            else
                {
                usage1 = conn_mgr->GetBusUsage(bus1);
                usage2 = conn_mgr->GetBusUsage(bus2);
                current_usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_SYSTEM_ABUS);
                }

            // NOTE:  Rather than calling GetBestConnection a second time, the index of the best
            //        connection could be stored in the UTL_ABUS_CONNECT_QUERY_STRUCT either as
            //        a new member, or replacing the value in ConnectionNum
            GetBestConnection(s1, s2, p1, p2, connect_1, connect_2, usage1, usage2,
                              (bus1 == bus2) ? 0 : current_usage, cindex1, cindex2, cmismatch, cp1, cp2);

            if (cindex1 == -1)  // This shouldn't happen since previous call should have returned on error
                {
#if 0
                printf("1-1p##### 2 ##### ERROR ########## - No valid connection found\n");
#endif
                failed_connections++;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "No valid connection found", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return(false);
                }

            //======================================================================
            // cindex1 and cindex2 contain the best or only connection
            //======================================================================
            unsigned cid1 = connect_1.ConnectionID[s1][p1][cindex1];
            unsigned cid2 = connect_2.ConnectionID[s2][p2][cindex2];

            //======================================================================
            // Check that a cross cage cal bus connection that is not also mapped to 
            // the abus is not needed
            //======================================================================
            if ((bus1 != bus2) && (((cp1 & UTL_ANY_CALBUS) && !(cp1 & UTL_ANY_ANA_TO_CALBUS))
                                || ((cp2 & UTL_ANY_CALBUS) && !(cp2 & UTL_ANY_ANA_TO_CALBUS))))
                {
#if 0
                printf("1-1p##### 3 ##### ERROR ########## - No valid connection found\n");
#endif
                failed_connections++;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "No valid connection found, multicage cal connection requested", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return(false);
                }
            

            if(SYSTEM_X_DEBUG_FLAG)
                printf("Connection is site %d is %x using %s to %x using %s\n", s1,
                       cp1, tmp_c1_str, cp2, tmp_c2_str);
            
            // Set the local cage usage first
            
            tmpConnectionPoints1[s1][p1] = cp1;
            tmpConnectionID1[s1][p1] = cid1;
            conn_mgr->AddBusUsage(bus1, cp1);
            
            tmpConnectionPoints2[s2][p2] = cp2;
            tmpConnectionID2[s2][p2] = cid2;
            conn_mgr->AddBusUsage(bus2, cp2);
            
            // Check for CalBus to Abus connection here.
            if (cp1 & UTL_ANY_ANA_TO_CALBUS)
                stistatus = ConnectCalToABus(bus1, cp1);              
            else if (cp2 & UTL_ANY_ANA_TO_CALBUS)
                stistatus = ConnectCalToABus(bus2, cp2);        

            // Check for System Abus connection need.  Can't connect cal bus here.
            // Don't add connection if this is a duplicate
            if ((bus1 != bus2) && !dup_conn)
                {
                conn_mgr->AddBusUsage(UTL_SYS_BUS_SYSTEM_ABUS, (cp1 | cp2));
                stistatus = ConnectSysBus(bus1, bus2, cp1, cp2);
                }
                
            if(SYSTEM_X_DEBUG_FLAG)
                {
                printf("Connection site %d is %x using %s to %x using %s\n", s1,
                       cp1, tmp_c1_str, cp2, tmp_c2_str);
                printf("Pin1 instance %d, channel %d, slot %d to Pin2 instance %d, channel %d, slot %d\n",
                       instance1, channel1, slot1, instance2, channel2, slot2);
                }
            } // pin loop
        
        // Everything should be all set.  If there were no failed connections
        // Don't add connection if this is a duplicate
            if (!dup_conn)
                {
                conn_mgr->AddConnection(connectStruct.Pins1, connectStruct.Pins2,
                                        connectStruct.Path1, connectStruct.Path2, 
                                        connectStruct.Mode1, connectStruct.Mode2, 
                                        tmpConnectionID1, tmpConnectionID2,
                                        tmpConnectionPoints1, tmpConnectionPoints2,
                                        ActiveSites, BoolS((connectStruct.Task == SYSTEM_CONNECT_CPMU_PIN_TASK)));
                }
        }
    
    else // Handle all other multi pin cases for now.
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,  "Pin lists not supported", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return(false);
        }
    
    // There is a quirk in the physical driver that requires the ripple
    // connection to be made first if both are ovi pins and on the same
    // board. Rather than check all that, just do the 2nd connection first if
    // it's a ripple connection
    if (tmpPath2 != SYS_PATH_RIPPLE)
        {
        UTL_ABUS_CONNECT_SETUP_STRUCT cs1(UTL_ABUS_CONNECT_TASK, tmpPath1, tmpMode1,
                                          tmpConnectionID1, tmpConnectionPoints1, dvm_slot, connectStruct.Pins2);
        tmpPM1->WriteProperty (ConnProperty1, connectStruct.Pins1, cs1);
        UTL_ABUS_CONNECT_SETUP_STRUCT cs2(UTL_ABUS_CONNECT_TASK, tmpPath2, tmpMode2,
                                          tmpConnectionID2, tmpConnectionPoints2, dvm_slot, connectStruct.Pins2);
        tmpPM2->WriteProperty (ConnProperty2, connectStruct.Pins2, cs2);
        }
    else
        {
        UTL_ABUS_CONNECT_SETUP_STRUCT cs2(UTL_ABUS_CONNECT_TASK, tmpPath2, tmpMode2,
                                          tmpConnectionID2, tmpConnectionPoints2, dvm_slot, connectStruct.Pins2);
        tmpPM2->WriteProperty (ConnProperty2, connectStruct.Pins2, cs2);
        UTL_ABUS_CONNECT_SETUP_STRUCT cs1(UTL_ABUS_CONNECT_TASK, tmpPath1, tmpMode1,
                                          tmpConnectionID1, tmpConnectionPoints1, dvm_slot, connectStruct.Pins2);
        tmpPM1->WriteProperty (ConnProperty1, connectStruct.Pins1, cs1);
        }

    if(SYSTEM_X_DEBUG_FLAG)
        {
        dump_bus_usage ("\n\t ################  End of connect");
        conn_mgr->DumpConnection(-1);
        }
    return (ret_status);
    }


void SYSTEM_X_PR_CONNECT_PIN_SETUP::Write(const UTL_GENERIC_STRUCT &value)
    {
    bool call_success = false;
    UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
    const SYSTEM_CONNECT_PIN_SETUP_STRUCT& connectStruct = (const SYSTEM_CONNECT_PIN_SETUP_STRUCT&)value;

    SYSConnectPathS tmpPath1 = connectStruct.Path1; 
    SYSConnectModeS tmpMode1 = connectStruct.Mode1; 
    SYSConnectPathS tmpPath2 = connectStruct.Path2; 
    SYSConnectModeS tmpMode2 = connectStruct.Mode2; 
    SYSTEM_CONNECT_PIN_SETUP_TASK tmpTask = connectStruct.Task;

    if ((isDvmMode(tmpMode1)) && (isDvmMode(tmpMode2)))
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DVM to DVM connection", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
        }
    
    // If this is true, then only the 2nd pin can be used for conn_mgr calls
    bool is_cpmu = (connectStruct.Task == SYSTEM_CONNECT_CPMU_PIN_TASK);
    bool is_local_dig = false;

    PinML Pins1 = connectStruct.Pins1;
    PinML Pins2 = connectStruct.Pins2;
    
    int num_pins1 = Pins1.GetNumPins();
    int num_pins2 = Pins2.GetNumPins();
    PinMLIter pinIter1, pinIter2, holdPinIter, holdPinIter2;

    if (SYSTEM_X_DEBUG_FLAG)
        {
        std::cout << "\n\t ################  SYS.Connect call with pin numbers of " << num_pins1 << " and " << num_pins2 << std::endl;
        if (num_pins1 > 0)
            Pins1.Print();
        if (num_pins2 > 0)
            Pins2.Print();
        dump_bus_usage ("\n\t ##################### Start of pinlist connect");
        conn_mgr->DumpConnection(-1);
        }

    // Pull out the Disconnect all API first.
    if ((num_pins1 == 0)&& (num_pins2 == 0))
        {
        call_success = internal_single_pin_connect(value);
#if 0
        std::cout << "Disconnect all pins" << call_success << std::endl;
#endif
        return;
        }
    // Four cases PinM -> PinM, PinML -> PinM, PinM -> PinML, and PinML -> PinML

    if ((num_pins1 == 1) && (num_pins2 == 1))
        {
        call_success = internal_single_pin_connect(value);
#if 0
        std::cout << "1 to 1 pins : " << call_success << std::endl;
#endif
        }
    else if (num_pins1 == 1)  // Iterate Pins2
        {
#if 0
        std::cout << "1 to N pins " << std::endl;
		int	idx = 0; 
#endif
        for (pinIter2 = Pins2.Begin(), call_success = true; (!pinIter2.End()) && call_success; ++pinIter2)
            {
            holdPinIter = pinIter2;
            PinML tmpPinML(*pinIter2);
            SYSTEM_CONNECT_PIN_SETUP_STRUCT tmpConnectStruct(tmpTask, Pins1, tmpPinML, tmpPath1, tmpPath2, tmpMode1, tmpMode2);
            call_success = internal_single_pin_connect(tmpConnectStruct);
            }
        // Back out the connections already made if necessary
        if ((!call_success) && ((tmpTask == SYSTEM_CONNECT_PIN_TASK) || (tmpTask == SYSTEM_CONNECT_CPMU_PIN_TASK))) 
            {
            if (SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\nFail, start backing out pin2 pinlist connect");
                conn_mgr->DumpConnection(-1);
                }

            tmpTask = SYSTEM_DISCONNECT_PIN_TASK;
            for (pinIter2 = Pins2.Begin(); (!pinIter2.End()) && (holdPinIter != pinIter2); ++pinIter2)
                {
                PinML tmpPinML(*pinIter2);
                
                SYSTEM_CONNECT_PIN_SETUP_STRUCT tmpConnectStruct(tmpTask, Pins1, tmpPinML, tmpPath1, tmpPath2, tmpMode1, tmpMode2);
                call_success = internal_single_pin_connect(tmpConnectStruct);
                }
            if (SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\nFail, end backing out pin2 pinlist connect");
                conn_mgr->DumpConnection(-1);
                }
            }
        }

    else if (num_pins2 == 1)
        {
        for (pinIter1 = Pins1.Begin(), call_success = true; (!pinIter1.End()) && call_success; ++pinIter1)
            {
            holdPinIter = pinIter1;
            PinML tmpPinML(*pinIter1);

            SYSTEM_CONNECT_PIN_SETUP_STRUCT tmpConnectStruct(tmpTask, tmpPinML, Pins2, tmpPath1, tmpPath2, tmpMode1, tmpMode2);
            call_success = internal_single_pin_connect(tmpConnectStruct);
            }
        // Back out the connections already made if necessary
        if ((!call_success) && ((tmpTask == SYSTEM_CONNECT_PIN_TASK) || (tmpTask == SYSTEM_CONNECT_CPMU_PIN_TASK))) 
            {
            if (SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\nFail, start backing out pin1 pinlist connect");
                conn_mgr->DumpConnection(-1);
                }
            tmpTask = SYSTEM_DISCONNECT_PIN_TASK;
            for (pinIter1 = Pins1.Begin(); (!pinIter1.End()) && (holdPinIter != pinIter1); ++pinIter1)
                {
                PinML tmpPinML(*pinIter1);
                
                SYSTEM_CONNECT_PIN_SETUP_STRUCT tmpConnectStruct(tmpTask, tmpPinML, Pins2, tmpPath1, tmpPath2, tmpMode1, tmpMode2);
                call_success = internal_single_pin_connect(tmpConnectStruct);
                }
            if (SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\nFail, end backing out pin1 pinlist connect");
                conn_mgr->DumpConnection(-1);
                }
            }
        }
    else if (num_pins2 == num_pins1)
        {
        for (pinIter1 = Pins1.Begin(), pinIter2 = Pins2.Begin(), call_success = true; 
             (!(pinIter1.End() || pinIter2.End())) && call_success; ++pinIter1, ++pinIter2)
            {
            holdPinIter = pinIter1;
            holdPinIter2 = pinIter2;
            PinML tmpPinML(*pinIter1);
            PinML tmpPinML2(*pinIter2);

            SYSTEM_CONNECT_PIN_SETUP_STRUCT tmpConnectStruct(tmpTask, tmpPinML, tmpPinML2, tmpPath1, tmpPath2, tmpMode1, tmpMode2);
            call_success = internal_single_pin_connect(tmpConnectStruct);
            }

        // Back out the connections already made if necessary
        if ((!call_success) && ((tmpTask == SYSTEM_CONNECT_PIN_TASK) || (tmpTask == SYSTEM_CONNECT_CPMU_PIN_TASK))) 
            {
            if (SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\nFail, start backing out pin1&2 pinlist connect");
                conn_mgr->DumpConnection(-1);
                }
            tmpTask = SYSTEM_DISCONNECT_PIN_TASK;
            for (pinIter1 = Pins1.Begin(), pinIter2 = Pins2.Begin(); 
                (!pinIter1.End()) && (holdPinIter != pinIter1) && (!pinIter2.End()) && (holdPinIter2 != pinIter2); 
                                            ++pinIter1, ++pinIter2)
                {
                PinML tmpPinML(*pinIter1);
                
                SYSTEM_CONNECT_PIN_SETUP_STRUCT tmpConnectStruct(tmpTask, tmpPinML, Pins2, tmpPath1, tmpPath2, tmpMode1, tmpMode2);
                call_success = internal_single_pin_connect(tmpConnectStruct);
                }
            if (SYSTEM_X_DEBUG_FLAG)
                {
                dump_bus_usage ("\nFail, end backing out pin1&2 pinlist connect");
                conn_mgr->DumpConnection(-1);
                }
            }
        }
    else
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Inconsistent pin list sizes", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    if (SYSTEM_X_DEBUG_FLAG)
        {
        dump_bus_usage ("\n\t ################  End of pinlist connect");
        conn_mgr->DumpConnection(-1);
        }

    }

//##############################################################################
//
//  Property:  SYSTEM_PR_ABUS_CONNECT_QUERY
//                 DMM CONNECT DRIVER
//
//##############################################################################


class SYSTEM_X_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    SYSTEM_X_PR_ABUS_CONNECT_QUERY () :
        UTL_PROPERTY_STRUCT_PINML(UTL::SYSTEM_PR_ABUS_CONNECT_QUERY,
                                  (UTL_PROPERTY_DESCRIPTION)
                                  (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE))
        {}
    ~SYSTEM_X_PR_ABUS_CONNECT_QUERY () 
        {}
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};


enum ABUS_DUT_CONNECTION_ID
{
    ABUS_DUT_CONNECTION_ABUS_1,
    ABUS_DUT_CONNECTION_ABUS_2,
    ABUS_DUT_CONNECTION_ABUS_3,
    ABUS_DUT_CONNECTION_ABUS_4
};

void SYSTEM_X_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;
    int site = 0;
    int index = 0;
    
    int num_pins = pins.GetNumPins();
    
    if(SYSTEM_X_DEBUG_FLAG)
        printf( "SYSTEM_PR_ABUS_CONNECT_QUERY::Read  num_pins = %d\n ", num_pins );
    
    utl_IPinMLIter   piter;
    
    UnsignedM1D tmpCNum(num_pins, 0);
    UnsignedM2D tmpCPts(num_pins, 1, 0);
    UnsignedM2D tmpCID(num_pins, 1, 0);

    for (piter = pins.Begin(); !piter.End(); piter++)
        {
        int instance = (*piter).GetInstance();
        UINT channel = (*piter).GetBoardChannel();
        UINT slot = (*piter).GetBoardSlot();
        int  res = (*piter).GetResource();
        SITE site = (*piter).GetSite();
        int  pin_index = (*piter).GetPinIndex();

        if (SYSTEM_X_DEBUG_FLAG)
            {
            printf("Abus DMM query pinloop.  Instance = %d, channel = %d, slot = %d, Path = %d, mode = %d, site = %d, pin_index = %d\n",
                   instance, channel, slot, (int)query.Path, (int)query.Mode, site, pin_index);
            }

        // Instrument Path

        if (query.Path == SYS_PATH_INSTRUMENT)
            {
            // DMM can only connect on the instrument path

            if (query.Mode == SYS_DMM_MODE_MEASURE_V)
                {
                tmpCNum[site][pin_index] = 1;
                tmpCPts[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF | UTL_CALBUS_GUARD;
                }
            else if (query.Mode == SYS_DMM_MODE_MEASURE_I)
                {
                tmpCNum[site][pin_index] = 1;
                tmpCPts[site][pin_index][0] = UTL_CALBUS_LF | UTL_CALBUS_I | UTL_CALBUS_GUARD;
                }
            else if (query.Mode == SYS_DMM_MODE_MEASURE_R2W)
                {
                tmpCNum[site][pin_index] = 1;
                tmpCPts[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF | UTL_CALBUS_GUARD;
                }
            else if (query.Mode == SYS_DMM_MODE_MEASURE_R4W)
                {
                tmpCNum[site][pin_index] = 1;
                tmpCPts[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_HS | UTL_CALBUS_LF | UTL_CALBUS_LS | UTL_CALBUS_GUARD;
                }
            }
        else if (query.Mode == SYS_MODE_ABUS)
            {
            int Cage = (res - first_abus_instance) / 4;
            int Line = (res - first_abus_instance) % 4;
            tmpCNum[site][pin_index] = 1;
            switch (Line)
                {
                case 0:
                    tmpCPts[site][pin_index][0] = UTL_ABUS_1;
                    tmpCID[site][pin_index][0] 	= ABUS_DUT_CONNECTION_ABUS_1;
                    break;
                case 1:
                    tmpCPts[site][pin_index][0] = UTL_ABUS_2;
                    tmpCID[site][pin_index][0] 	= ABUS_DUT_CONNECTION_ABUS_2;
                    break;
                case 2:
                    tmpCPts[site][pin_index][0] = UTL_ABUS_3;
                    tmpCID[site][pin_index][0] 	= ABUS_DUT_CONNECTION_ABUS_3;
                    break;
                case 3:
                    tmpCPts[site][pin_index][0] = UTL_ABUS_4;
                    tmpCID[site][pin_index][0] 	= ABUS_DUT_CONNECTION_ABUS_4;
                    break;
                }
            }
        }
    
    query.ConnectionID = tmpCID;
    query.ConnectionNum = tmpCNum;
    query.ConnectionPoints = tmpCPts;
}

/////////////////////////////////////////////////////////////////////////////////
//
//  Property:  SYSTEM_X_PR_ABUS_CONNECT_SETUP (SYSTEM_PR_ABUS_CONNECT_SETUP)
//
////////////////////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    SYSTEM_X_PR_ABUS_CONNECT_SETUP () :
        UTL_PROPERTY_STRUCT_PINML(UTL::SYSTEM_PR_ABUS_CONNECT_SETUP,
                                 (UTL_PROPERTY_DESCRIPTION)
                                 (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE))
        {}
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	private:
		PinML filterDmmPins(utl_IPinML ipins);
};

void dump_connect_setup(UTL_ABUS_CONNECT_SETUP_STRUCT &qs, const char* note)
    {
    printf ("Connect query struct: %s:   Path: %s, Mode: %s\n", note, path_to_string(qs.Path), mode_to_string(qs.Mode));

    
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
        int s2 = qs.ConnectionID.GetSize(2);  // number of pins
        for (int c2 = 0; c2 < s2; c2++)
            {
            printf ("ConnectionID[Site %d][%d] = %d\n",int(*siter), c2,
                    qs.ConnectionID[*siter][c2]);
            }
        }
    }
    
PinML SYSTEM_X_PR_ABUS_CONNECT_SETUP::filterDmmPins(utl_IPinML ipins)
{
	// First, filter out non-DMM pins.
	//ipins.DisableInvalidPins(); // may already been done since it's passed in
	std::vector<int> dmmHwTypes;
	dmmHwTypes.push_back(SYSTEM_X_DRIVER::GetHWTypeDMM34401A());
	dmmHwTypes.push_back(SYSTEM_X_DRIVER::GetHWTypeDMM3458A());
	dmmHwTypes.push_back(SYSTEM_X_DRIVER::GetHWTypeDMM34461A());
	ipins.SetFilter(utl_HWAttr(dmmHwTypes));

  // Then, convert utl_IPinML to PinML
	//  We need to iterate over the IPinML to build a PinML
	PinML testPins;
	for (utl_IPinMLIter tempIter = ipins.Begin(); !tempIter.End(); tempIter++) {
		PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
		if (tempPinM.ValidPin()) {
			testPins += tempPinM;
		}
	}
	return testPins;
}



void SYSTEM_X_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    int site = 0;
    int index = 0;
    
    StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int num_pins = pins.GetNumPins();
    UINT stistatus = 0;

    if(SYSTEM_X_DEBUG_FLAG)
        dump_connect_setup(setup, "\n\t ################  SYSTEM_X_PR_ABUS_CONNECT_SETUP::Write ");

    utl_IPinMLIter   piter;
    utl_IRUnsignedM1DIter   iditer (setup.ConnectionID, piter);

    for (piter = pins.Begin(); !(piter.End()); piter++)
    {
        // A lot of these are just to support print statements.
        SITE site = (*piter).GetSite();
        int instance = (*piter).GetInstance();
        int channel = (*piter).GetBoardChannel();

        int slot;  // For DVM, the slot is the slot of the connecting instrument.
        if (isDvmMode(setup.Mode) )
            slot = setup.Slot;
        else
            slot = (*piter).GetBoardSlot();

        int cage = slot/32;
        SINGLE_CAGE scage = (SINGLE_CAGE)(cage+1);
        UTL_SYS_BUS bus = SlotToBus(slot);

#if 0
		printf( "\t #######   SYSTEM_X_PR_ABUS_CONNECT_SETUP::Write  site %3d  cage %3d  bus %3d  instance %3d  slot %3d  chan %3d\n", 
				(int)site, cage, bus, instance, slot, channel );
#endif

        if (setup.Task == UTL_ABUS_CONNECT_TASK)
        {
            // for DVM connect, call appropriate legacy calls
            if (isDvmMode(setup.Mode) )
                {
                switch(setup.Mode)
                    {
                    case SYS_DMM_MODE_MEASURE_V:
                        #ifdef TRACE_DMM
                        printf("TRACE[DMM] => calling sba->ConnectDVMVoltage(slot=%d)\n", setup.Slot);
                        #endif
                        if (STISTATUS_OK == sba->ConnectDVMVoltage(SbaSlotFromCage(scage)))
                        {
							ConnectStateM1D connectStateM1D(1, CONNECT_ON);
							dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE,  filterDmmPins(pins), connectStateM1D);
                        }
                        else
                        {
                            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to sba->ConnectDVMVoltage in legacy driver failed",  
                                            *((const utl_PinSRec*)piter),  UTL_VOID, 
                                            __FILE__, __LINE__); 
                        }
                        break;
        
                    case SYS_DMM_MODE_MEASURE_I:  
                        #ifdef TRACE_DMM
                        printf("TRACE[DMM] => calling sba->ConnectDVMCurrent(slot=%d)\n", setup.Slot);
                        #endif
        
                        if (STISTATUS_OK == sba->ConnectDVMCurrent(SbaSlotFromCage(scage)) )
                        {
							ConnectStateM1D connectStateM1D(1, CONNECT_ON);
							dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE,  filterDmmPins(pins), connectStateM1D);
                        }
                        else
                        {
                            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to sba->ConnectDVMCurrent in legacy driver failed",  
                                            *((const utl_PinSRec*)piter),  UTL_VOID, 
                                            __FILE__, __LINE__); 
                        }
                        break;
        
                    case SYS_DMM_MODE_MEASURE_R2W:
                    case SYS_DMM_MODE_MEASURE_R4W:      
                        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                                        "Resistance 2/4 wire is not supported.", 
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    break;
                }
				
            
            }
            else
            {
		MULTI_CAGE mbus = bus_to_multicage(UTL_SYS_BUS(bus));
                switch ( *iditer )
                {
#if 0					//	Do not make intercage connection here; already done elsewhere (SPR164654)

                    case ABUS_DUT_CONNECTION_ABUS_1:
                        stistatus = (STISTATUS_OK == sba->ConnectSysAnalog(mbus, ABUS_LINE_1)) ? sba->ConnectDutAnalog(mbus, ABUS_LINE_1) : STISTATUS_ERROR;
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_2:
                        stistatus = (STISTATUS_OK == sba->ConnectSysAnalog(mbus, ABUS_LINE_2)) ? sba->ConnectDutAnalog(mbus, ABUS_LINE_2) : STISTATUS_ERROR;
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_3:
                        stistatus = (STISTATUS_OK == sba->ConnectSysAnalog(mbus, ABUS_LINE_3)) ? sba->ConnectDutAnalog(mbus, ABUS_LINE_3) : STISTATUS_ERROR;
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_4:
                        stistatus = (STISTATUS_OK == sba->ConnectSysAnalog(mbus, ABUS_LINE_4)) ? sba->ConnectDutAnalog(mbus, ABUS_LINE_4) : STISTATUS_ERROR;
                        break;
#else
                    case ABUS_DUT_CONNECTION_ABUS_1:
                        stistatus = sba->ConnectDutAnalog(mbus, ABUS_LINE_1); 
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_2:
                        stistatus = sba->ConnectDutAnalog(mbus, ABUS_LINE_2); 
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_3:
                        stistatus = sba->ConnectDutAnalog(mbus, ABUS_LINE_3); 
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_4:
                        stistatus = sba->ConnectDutAnalog(mbus, ABUS_LINE_4); 
                        break;
#endif
                    default:
                        break;
                }

                if (stistatus != STISTATUS_OK)
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to sba->ConnectSysAnalog / sba->ConnectDutAnalog in legacy driver failed",  
                                    *((const utl_PinSRec*)piter),  UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
            }
        }
        else  //UTL_ABUS_DISCONNECT_TASK
        {
#ifdef NEED_TO_DISCONNECT_ALL_ANALOG_AND_CAL_BUS_LINES

            for (slot = SBASLOT ; slot < OEM_TOTAL_SLOTS ; slot += OEM_TESTHEAD_SLOTS)
            {
                if (sba->IsSba(slot))
                {
                    sba->DisconnectAnalogToCal (slot, ABUS_LINE_1, CAL_FORCE_HIGH);
                    sba->DisconnectAnalogToCal (slot, ABUS_LINE_1, CAL_FORCE_LOW);
                    sba->DisconnectAnalogToCal (slot, ABUS_LINE_2, CAL_SENSE_HIGH);
                    sba->DisconnectAnalogToCal (slot, ABUS_LINE_2, CAL_SENSE_LOW);
                    sba->DisconnectAnalogToCal (slot, ABUS_LINE_3, CAL_FORCE_HIGH);
                    sba->DisconnectAnalogToCal (slot, ABUS_LINE_4, CAL_SENSE_HIGH);
                }
            }

            for (int line = ABUS_LINE_1 ; line <= ABUS_LINE_4 ; line++)
            { 
                sba->DisconnectSysAnalog ((ABUS_LINE) line);
                sba->DisconnectDutAnalog ((ABUS_LINE) line);
            }

#endif
            if (setup.Mode == SYS_MODE_ABUS)
            {
                switch ( *iditer )
                {
                    case ABUS_DUT_CONNECTION_ABUS_1:
                        stistatus = (STISTATUS_OK == sba->DisconnectSysAnalog(ABUS_LINE_1)) ? sba->DisconnectDutAnalog(ABUS_LINE_1) : STISTATUS_ERROR;
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_2:
                        stistatus = (STISTATUS_OK == sba->DisconnectSysAnalog(ABUS_LINE_2)) ? sba->DisconnectDutAnalog(ABUS_LINE_2) : STISTATUS_ERROR;
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_3:
                        stistatus = (STISTATUS_OK == sba->DisconnectSysAnalog(ABUS_LINE_3)) ? sba->DisconnectDutAnalog(ABUS_LINE_3) : STISTATUS_ERROR;
                        break;
                    case ABUS_DUT_CONNECTION_ABUS_4:
                        stistatus = (STISTATUS_OK == sba->DisconnectSysAnalog(ABUS_LINE_4)) ? sba->DisconnectDutAnalog(ABUS_LINE_4) : STISTATUS_ERROR;
                        break;
                    default:
                        break;
                }
                if (stistatus != STISTATUS_OK)
                {
                    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to sba->DisconnectSysAnalog/sba->DisconnectDutAnalog in legacy driver failed",  
                                    *((const utl_PinSRec*)piter),  UTL_VOID, 
                                    __FILE__, __LINE__); 
                }
            }
            else
            {
                //  disconnect DVM from cal bus
				sba->DisconnectDVM();
				if (isDvmMode(setup.Mode) ) {
					ConnectStateM1D connectStateM1D(1, CONNECT_OFF);
					dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE,  filterDmmPins(pins), connectStateM1D);
				}
            }
        }
    }
}






////// SBA Sequencer


// TODO: 0s should not be valid
#define SEQ_MIN_TIMEOUT        (120e-9)
#define SEQ_MAX_TIMEOUT        (10000.0)
#define SEQ_DEFAULT_TIMEOUT    (120.0)
#define SEQ_MAX_QUEUED_DELAY   (10000.0) //TODO: specify delay



/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                    
//  SYSTEM_X_PR_SEQ_TIMEOUT             n/a           
//  (SYSTEM_PR_SEQ_TIMEOUT)
//
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SEQ_TIMEOUT : public UTL_PROPERTY_FLOAT_S 
{
public:
    SYSTEM_X_PR_SEQ_TIMEOUT () 
        : UTL_PROPERTY_FLOAT_S (SYSTEM_PR_SEQ_TIMEOUT , UTL_PROPERTY_CACHE_ONLY, SEQ_DEFAULT_TIMEOUT) {}

  bool Validate (const FloatS& Time) const
  {
		if (IsSeqRecording()) 
		{
			UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
					"Sequencer timeout can only be set while sequence is not recording.", 
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}
		return true;
  }

  //TODO: need to determine min and max; min is NOT 0.0 (0.0 is invalid timeout)
    void GetConstraints (double& min, double& max) const { min = SEQ_MIN_TIMEOUT; max = SEQ_MAX_TIMEOUT; }
} *SysSequenceTimeout;


/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                            Syntax
//----------------------------------------------------------------------------------------
//  SYSTEM_X_PR_SEQ_DELAY_SETUP  SYSTEM_SEQ_QUEUE_DELAY_TASK          SEQ.QueueDelay(DelayName, Time)
//  (SYSTEM_PR_SEQ_DELAY_SETUP)  SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK    SEQ.Wait(DelayName)
//                               SYSTEM_SEQ_WAIT_DELAY_TASK           SEQ.Wait(1.0)
//
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SEQ_DELAY_SETUP : public UTL_PROPERTY_STRUCT 
{
public:
    SYSTEM_X_PR_SEQ_DELAY_SETUP(): UTL_PROPERTY_STRUCT(SYSTEM_PR_SEQ_DELAY_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) {}
  bool Validate (const UTL_GENERIC_STRUCT& value) const;
  void Write(const UTL_GENERIC_STRUCT& value);
};


bool SYSTEM_X_PR_SEQ_DELAY_SETUP::Validate(const UTL_GENERIC_STRUCT& value) const
{
  bool status = true;

  #ifdef TRACE_SEQ
  cout << "TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_DELAY_SETUP : Validate() ";
  #endif

  const SYSTEM_SEQ_DELAY_SETUP_STRUCT& st = (const SYSTEM_SEQ_DELAY_SETUP_STRUCT&)value;
  switch (st.Task)
    {
        case  SYSTEM_SEQ_WAIT_DELAY_TASK:  // SEQ.Wait(st.Time)       - Only valid during the sequence recording
        case  SYSTEM_SEQ_QUEUE_DELAY_TASK: // SEQ.QueueDelay(DelayName, Time) - Only valid during the sequence recording

      if (!IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Sequencer delays can only be queued during sequence recording.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
            else if (st.Time < 0.0)   
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Wait period less than 0.0 sec is not valid in a sequence", 
                                 NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            }
            else if (st.Time > 1.0) 
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Wait period greater than 1.0 sec is not valid in a sequence", 
                                 NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            }
            break;

        case  SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK:  // SEQ.Wait(st.DelayName)  - Only valid during the sequence recording

            if (!IsSeqRecording()) 
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                                "Sequencer delays can only be queued during sequence recording.", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            }
      
            break;

        default:

      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Unrecognized task.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
      status = false;
      break;
    }

  #ifdef TRACE_SEQ
  cout << "\n";
  #endif

  return status;
}



void SYSTEM_X_PR_SEQ_DELAY_SETUP::Write(const UTL_GENERIC_STRUCT& value)
{
  #ifdef TRACE_SEQ
  cout << "TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_DELAY_SETUP Write() : ";
  #endif

  StiIDriver* idriver                        = (StiIDriver*) GetIDriverPointer(TH_SLOT_SBA);
  const SYSTEM_SEQ_DELAY_SETUP_STRUCT& st    = (const SYSTEM_SEQ_DELAY_SETUP_STRUCT&)value;
  double                               delay = (double)(st.Time);

	switch (st.Task)
	{
	case  SYSTEM_SEQ_QUEUE_DELAY_TASK:

      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_QUEUE_DELAY_TASK";
      #endif

      idriver->StartSequenceTimer(SEQ_TIMER_2, double(delay));
      break;

    case  SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK:

      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_WAIT_QUEUE_DELAY_TASK";
      #endif

      idriver->WaitForSequenceTimer(SEQ_TIMER_2);
      break;
      
    case  SYSTEM_SEQ_WAIT_DELAY_TASK:

      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_WAIT_DELAY_TASK";
      #endif

      idriver->SequenceWait(delay);

      break;
      
    default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Unrecognized task.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }

  #ifdef TRACE_SEQ
  cout << "\n";
  #endif

  return;
}


static SYSTEM_X_PR_SEQ_DELAY_SETUP*  SysSequenceDelaySetup = NULL;



/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                          Syntax
//----------------------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_SETUP    SYSTEM_SEQ_BEGIN_RECORDING_TASK      SEQ.BeginRecording()
//                         SYSTEM_SEQ_END_RECORDING_TASK        SEQ.EndRecording()
//                         SYSTEM_SEQ_DELETE_TASK               SEQ.Delete()
//                         SYSTEM_SEQ_DELETE_ALL_TASK           SEQ.DeleteAll()
//                         SYSTEM_SEQ_START_TASK                SEQ.Start()
//                         SYSTEM_SEQ_STOP_TASK                 SEQ.Stop()
//
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SEQ_SETUP : public UTL_PROPERTY_STRUCT 
{
public:
  SYSTEM_X_PR_SEQ_SETUP(): UTL_PROPERTY_STRUCT(SYSTEM_PR_SEQ_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) {}

  void InitializeCache();

  bool Validate (const UTL_GENERIC_STRUCT& value) const;
  // There is nothing to validate for extended validation
  //bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

  void Write(const UTL_GENERIC_STRUCT& value);

  //protected:
  map<StringS, int> StoredStateMap;
};

bool SYSTEM_X_PR_SEQ_SETUP::Validate (const UTL_GENERIC_STRUCT& value) const
{
  bool status = true;
 
  #ifdef TRACE_SEQ
  cout << "TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_SETUP : Validate() ";
  #endif
  
  StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
  const SYSTEM_SEQ_SETUP_STRUCT& st = (const SYSTEM_SEQ_SETUP_STRUCT&)value;
  
  switch (st.Task)
    {
    case  SYSTEM_SEQ_BEGIN_RECORDING_TASK:
      if (IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Attempt to start a sequence recording while a sequence is already being recorded.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      break;
      
    case SYSTEM_SEQ_END_RECORDING_TASK:
      if (!IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Attempt to finish sequence recording while the sequence is not being recorded.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      break;
      
    case SYSTEM_SEQ_DELETE_TASK:

      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                      "Deletion of a single bus sequence is not supported at this time. Use SEQ.DeleteAll() instead.", 
                       NO_SITES, UTL_VOID, __FILE__, __LINE__);
      status = false;

      #if 0  
      if (IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Attempt to delete a sequence during sequence recording.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      if (StoredStateMap.find(st.Name) == StoredStateMap.end()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                          "Attempt to delete a sequence that doesn't exist.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      break;
      #endif 
     
    case SYSTEM_SEQ_DELETE_ALL_TASK:
      if (IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Attempt to delete a sequence during sequence recording.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      break;
      
    case SYSTEM_SEQ_START_TASK:
      if (IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Attempt to start a sequence during sequence recording.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      if (StoredStateMap.find(st.Name) == StoredStateMap.end()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                          "Attempt to start a sequence that doesn't exist.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      break;
      
    case SYSTEM_SEQ_STOP_TASK:
      if (IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Attempt to start a sequence during sequence recording.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          status = false;
        }
      break;

    default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Unrecognized task.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
      status = false;
      break;
    }

  #ifdef TRACE_SEQ
  cout << "\n";
  #endif

  return status;
  
}

void SYSTEM_X_PR_SEQ_SETUP::Write(const UTL_GENERIC_STRUCT& value)
{

  #ifdef TRACE_SEQ
  cout << "TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_SETUP : Write() ";
  #endif

        StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
        const SYSTEM_SEQ_SETUP_STRUCT& st = (const SYSTEM_SEQ_SETUP_STRUCT&)value;

        switch (st.Task)
        {
        case  SYSTEM_SEQ_BEGIN_RECORDING_TASK:
                        {
        #ifdef TRACE_SEQ
        cout << "SYSTEM_SEQ_BEGIN_RECORDING_TASK";
        #endif

        // NOTE:
        // If it already exists, the pre-existing sequence is removed first.
        // We do not have to check wheter the sequence is already defined or not here.
        // The check is performed in /vobs/testscape/Source/IDrivers/Sequencer.cpp:SeqStartRecording()

                        int storedStateID = UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CreateStoredState(UTL_STORED_STATE_GLOBAL, st.Name);
        
                        UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->OpenStoredState(storedStateID);
                        StoredStateMap[st.Name]=storedStateID;
                        ssba->StartSequenceRecording(st.Name);
                        }
                        break;

    case SYSTEM_SEQ_END_RECORDING_TASK:

      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_END_RECORDING_TASK";
      #endif

                        UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CloseStoredState();
                        ssba->EndSequenceRecording();
                        break;

    case SYSTEM_SEQ_DELETE_ALL_TASK:     
      {
        #ifdef TRACE_SEQ
        cout << "SYSTEM_SEQ_DELETE_ALL_TASK";
        #endif

                                map<StringS, int>::const_iterator iter;
                                for (iter = StoredStateMap.begin(); iter != StoredStateMap.end(); ++iter ) 
                                        UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->DeleteStoredState(iter->second);

                                ssba->ClearSequencer();
                                StoredStateMap.clear();
                        }
                        break;

    case SYSTEM_SEQ_START_TASK:
      
      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_START_TASK";
      #endif

      //DumpSSBISyncRefRegisters("SEQ_START");

      if ( ssba->StartSequence(st.Name) )
      {
			UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->ExecuteCacheUpdates(StoredStateMap[st.Name]);
      }
      else
      {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "specified sequence does not exist",
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }

			break;

    case SYSTEM_SEQ_STOP_TASK:

      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_STOP_TASK";
      #endif

                        ssba->AbortSequence();
                        UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED);

                        // TODO: A dirty flag should be set for the cache at this point
                        break;

        default:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                                "Unrecognized task.",
                                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
      break;
    }

  #ifdef TRACE_SEQ
  cout << "\n";
  #endif

  return;
}

static SYSTEM_X_PR_SEQ_SETUP*  SysSequenceSetup = NULL;


/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                          Syntax
//----------------------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_NAMES                  n/a                           N/A  
//
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SEQ_NAMES: public UTL_PROPERTY_STRING_S1D
{
public:
        SYSTEM_X_PR_SEQ_NAMES() : UTL_PROPERTY_STRING_S1D(UTL::SYSTEM_PR_SEQ_NAMES, // property id
							  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY)) {}

        ~SYSTEM_X_PR_SEQ_NAMES() {}

        void Read( StringS1D &Value )
        {
	    Value.Resize(SysSequenceSetup->StoredStateMap.size());

	    int                               idx = 0;
	    map<StringS, int>::const_iterator iter;
	    for (iter = SysSequenceSetup->StoredStateMap.begin(); iter != SysSequenceSetup->StoredStateMap.end(); ++iter ) 
	    {
	        Value[idx++] = iter->first;
	    }
	    
#ifdef SYSTEM_X_DEBUG
	    printf("=============================== seq names =================================\n");
	    Value.Print();
#endif
        }
};



#if 0
/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                          Syntax
//----------------------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_MEM_SIZE              n/a                           N/A  
//
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SEQ_MEM_SIZE: public UTL_PROPERTY_UNSIGNED_S
{
public:
        SYSTEM_X_PR_SEQ_MEM_SIZE() : UTL_PROPERTY_UNSIGNED_S(UTL::SYSTEM_PR_SEQ_MEM_SIZE, // property id
							     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY), 
							     0) {}

        ~SYSTEM_X_PR_SEQ_MEM_SIZE() {}

        void Read( UnsignedS &Value )
        {
	    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);

	    Value = (ssba) ? ssba->CheckSequencerMemSize() : 0 ;

	    return;
        }
};
#endif


/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                          Syntax
//----------------------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_WAIT                  n/a                     SEQ.Wait()
//
////////////////////////////////////////////////////////////////////////////////

//
class SYSTEM_X_PR_SEQ_WAIT : public UTL_PROPERTY_BOOL_S 
{
public:
  SYSTEM_X_PR_SEQ_WAIT()
    : UTL_PROPERTY_BOOL_S(SYSTEM_PR_SEQ_WAIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE), TRUE) {}
  void Read(BoolS& value);
};

void  SYSTEM_X_PR_SEQ_WAIT::Read(BoolS& value)
{
  UINT status = 0;
  
  #ifdef TRACE_SEQ
  cout << "TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_WAIT Read() ";
  #endif

  StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
  
  if (IsSeqRecording()) 
    {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                      "Wait for sequencer syntax is not valid during sequence recording.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
  else
    {
      FloatS timeout;
      systemPropMan->GetProperty(SYSTEM_PR_SEQ_TIMEOUT, timeout);
      status = ssba->WaitForSequencer (timeout);
    }

  // return true or false
  // WaitForSequencer() returns non boolean status code
  
  #ifdef SQA_TRACE
  printf("Time Out errorcode = %08x\n", status);
  #endif

  switch (status)
    {
    case 1L:            ///STI_SUCCESFUL
      UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED);
      value = false;
      break;
    case 0xfffffff5:    ///STI_SEQ_TRIGGER_TIMEOUT
    case 0xfffffff6:    ///STI_SEQ_ACCESS_VIOLATION
    case 0xfffffff7:    ///STI_SEQ_TIME_OUT:
    default:
      value = true;
      break;      
    }

  #ifdef TRACE_SEQ
  value.Print();
  #endif
}

/////////////////////////////////////////////////////////////////////////////////
//
//        Property                      TASK                          Syntax
//----------------------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_TRIGGER_SETUP  SYSTEM_SEQ_WAIT_TRIGGER_TASK      SEQ.WaitForTrigger(pin)
//
////////////////////////////////////////////////////////////////////////////////


class SYSTEM_X_PR_SEQ_TRIGGER_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    SYSTEM_X_PR_SEQ_TRIGGER_SETUP()
      : UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_SEQ_TRIGGER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) {}
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
};


//// Sequencer implementation
void SYSTEM_X_PR_SEQ_TRIGGER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
    const SYSTEM_SEQ_TRIGGER_SETUP_STRUCT& st = (const SYSTEM_SEQ_TRIGGER_SETUP_STRUCT&)value;
    
    #ifdef TRACE_SEQ
    cout <<"TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_TRIGGER_SETUP Write : ";
    #endif
    
    if ( SYSTEM_SEQ_WAIT_TRIGGER_TASK == st.Task )
    {
        #ifdef TRACE_SEQ
        cout << "SYSTEM_SEQ_WAIT_TRIGGER_TASK";
        #endif
    
        FloatS timeout;
        systemPropMan->GetProperty(SYSTEM_PR_SEQ_TIMEOUT, timeout);

	if ( timeout > 1.0 )
	{
	    UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
			     "Wait period greater than 1.0 sec is not valid for SEQ.WaitForTrigger()", 
			     NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

        for (utl_IPinMLIter pIter = pins.Begin(utl_IPinML::RedMode::Remove); !pIter.End(); ++pIter)
        {
            SYNCBUS_LINE      syncLine     = (SYNCBUS_LINE)SYSTEMXDriver->GetTriggerSyncLine((*pIter).GetInstance());

            // wait for the trigger
            ssba->WaitForExternalTrigger(syncLine, timeout);
        }
    }
    else
    {
        #ifdef TRACE_SEQ
        cout << st.Task << "Invalid task";
        #endif
    
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Invalid Task.", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    
    #ifdef TRACE_SEQ
    cout << "\n";
    #endif
    
    return;
}



bool SYSTEM_X_PR_SEQ_TRIGGER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  StiSba* ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
  const SYSTEM_SEQ_TRIGGER_SETUP_STRUCT& st = (const SYSTEM_SEQ_TRIGGER_SETUP_STRUCT&)value;
  bool status = false;

  #ifdef TRACE_SEQ
  cout << "TRACE[SEQ] =====> SYSTEM_X_PR_SEQ_TRIGGER_SETUP Validate : ";
  #endif

  if ( SYSTEM_SEQ_WAIT_TRIGGER_TASK == st.Task )
    {
      #ifdef TRACE_SEQ
      cout << "SYSTEM_SEQ_WAIT_TRIGGER_TASK";
      #endif

      // TODO - verify that the in the pin variable the pins for the difeerent sites are the same
      // TODO - verify that there is a syncbus line for the pin
      if (!IsSeqRecording()) 
        {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Sequencer wait for trigger statement is valid only during sequence recording.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
      else if (pins.GetNumPins()!=1)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                          "This statement is not valid on multiple pins.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
      else if (SYSTEMXDriver->GetTriggerSyncLine((*pins.Begin()).GetInstance())==SYNCBUS_LINE_DISABLED)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                          "SyncRef is not connected  for the specified pin.", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
      else
        {
          status = true;   // passed ALL VALIDATION
        }
    }
  else
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Unrecognized task.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

  #ifdef TRACE_SEQ
  cout << "\n";
  #endif

  return status;
}




///////// Begin SyncRefs Properties

class SYSTEM_X_PR_TRIGGER_STATUS_CPU: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
	SYSTEM_X_PR_TRIGGER_STATUS_CPU( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
        		SYSTEM_PR_TRIGGER_STATUS_CPU,
            UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }
    void Read (const utl_IPinML& pins,   ConnectStateM1D& invalue);
} *SysPRTrigStatusCpuOut;

class SYSTEM_X_PR_TRIGGER_SYNCREF_CPU: public UTL_PROPERTY_STRING_PM1D
{
public:
	SYSTEM_X_PR_TRIGGER_SYNCREF_CPU( int maxResources ):
        UTL_PROPERTY_STRING_PM1D (SYSTEM_PR_TRIGGER_SYNCREF_CPU,
         	UTL_PROPERTY_CACHE_ONLY, maxResources, "") {}
    void Read (const utl_IPinML& pins,   StringM1D& invalue);
} *SysPRTrigSyncRefCpuOut;

class SYSTEM_X_PR_TRIGGER_STATUS_SEQUENCE: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
	SYSTEM_X_PR_TRIGGER_STATUS_SEQUENCE( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
        		SYSTEM_PR_TRIGGER_STATUS_SEQUENCE,
            UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }
} *SysPRTrigStatusSequence;


class SYSTEM_X_PR_TRIGGER_SYNCREF_SEQUENCE: public UTL_PROPERTY_STRING_PM1D
{
public:
	SYSTEM_X_PR_TRIGGER_SYNCREF_SEQUENCE( int maxResources ):
        UTL_PROPERTY_STRING_PM1D (SYSTEM_PR_TRIGGER_SYNCREF_SEQUENCE,
         	UTL_PROPERTY_CACHE_ONLY, maxResources, "") {}

} *SysPRTrigSyncRefSequence;

SYSTEM_X_PR_TRIGGER_STATUS_CPU  *SysPRTrigStatusCpuIn;
SYSTEM_X_PR_TRIGGER_SYNCREF_CPU *SysPRTrigSyncRefCpuIn;

void SYSTEM_X_PR_TRIGGER_STATUS_CPU::Read (const utl_IPinML& pins,   ConnectStateM1D& invalue)
{
    utl_IPinMLIter   pIter;
	utl_IRWEnumM1DIter   invalueItr(invalue, pIter);
	for (pIter = pins.Begin(); !pIter.End(); pIter++) {
		int instance = (*pIter).GetInstance();
		const utl_PinSRec *pinResource = (pIter);
		if ( pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGERIN )
			*invalueItr = SysPRTrigStatusCpuIn->GetCache(instance);
		else
			*invalueItr = SysPRTrigStatusCpuOut->GetCache(instance);
	}
}

void SYSTEM_X_PR_TRIGGER_SYNCREF_CPU::Read (const utl_IPinML& pins,   StringM1D& invalue)
{
    utl_IPinMLIter   pIter;
	utl_IRWStringM1DIter   invalueItr(invalue, pIter);
	for (pIter = pins.Begin(); !pIter.End(); pIter++) {
		int instance = (*pIter).GetInstance();
		const utl_PinSRec *pinResource = (pIter);
		if ( pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGERIN )
			*invalueItr = SysPRTrigSyncRefCpuIn->GetCache(instance);
		else
			*invalueItr = SysPRTrigSyncRefCpuOut->GetCache(instance);
	}
}

/////////////////////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_SYNC_SETUP (SYSTEM_PR_SYNC_SETUP)
/////////////////////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_SYNC_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    SYSTEM_X_PR_SYNC_SETUP() 
        : UTL_PROPERTY_STRUCT_PINML (SYSTEM_PR_SYNC_SETUP, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool SYSTEM_X_PR_SYNC_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const SYSTEM_SYNC_SETUP_STRUCT& syncSetup = static_cast<SYSTEM_SYNC_SETUP_STRUCT const &> (value);
    bool                            status    = true;

    if ( (syncSetup.Task != SYSTEM_SYNC_CONNECT_TASK)
         && (syncSetup.Task != SYSTEM_SYNC_DISCONNECT_TASK) )
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unrecognized task", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }
    
    return status;
}

void SYSTEM_X_PR_SYNC_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const SYSTEM_SYNC_SETUP_STRUCT& syncSetup = static_cast<SYSTEM_SYNC_SETUP_STRUCT const &> (value);
    const StringS empty_str("");

    #ifdef TRACE_SYNC
    printf("TRACE[SYNC] => SYSTEM_X_PR_SYNC_SETUP: SyncRef '%s'\n", (const char*)syncSetup.Name);
    #endif

    StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SSBA);
    if (!sba)
        return;

    SYNCBUS_LINE     systemSyncLine;  // NOTE: SYNCBUS_LINE is zero based sync line 0 thru 7

  switch (syncSetup.Task) {
  case SYSTEM_SYNC_CONNECT_TASK: {
    Core::Resource pxiRsrcProcessed;
    utl_IPinMLIter   pIter;
    utl_IRIntM1DIter syncRefLineIter(syncSetup.SyncRefLine, pIter);
    int              failed = 0;

    //    DumpSSBASyncRefRegisters("before connect");
    //    DumpSSBISyncRefRegisters("before Connect");

    for (pIter = pins.Begin(); !pIter.End(); pIter++) {
      UINT              slot         = TH_SLOT_SSBA;  // all SYSTRIG are on SSBA board
      UINT              instance     = (*pIter).GetInstance();
      const utl_PinSRec *pinResource = (pIter);

      failed         = 0;
      systemSyncLine = (SYNCBUS_LINE)(*syncRefLineIter); // line is for backplane for SYSTRIG

      if ( pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGERIN ) 
      {
          /////////////////////////////////////////////////////////////
          // SYSTEM SYNC LINE is RECEIVER
          //////////////////////////////////////////////////////////////

          // Note: Setting up SSBA Sync Line<->BackPlane Sync Line is done by instruments
          // setup ssbi system sync line <-> SSBA Sync Line
	  failed |= sba->SsbiSysSyncBusSlaveEnable (1,    systemSyncLine);                 // SSBI receive from system sync bus
	  failed |= sba->SeqTriggerReceiveSysSyncBusLine(systemSyncLine);
          if (!failed)
          {
        	  SysPRTrigStatusCpuIn->SetCache     (instance, CONNECT_ON);
        	  SysPRTrigSyncRefCpuIn->SetCache    (instance, syncSetup.Name);
              if (systemSyncLine != SYSTEMXDriver->GetTriggerSyncLine(instance))
              {
          		SysPRTrigStatusCpuOut->SetCache   (instance, CONNECT_OFF);
          		SysPRTrigStatusSequence->SetCache (instance, CONNECT_OFF);
          		SysPRTrigSyncRefCpuOut->SetCache  (instance, empty_str);
          		SysPRTrigSyncRefSequence->SetCache(instance, empty_str);
              }
          }
      }
      else if (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGEROUT) {
        /////////////////////////////////////////////////////////////
        // SYSTEM SYNC LINE is MASTER
        //////////////////////////////////////////////////////////////

        if (syncSetup.SyncRefSource == SYNC_REF_SOURCE_SEQUENCE) {
          failed |= sba->SeqTriggerDriveSysSyncBusLine (systemSyncLine);        // SSBI seq. trigger to drive system 
          failed |= sba->ReceiveSysSyncBusLine         (slot, systemSyncLine);  // SSBA receive from system sync
          failed |= sba->DriveBPSyncBusLine            (slot, systemSyncLine);  // SSBA drive back plane to cage
          if (!failed)
          {
      		SysPRTrigStatusCpuOut->SetCache     (instance, CONNECT_OFF);
      		SysPRTrigStatusSequence->SetCache(instance, CONNECT_ON);
      		SysPRTrigSyncRefCpuOut->SetCache     (instance, empty_str);
      		SysPRTrigSyncRefSequence->SetCache(instance, syncSetup.Name);
          }
        }
        else { // ( syncSetup.SyncRefSource == SYNC_REF_SOURCE_CPU )
          failed |= sba->CPUTriggerDriveSysSyncBusLine (systemSyncLine);        // SSBI cpu trigger to drive system sync
          failed |= sba->ReceiveSysSyncBusLine         (slot, systemSyncLine);  // SSBA receive from system sync
          failed |= sba->DriveBPSyncBusLine            (slot, systemSyncLine);  // SSBA drive back plane to cage
          if (!failed)
          {
      		SysPRTrigStatusCpuOut->SetCache     (instance, CONNECT_ON);
      		SysPRTrigStatusSequence->SetCache(instance, CONNECT_OFF);
      		SysPRTrigSyncRefCpuOut->SetCache     (instance, syncSetup.Name);
      		SysPRTrigSyncRefSequence->SetCache(instance, empty_str);
          }
        }
        if (!failed && systemSyncLine != SYSTEMXDriver->GetTriggerSyncLine(instance))
        {
    		SysPRTrigStatusCpuIn->SetCache (instance, CONNECT_OFF);
    		SysPRTrigSyncRefCpuIn->SetCache(instance, empty_str);
        }
      }
      else if (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYS_PXISYNC) {
        // now Resource(pinResource->GetResourceName()) guaranteed to exist
        try {
          Core::ResourceItem const &pxiRsrcItem(pinResource->GetTesterBusResourceItem());
          if (pxiRsrcProcessed.contains(pxiRsrcItem))
            ; // skip if processed rsrc (ie. shared rsrc)
          else {
            Cosmos::CapArea::Pointer &ita(getItaConnectSyncCapArea());
            ita->setS("HwContext.Resource", pinResource->GetResourceName().operator char const *());
            ita->setI((syncSetup.SyncRefSource == SYNC_REF_SOURCE_CPU) ? "Generator" : "Destination", systemSyncLine);
            pxiRsrcProcessed |= pxiRsrcItem;
          }
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(*pIter, GetName());
        // TODO need update cache?
      }

      if (failed) {
        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to ConnectSyncRef in legacy driver failed",
                        *((const utl_PinSRec*)pIter), UTL_VOID,
                        __FILE__, __LINE__);
      }
      else {
        // keep snap shot of connection status (w/ sync bus lines)
        // to be used in GenerateTrigger(), clearTrigger(), ReadTrigger()
        UINT syncInfo = systemSyncLine | ((UINT)(syncSetup.SyncRefSource) << 4);  // add syncRef source info to the syncLine to be used in cleartrigger

#if 0
		fprintf( stderr, "\t ####  SetTriggerSyncLine  : %d ==>> %d :: systemSyncLine %d  SyncRefSource %d\n", instance, syncInfo, systemSyncLine, (UINT)(syncSetup.SyncRefSource) ); 
#endif

        SYSTEMXDriver->SetTriggerSyncLine(instance, syncInfo);
      }
    }
  }
    //DumpSSBISyncRefRegisters("after Connect");
    //DumpSSBASyncRefRegisters("after Connect");
    break;

  case SYSTEM_SYNC_DISCONNECT_TASK: {
    Core::Resource pxiRsrcProcessed;
    utl_IPinMLIter   pIter;
    int              failed = 0;

    for (pIter = pins.Begin(); !pIter.End(); pIter++) {
      const utl_PinSRec *pinResource = (pIter);
      UINT              slot         = (*pIter).GetBoardSlot();
      UINT              instance     = (*pIter).GetInstance();

      systemSyncLine = SYSTEMXDriver->GetTriggerSyncLine(instance);
      if (   (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGERIN)
             || (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGEROUT) ) {
        // just disconnect, regardless of direction/source
	failed |= sba->SeqTriggerDisableSysSyncBusLine(systemSyncLine);       // disable seq trigger out
	failed |= sba->CPUTriggerDisableSysSyncBusLine(systemSyncLine);       // disable CPU Trigger Out
	if (!failed)
	{
		SysPRTrigStatusCpuIn->SetCache    (instance, CONNECT_OFF);
		SysPRTrigSyncRefCpuIn->SetCache   (instance, empty_str);
		SysPRTrigStatusCpuOut->SetCache   (instance, CONNECT_OFF);
		SysPRTrigStatusSequence->SetCache (instance, CONNECT_OFF);
		SysPRTrigSyncRefCpuOut->SetCache  (instance, empty_str);
		SysPRTrigSyncRefSequence->SetCache(instance, empty_str);
	}
      }
      else if (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYS_PXISYNC) {
        // now Resource(pinResource->GetResourceName()) guaranteed to exist
        try {
          Core::ResourceItem const &pxiRsrcItem(pinResource->GetTesterBusResourceItem());
          if (pxiRsrcProcessed.contains(pxiRsrcItem))
            ; // skip if processed rsrc (ie. shared rsrc)
          else {
            Cosmos::CapArea::Pointer &ita(getItaConnectSyncCapArea());
            ita->setS("HwContext.Resource", pinResource->GetResourceName().operator char const *());
            ita->setI("Generator",   ~systemSyncLine);
            ita->setI("Destination", ~systemSyncLine);
            pxiRsrcProcessed |= pxiRsrcItem;
          }
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(*pIter, GetName());
        // TODO need update cache?
      }
      if (failed) {
        UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncRef in legacy driver failed",  
                        *((const utl_PinSRec*)pIter), UTL_VOID, 
                        __FILE__, __LINE__); 
      }
      else {
        // keep snap shot of connection status (w/ sync bus lines)
        // to be used in GenerateTrigger(), clearTrigger(), ReadTrigger()
        SYSTEMXDriver->DeleteTriggerSyncLine(instance);
      }
    }
  }
    break;
  }

}


/////////////////////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_SYNC_TRIGGER (SYSTEM_PR_SYNC_TRIGGER)
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SYNC_TRIGGER : public UTL_PROPERTY_INT_PINML
{
public:
    SYSTEM_X_PR_SYNC_TRIGGER() 
      : UTL_PROPERTY_INT_PINML (SYSTEM_PR_SYNC_TRIGGER, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
    {
    }

    bool Validate (const utl_IPinML& pins, const int& value) const;
    //bool Validate (int hw_type, int pin_index, const int& value) const;

    void Write(const utl_IPinML& pins, const int& value);
};

bool SYSTEM_X_PR_SYNC_TRIGGER::Validate(const utl_IPinML& pins, const int& value) const
{
  bool isValid(true);
  if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
    for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
      int const instance(pinItr->GetInstance());
      if (SysPRTrigStatusCpuOut->GetCache(instance) == CONNECT_OFF &&
          SysPRTrigStatusSequence->GetCache(instance) == CONNECT_OFF) {
        isValid = false;
        std::ostringstream errMsg;
        errMsg << "No Sync Reference has been selected for the pin. Call ConnectSyncRef() first" 
               << "\nPin: "      << *systemPropMan->GetCurrentPins() 
               << "\nProperty: " << GetName();
        UTL_ReportExtValidationError(errMsg.str().c_str());
      }
    }
  }
  return isValid;
}

void SYSTEM_X_PR_SYNC_TRIGGER::Write(const utl_IPinML& pins, const int& value)
{
  StiSba*     sba     = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
  StiIDriver* idriver = (StiIDriver*) GetIDriverPointer(TH_SLOT_SBA);

  int  failed = 0;
  bool triggered[8];

  for (int idx=0; idx<8; idx++) triggered[idx] = false;

  utl_IPinMLIter pIter;
  for (pIter = pins.Begin(); !pIter.End(); ++pIter) {
    const utl_PinSRec *pinResource = (pIter);
    UINT              slot         = (*pIter).GetBoardSlot();
    UINT              pinIndex     = (*pIter).GetPinIndex();
    UINT              instance     = (*pIter).GetInstance();
    SYNCBUS_LINE      syncLine     = (SYNCBUS_LINE)SYSTEMXDriver->GetTriggerSyncLine(instance);

    // SYNCBUS_LINE is based zero (valid 0 thru 7)
    if ((syncLine >= 0) && (syncLine <= 7)) {
      //  check to see if already triggered; trigger only once per sync line per statement
      if (!triggered[syncLine]) {
        if (IsSeqRecording()) {
          idriver->SetSequenceExternalTrigger(syncLine);
          idriver->ResetSequenceExternalTrigger(syncLine);
        }
        else {
          failed |= sba->GenerateSysSyncBusCPUTrigger(syncLine);
#ifdef TRACE_SYNC
          printf("TRACE[SYNC] => generate cx sync%d trigger\n", syncLine);
#endif
        }
        triggered[syncLine] = true;
      }
    }
  }

  if (failed) {
    UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to GenerateTrigger in legacy driver failed",
                    *((const utl_PinSRec*)pIter), UTL_VOID,
                    __FILE__, __LINE__);
  }
}

/////////////////////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_SYNC_READ_TRIGGER (SYSTEM_PR_SYNC_READ_TRIGGER)
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SYNC_READ_TRIGGER : public UTL_PROPERTY_BOOL_PM1D
{
public:
    SYSTEM_X_PR_SYNC_READ_TRIGGER()
      :	UTL_PROPERTY_BOOL_PM1D(SYSTEM_PR_SYNC_READ_TRIGGER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), 1, false)
    {
    }

    //bool Validate (const utl_IPinML& pins, const BoolM1D& value) const;
    //bool Validate (int hw_type, int pin_index, const BoolM1D& value) const;

    void Read(const utl_IPinML& pins, BoolM1D& value);
};

void SYSTEM_X_PR_SYNC_READ_TRIGGER::Read(const utl_IPinML& pins, BoolM1D& value)
{
  StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    
  //DumpSSBISyncRefRegisters("read_trigger");
  //DumpSSBASyncRefRegisters("read_trigger");

  utl_IPinMLIter pIter;
  utl_IRWBoolM1DIter valueIter(value, pIter);
  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
    const utl_PinSRec *pinResource = (pIter);
    UINT              slot         = (*pIter).GetBoardSlot();
    SITE              siteIndex    = (*pIter).GetSite();
    UINT              pinIndex     = (*pIter).GetPinIndex();
    UINT              instance     = (*pIter).GetInstance();
    SYNCBUS_LINE      syncLine     = (SYNCBUS_LINE)SYSTEMXDriver->GetTriggerSyncLine(instance); //0 thru 7
        
    *valueIter = sba->IsSyncBusTriggered(slot, syncLine);
    // value[siteIndex][pinIndex] = sba->IsSyncBusTriggered(slot, syncLine); 
#ifdef TRACE_SYNC
    printf("TRACE[SYNC] => read trigger status [slot:%d syncLine:%d] %s\n", 
           slot, syncLine, sba->IsSyncBusTriggered(slot, syncLine) ? "true":"false");
#endif
  }
}

/////////////////////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_SYNC_CLEAR_TRIGGER (SYSTEM_PR_SYNC_CLEAR_TRIGGER)
////////////////////////////////////////////////////////////////////////////////
class SYSTEM_X_PR_SYNC_CLEAR_TRIGGER : public UTL_PROPERTY_INT_PINML
{
public:
    SYSTEM_X_PR_SYNC_CLEAR_TRIGGER() 
        : UTL_PROPERTY_INT_PINML (SYSTEM_PR_SYNC_CLEAR_TRIGGER, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }

    void Write(const utl_IPinML& pins, const int& value);
};

void SYSTEM_X_PR_SYNC_CLEAR_TRIGGER::Write(const utl_IPinML& pins, const int& value)
{
  StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
  StiIDriver* idriver = (StiIDriver*) GetIDriverPointer(TH_SLOT_SBA);
  int     failed = 0;
  bool    cleared[8];

  for (int idx=0; idx<8; idx++) cleared[idx] = false;

  utl_IPinMLIter pIter;
  for (pIter = pins.Begin(); !pIter.End(); ++pIter) {
    const utl_PinSRec *pinResource = (pIter);
    UINT              slot         = (*pIter).GetBoardSlot();
    SITE              siteIndex    = (*pIter).GetSite();
    UINT              pinIndex     = (*pIter).GetPinIndex();
    UINT              instance     = (*pIter).GetInstance();
    SYNCBUS_LINE      syncLine     = (SYNCBUS_LINE)SYSTEMXDriver->GetTriggerSyncLine(instance);
    UINT              syncSource   = (SYNCBUS_LINE)SYSTEMXDriver->GetTriggerSource(instance);

    // SYNCBUS_LINE is based zero (valid 0 thru 7)
    if ( (syncLine >= 0) && (syncLine <= 7) ) {
      if (   (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGERIN)
             || (pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGEROUT) ) {
        //  check to see if already triggered; trigger only once per sync line per statement
        if (!cleared[syncLine]) {
          if (SYNC_REF_SOURCE_SEQUENCE == syncSource) {
            if ( pinResource->GetHardwareType() == SYSTEMXDriver->HWTypeSYSX_TRIGGERIN ) {
              failed |= sba->ResetSeqTrigger   (slot, syncLine);

#ifdef TRACE_SYNC
              printf("TRACE[SYNC] => clear cx sequencer input trigger sync%d\n", syncLine);
#endif
            }
            else { // SYSTRIGOUT
              idriver->ResetSequenceExternalTrigger(syncLine);

#ifdef TRACE_SYNC
              printf("TRACE[SYNC] => clear cx sequencer output trigger sync%d\n", syncLine);
#endif
            }
          }
          else { // syncSource is SYNC_REF_SOURCE_CPU

            failed |=  sba->ResetSyncBusTriggerDetect(slot, syncLine);

#ifdef TRACE_SYNC
            printf("TRACE[SYNC] => reset cx sync%d trigger detect  --- slot %d\n", syncLine, slot);
#endif
          }
          cleared[syncLine] = true;
        }
      }
    }

    if (failed) {
      UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to DisconnectSyncRef in legacy driver failed",  
                      *((const utl_PinSRec*)pIter), UTL_VOID, 
                      __FILE__, __LINE__); 
    }
  }
}

///////// End SyncRefs Properties

//////////////////////////////////////////////////////////////////
//   begin             DUT BUS Related properties
//  Property: SYSTEM_X_PR_BUS_IO_SETUP (SYSTEM_PR_BUS_IO_SETUP)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_BUS_IO_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
  SYSTEM_X_PR_BUS_IO_SETUP () :
    UTL_PROPERTY_STRUCT_PINML(UTL::SYSTEM_PR_BUS_IO_SETUP,
                              UTL_PROPERTY_WRITE_ONLY) {}
  ~SYSTEM_X_PR_BUS_IO_SETUP () {}

  bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const {
    SYSTEM_BUS_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_IO_SETUP_STRUCT&)value;
    bool valid = true;

    // only supports read and write of word in system_x
    if (busSetup.Task != SYSTEM_BUS_WRITE_WORD_TASK
        && busSetup.Task != SYSTEM_BUS_READ_WORD_TASK) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "DUT Bus write of word arrays are not supported for X-series.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
	
    // valid register range is 0 thru 15 
    if (busSetup.Address < 0 || busSetup.Address > 15) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Valid register range is 0 thru 15 for DUT Bus IO.", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    return valid;
  }

  void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {
    SYSTEM_BUS_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_IO_SETUP_STRUCT&)value;

    switch (busSetup.Task) {
    case SYSTEM_BUS_WRITE_WORD_TASK: {
      StiSba*        ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
      unsigned short reg  = (unsigned short)(busSetup.Address);
      unsigned short data;


      for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++) {
	  UINT slot      = (*ipin).GetBoardSlot();
	  SITE siteIndex = (*ipin).GetSite();
	  UINT pinIndex  = (*ipin).GetPinIndex();

	  data = (unsigned short)(0x00FF & busSetup.Data[siteIndex][pinIndex]); 
	  ssba->WriteDutBusRegister(slot, reg, data);
	  
	  //printf("W:%d:%d:%d:%d\n", siteIndex, slot, reg, data);
      }
    }
	    break;

    case SYSTEM_BUS_READ_WORD_TASK: {
      // save the setup to global variable 'busReadSetup'
      // 'busReadSetup' is used in SYSTEM_PR_BUS_READ_DATA property
      busReadSetup = &busSetup;  

      // SYSTEM_X_PR_BUS_READ_DATA property is called 
      // from generic driver to finish reading data
    }
	    break;
    }
  }
};


class SYSTEM_X_PR_BUS_NO_PIN_IO_SETUP : public UTL_PROPERTY_STRUCT
{
public:
  SYSTEM_X_PR_BUS_NO_PIN_IO_SETUP () :
    UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_BUS_NO_PIN_IO_SETUP,
                        UTL_PROPERTY_WRITE_ONLY) {}

  bool Validate(const UTL_GENERIC_STRUCT& value) const {
    SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT&)value;
    bool valid = true;

    // only supports read and write of word in system_x
    if (busSetup.Task != SYSTEM_BUS_WRITE_WORD_TASK
        && busSetup.Task != SYSTEM_BUS_READ_WORD_TASK) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "DUT Bus write of word arrays are not supported for X-series.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
	
    // only supports cages 0 thru 3
    if ( (busSetup.BusInstance < UnsignedS(0)) || (busSetup.BusInstance > UnsignedS(3))) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Valid bus instance is 0 thru 3 for DUT Bus IO.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    // only supports bus type parallel
    if (busSetup.BusType != SYSBusTypeS(SYS_BUS_PARALLEL)) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Invalid bus type; x-series only supports SYS_BUS_PARALLEL.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    // valid register range is 0 thru 15 
    if (busSetup.Address < 0 || busSetup.Address > 15 ) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Valid register range is 0 thru 15 for DUT Bus IO.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    return valid;
  }

  // write
  void Write(const UTL_GENERIC_STRUCT& value) {
    SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT&)value;

    switch (busSetup.Task) {
    case SYSTEM_BUS_WRITE_WORD_TASK: {
      StiSba*        ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
      unsigned short reg  = (unsigned short)(busSetup.Address);
      UINT           slot = ((UINT)(busSetup.BusInstance)*32)+1;

      unsigned short data = (unsigned short)(0x00FF & busSetup.Data[0]); 
      ssba->WriteDutBusRegister(slot, reg, data);
    }
	    break;

    case SYSTEM_BUS_READ_WORD_TASK: {
      // save the setup to global variable 'busReadSetup'
      // 'busReadSetup' is used in SYSTEM_PR_BUS_READ_DATA property
      noPinBusReadSetup = &busSetup;  

      // SYSTEM_X_PR_BUS_NO_PIN_READ_DATA property is called 
      // from generic driver to finish reading data
    }
	    break;
    }
  }
};

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_BUS_READ_DATA (SYSTEM_PR_BUS_READ_DATA)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_BUS_READ_DATA : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  SYSTEM_X_PR_BUS_READ_DATA()
    : UTL_PROPERTY_UNSIGNED_PM1D(SYSTEM_PR_BUS_READ_DATA,
                                 UTL_PROPERTY_READ_ONLY,
                                 4 * 4,		//	4 channels per board times 4 SSBAs max
                                 0x0001) 
	{
	    m_localDataMap.clear();
	}

  void Read (const utl_IPinML& pins, UnsignedM1D& data) {
    StiSba * ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
    unsigned short reg  = (unsigned short)(busReadSetup->Address);
    unsigned short value = 0x0000;

    // storage for storing the data per slot; tobe cleared before every read
    m_localDataMap.clear();

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++) {
	    UINT slot      = (*ipin).GetBoardSlot();
	    SITE siteIndex = (*ipin).GetSite();
	    UINT pinIndex  = (*ipin).GetPinIndex();

	    // set map iterator to specified slot
	    it = m_localDataMap.find(slot);

	    if ( it == m_localDataMap.end() )
	    {
		// this slot has not been read before; retrieve from actual hardware
		ssba->ReadDutBusRegister(slot, reg, &value, true);  // set 'preread' to true
		data[siteIndex][pinIndex] = (UnsignedS)(value);
		m_localDataMap[slot] = (UnsignedS)(value);

		//printf("R(hw):%d:%d:%d:%d\n", siteIndex, slot, reg, value);
	    }
	    else
	    {
		// this slot has been read before; just retrieve from the m_localDataMap
		data[siteIndex][pinIndex] = it->second;                

		//printf("R():%d:%d:%d\n", siteIndex, slot, (unsigned int)(it->second));
	    }
    }
  }

    std::map<UINT, UnsignedS> m_localDataMap;  // UINT:slot  UnsignedS:readValue
    std::map<UINT, UnsignedS>::iterator it;
};

class SYSTEM_X_PR_BUS_NO_PIN_READ_DATA : public UTL_PROPERTY_UNSIGNED_S1D
{
public:
  SYSTEM_X_PR_BUS_NO_PIN_READ_DATA()
    : UTL_PROPERTY_UNSIGNED_S1D(SYSTEM_PR_BUS_NO_PIN_READ_DATA,
                              UTL_PROPERTY_READ_ONLY) {}

  void Read (UnsignedS1D& data) {
    StiSba *ssba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);
    unsigned short reg  = (unsigned short)(noPinBusReadSetup->Address);
    unsigned short value = 0x0000;
    UINT           slot  = (noPinBusReadSetup->BusInstance * 32)+1;

    ssba->ReadDutBusRegister(slot, reg, &value, true);  // set 'preread' to true
    data[0]= (UnsignedS)(value);
  }
};


//////////////////////////////////////////////////////////////////
//   end             DUT BUS Related properties
//////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////
//   begin           DUTBoard/TestHead Related properties
//  Property: SYSTEM_X_PR_HEAD_TYPE (SYSTEM_PR_HEAD_TYPE)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_HEAD_TYPE : public UTL_PROPERTY_STRING_S
{
public:
  SYSTEM_X_PR_HEAD_TYPE() :
    UTL_PROPERTY_STRING_S(UTL::SYSTEM_PR_HEAD_TYPE, // property id
                          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), "N/A")
  {}
  ~SYSTEM_X_PR_HEAD_TYPE() {}

  void Read(StringS &Value) {
    Value = Core::TesterBusIf().getSystemTypeName().c_str();
  }
};


//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_HEAD_POWER (SYSTEM_PR_HEAD_POWER)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_HEAD_POWER : public UTL_PROPERTY_BOOL_S
{
public:
  SYSTEM_X_PR_HEAD_POWER() : UTL_PROPERTY_BOOL_S(UTL::SYSTEM_PR_HEAD_POWER, // property id
                                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE
                                                                            | UTL_PROPERTY_WITHOUT_CACHE
                                                                            | UTL_PROPERTY_READ_ONLY
                                                                            | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                                 FALSE) {}
  ~SYSTEM_X_PR_HEAD_POWER() {}

  void Read( BoolS &value )
  {
    bool powerStatus =  (StiIDriver::OemTesterPresent()) ? true : false;

    if (StiIDriver::BusFault()) {
      UTL_ReportError(UTL_ERR_INTERNAL, 
                      "SYSTEM ERROR: Tester Bus Fault detected.  Cycle TH power and restart the tester .");
      powerStatus = false;
    }

    value = BoolS(powerStatus);
  }
};


//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_PRESENT (SYSTEM_PR_DB_PRESENT)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_PRESENT : public UTL_PROPERTY_BOOL_S
{
public:
  SYSTEM_X_PR_DB_PRESENT() : UTL_PROPERTY_BOOL_S(UTL::SYSTEM_PR_DB_PRESENT, // property id
                                                 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE
                                                                            | UTL_PROPERTY_WITHOUT_CACHE
                                                                            | UTL_PROPERTY_READ_ONLY
                                                                            | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                                 FALSE) {}
  ~SYSTEM_X_PR_DB_PRESENT() {}

  void Read( BoolS &value )
  {
    Core::Resource lbRrc("LoadBoardHandler");
    if (lbRrc.empty()) {
      value = false; // Can't happen?
    } else {
      Core::Resource lb1(lbRrc.getFirstResourceItem());
      Core::HWContext hwc;
      Core::HWContext::ResourcePusher pusher(hwc, lb1);
      value = (static_cast<CommonSys::LoadBoard &>(lb1.getInstrument())).getHwInterface().isLbrdPresent(hwc);
    }
  }
}; // end class SYSTEM_X_PR_DB_PRESENT


//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_POWER (SYSTEM_PR_DB_POWER)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_POWER : public UTL_PROPERTY_BOOL_S
{
public:
  SYSTEM_X_PR_DB_POWER() : UTL_PROPERTY_BOOL_S(UTL::SYSTEM_PR_DB_POWER, // property id
                                               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE
                                                                          | UTL_PROPERTY_WITHOUT_CACHE
                                                                          | UTL_PROPERTY_READ_ONLY
                                                                          | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                               FALSE) {}
  ~SYSTEM_X_PR_DB_POWER() {}

  void Read( BoolS &value )
  {
    bool saPowered = false;

    if (StiIDriver::OemTesterPresent()) {
      if (!StiIDriver::IsDutSiteOff()) {
        saPowered = true;
      }
    }

    value = BoolS(saPowered);
  }
};

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_PREFIX (SYSTEM_PR_DB_PREFIX)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_PREFIX : public UTL_PROPERTY_UNSIGNED_S
{
public:
  SYSTEM_X_PR_DB_PREFIX()
    : UTL_PROPERTY_UNSIGNED_S(UTL::SYSTEM_PR_DB_PREFIX, // property id
                              UTL_PROPERTY_CACHE_ONLY,
                              0) {}
};

static SYSTEM_X_PR_DB_PREFIX* SysDbPrefix = NULL;

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_PART_NUMBER (SYSTEM_PR_DB_PART_NUMBER)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_PART_NUMBER : public UTL_PROPERTY_UNSIGNED_S
{
public:
  SYSTEM_X_PR_DB_PART_NUMBER()
    : UTL_PROPERTY_UNSIGNED_S(UTL::SYSTEM_PR_DB_PART_NUMBER, // property id
                              UTL_PROPERTY_CACHE_ONLY,
                              0) {}
};

static SYSTEM_X_PR_DB_PART_NUMBER* SysDbPartNumber = NULL;

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_VARIATION (SYSTEM_PR_DB_VARIATION)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_VARIATION : public UTL_PROPERTY_UNSIGNED_S
{
public:
  SYSTEM_X_PR_DB_VARIATION()
    : UTL_PROPERTY_UNSIGNED_S(UTL::SYSTEM_PR_DB_VARIATION, // property id
                              UTL_PROPERTY_CACHE_ONLY,
                              0) {}
};

static SYSTEM_X_PR_DB_VARIATION* SysDbVariation = NULL;

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_REVISION (SYSTEM_PR_DB_REVISION)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_REVISION : public UTL_PROPERTY_STRING_S
{
public:
  SYSTEM_X_PR_DB_REVISION()
    : UTL_PROPERTY_STRING_S(UTL::SYSTEM_PR_DB_REVISION, // property id
                            UTL_PROPERTY_CACHE_ONLY,
                            "") {}
};

static SYSTEM_X_PR_DB_REVISION* SysDbRevision = NULL;

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_SERIAL_NUMBER (SYSTEM_PR_DB_SERIAL_NUMBER)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_SERIAL_NUMBER : public UTL_PROPERTY_STRING_S
{
public:
  SYSTEM_X_PR_DB_SERIAL_NUMBER()
    : UTL_PROPERTY_STRING_S(UTL::SYSTEM_PR_DB_SERIAL_NUMBER, // property id
                            UTL_PROPERTY_CACHE_ONLY,
                            "") {}
};

static SYSTEM_X_PR_DB_SERIAL_NUMBER* SysDbSerialNumber = NULL;

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_DATE (SYSTEM_PR_DB_DATE)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_DATE : public UTL_PROPERTY_STRING_S
{
public:
  SYSTEM_X_PR_DB_DATE()
    : UTL_PROPERTY_STRING_S(UTL::SYSTEM_PR_DB_DATE, // property id
                            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY),
                            "") {}
};

static SYSTEM_X_PR_DB_DATE* SysDbDate = NULL;

//////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_IDPROM (SYSTEM_PR_DB_IDPROM)
//////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_IDPROM : public UTL_PROPERTY_ENUM_S<UTL::DUT_BOARD_IDPROM>
{
public:
  SYSTEM_X_PR_DB_IDPROM()
    : UTL_PROPERTY_ENUM_S<UTL::DUT_BOARD_IDPROM>(UTL::SYSTEM_PR_DB_IDPROM, // property id
                                                         UTL_PROPERTY_WRITE_ONLY,
                                                         DUT_BOARD_MAIN) 
  {
    AddConstraint(DUT_BOARD_MAIN);  // MAIN DUT Board
    AddConstraint(DUT_BOARD_AUX1);  // SCM or adapter (ie Ex-to-HF adapter board)
  }

  void Write( const DUTBoardIDPromS& IDProm) 
  {
    // Initialize the Cache() for all corresponding properties to "no loadboard"
    SysDbPrefix->SetCache(UnsignedS(0));
    SysDbPartNumber->SetCache(UnsignedS(0));
    SysDbVariation->SetCache(UnsignedS(0));
    SysDbRevision->SetCache(StringS(""));
    SysDbSerialNumber->SetCache(StringS(""));
    SysDbDate->SetCache(StringS(""));

    Core::Resource lbrdHandlers("LoadBoardHandler");
    if (lbrdHandlers.empty()) {
      // Can't happen; an Xseries can't exist without an SSBA - Lew
      UTL_ReportError(UTL_ERR_INTERNAL, "SYSTEM_ERROR: LoadBoardHandler Resource not found.");
      return;
    }
    if (!UTL_DRIVER_MANAGER::isSimulator() && StiIDriver::IsDutSiteOff())
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL , "DUT POWER OFF: Please turn the dut power on",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    if (IDProm != DUT_BOARD_MAIN && IDProm != DUT_BOARD_AUX1) {
        std::stringstream space;
        space << "Invalid PROM (" << idPromToString(IDProm) << ")";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, space.str().c_str());
	return;
    }

    // Issue redetection to the loadboard handler.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
    {
        CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
        CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
        CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(hwIf.getHandler());
        lbh.initialize(hwc); // Reads the eeprom(s) & possibly redetecting a new loadboard.
    }
    CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
    CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
    if ( !hwIf.isLbrdPresent(hwc)) {
      return; // initialize() did not detect a loadboard
    }

    // The parameter (MAIN v.s. AUX1) selects which i2C interface to use.
    // Note that the Xseries convention is for
    // the loadboard eeprom to be on MAIN,
    // and adapter eeprom to be on AUX, but they could be swapped.
    // This function reads the specified eeprom
    // regardless of which board (loadboard v.s. adapter) it is on.

    Core::InstrumentId instId;
    if (IDProm == DUT_BOARD_MAIN) {
      // For MAIN use the same logic used by DMDx and DMD 
      instId = loadBoard.getId();
      std::string lbName(instId.partName());
      // Simulating a loadboard in the unison_config file is internal-use-only-feature.
      // This API supports the unit test feature by assuming that neither a real or simulated loadboard
      // will be called "NotPresent".  "NotPresent" is a fake name created by the LoadBoardHandler.
      // For customers running in simulation mode, (or real tester with no loadboard) this API returns all zeros.
      if ( !lbName.compare("NotPresent")) {
        return;
      }
    }
    else if (IDProm == DUT_BOARD_AUX1) {
      // For AUX1 use legacy Xseries logic
      std::string eepName("Aux");
      Core::I2C_Bus *i2c(&hwIf.i2cBus());

      int eepAddr(0);
      int eeSize = 1024; // For simulation;
      if (!UTL_DRIVER_MANAGER::isSimulator())
          eeSize = Xseries::LBEepSec::determineSize(hwc,*i2c); // Usually 2048 (24LC16), but could be 1024 (24LC08)
      if (eeSize == 0)
          eeSize = 1024; // Eeprom doesn't exist, let it continue and get an invalid Eeprom object
      Core::I2C_EepromT0 eep(loadBoard.getInstrInfo(), eepName, *i2c, eepAddr, eeSize, Core::I2C_Bus::S100k);

      Xseries::XseriesIdTranslator idTrans(new Xseries::LBEepIdSec(eep, eepAddr), instId);
      idTrans.registerId(instId);

      bool eepromValid(false);

      // SPR151127 - No Exception when the eeprom is missing
      try {
        // Read the eeprom into lbrdId
        eepromValid = idTrans.updateInstrId(hwc);
      }
      catch(Cosmos::HwError &excep) {
        // SPR151127 - No Exception when the eeprom is missing,
        // which is the only known case that causes an exception.
	    // Other exceptions are caught at a higher level.
        const Cosmos::ErrorData &err(excep.getErrorData());
        // Need more? Use err.getDetail()
        SysDbDate->SetCache(StringS("Access Timeout"));
        return;
      }

      if ( !eepromValid) {
        SysDbDate->SetCache(StringS("Invalid Checksum"));
        return;
      }
    }

    //  SetCache() for all corresponding properties
    // Concatenate the PartNumber and Variation (12-34-5)
    // then use sscan to separate them into integers (12, 34, 5)
    unsigned int prefix(0);
    unsigned int partNum(0);
    unsigned int varNum(0);
    std::string preNumVers = instId.partNum() + "-" + instId.variationId();
    sscanf(preNumVers.c_str(), "%u-%u-%u", &prefix, &partNum, &varNum);
    SysDbPrefix->SetCache(UnsignedS(prefix));
    SysDbPartNumber->SetCache(UnsignedS(partNum));
    SysDbVariation->SetCache(UnsignedS(varNum));
    SysDbRevision->SetCache(StringS(instId.revisionId().c_str()));
    SysDbSerialNumber->SetCache(StringS(instId.serialNum().c_str()));
    SysDbDate->SetCache(StringS(instId.comment().c_str()));
  } // end SYSTEM_X_PR_DB_IDPROM::Write()

}; // end SYSTEM_X_PR_DB_IDPROM

//////////////////////////////////////////////////////////////////
//   end           DUTBoard/TestHead Related properties
//////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_EEPROM_SETUP (SYSTEM_PR_DB_EEPROM_SETUP)
/////////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_EEPROM_SETUP : public UTL_PROPERTY_STRUCT
{
public:
	SYSTEM_X_PR_DB_EEPROM_SETUP () :
    UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DB_EEPROM_SETUP,
    					(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WRITE_ONLY)) {}

  void Write(const UTL_GENERIC_STRUCT& value)
  {
		SYSTEM_DUT_BOARD_DATA_STRUCT& st = (SYSTEM_DUT_BOARD_DATA_STRUCT&)value;

	    if (UTL_DRIVER_MANAGER::isSimulator())
	        return;

		switch (st.Task)
		{
			case SYSTEM_DUT_WRITE_TASK:
			{
				Core::Resource lbrdHandlers("LoadBoardHandler");
				if (lbrdHandlers.empty()) {
				  // Can't happen; an Xseries can't exist without an SSBA - Lew
				  UTL_ReportError(UTL_ERR_INTERNAL, "SYSTEM_ERROR: LoadBoardHandler Resource not found.");
				  return;
				}
				if (!UTL_DRIVER_MANAGER::isSimulator() && StiIDriver::IsDutSiteOff())
				  UTL_ReportError(UTL_ERR_GENERIC_CRITICAL , "DUT POWER OFF: Please turn the dut power on",
						  NO_SITES, UTL_VOID, __FILE__, __LINE__);

				if (st.IDProm != DUT_BOARD_MAIN && st.IDProm != DUT_BOARD_AUX1) {
				  std::stringstream space;
				  space << "Invalid PROM (" << idPromToString(st.IDProm) << ")";
				  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, space.str().c_str());
				  return;
				}


				Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
				Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
                {
                    CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
                    CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
                    CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(hwIf.getHandler());
                    lbh.initialize(hwc); // Reads the eeprom(s)
                }
                CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
                CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
				if ( !hwIf.isLbrdPresent(hwc)) {
				  return; // initialize() did not detect a loadboard
				}

				// The parameter (MAIN v.s. AUX1) selects which i2C interface to use.
				// Note that the Xseries convention is for
				// the loadboard eeprom to be on MAIN,
				// and adapter eeprom to be on AUX, but they could be swapped.
				// This function reads the specified eeprom
				// regardless of which board (loadboard v.s. adapter) it is on.


                std::string errDetail;
                Core::I2C_EepromT0 *eep(0);
                Core::Eeprom *user_section(0);
				if (st.IDProm == DUT_BOARD_MAIN) {
                    user_section = loadBoard.findEeprom("Lbrd-User");
                    if (!user_section) {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "InstrumentId not found for LoadBoard IDProm");
                        return;
                    }
                }
                else if ( DUT_BOARD_AUX1 == st.IDProm ) {
                    int eepAddr(0);
                    int eeSize = 1024;
                    if (!UTL_DRIVER_MANAGER::isSimulator())
                        eeSize = Xseries::LBEepSec::determineSize(hwc,hwIf.i2cBus()); // Usually 2048 (24LC16), but could be 1024 (24LC08)
                    if (eeSize == 0)
                        eeSize = 1024; // Eeprom doesn't exist, let it continue and get an invalid Eeprom object
                    eep = new Core::I2C_EepromT0(loadBoard.getInstrInfo(), "User", hwIf.i2cBus(), eepAddr, eeSize, Core::I2C_Bus::S100k);
                    user_section = new Xseries::LBEepUserSec(*eep, eepAddr);
                }

				int size = st.Data.GetSize();
				unsigned char data[size];

				//write process will be terminated if the customer
				//tries to write more bytes than will fit into eeprom
				if ((st.Address + size) > user_section->getSize())
				{
                    errDetail = "Address + Count is out of eeprom user space( " + std::to_string(user_section->getSize()) + " )"; 
				}
                else {
                    for(int i = 0; i < size; ++i)
                    {
                        if (st.Data[i] < 0 || st.Data[i] > 255)
                        {
                            errDetail = "Data element[" + std::to_string(i) + "]=" + std::to_string(st.Data[i]) + " exceeds range. Value must be 0 to 255.";
                            break;
                        }
                        data[i] = (unsigned int)st.Data[i];
                    }
                    if (errDetail.empty())
                         user_section->write(hwc, st.Address, data, size);//will write array of 1-byte data into eeprom
                }
                if (eep) {
                    delete eep; 
                    delete user_section;
                }
                if (!errDetail.empty()) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errDetail.c_str());
                    return;
                }
			}
			break;

			case SYSTEM_DUT_READ_TASK:
			{
				// save the setup to global variable 'dutBoardReadSetup'
				// 'dutBoardReadSetup' is used in SYSTEM_PR_DB_READ_EEPROM property
				dutBoardReadSetup = &st;
				// SYSTEM_X_PR_DB_READ_EEPROM property is called
				// from generic driver to finish reading data
			}
			break;
		}
  }
};

////////////////////////////////////////////////////////////////////
//  Property: SYSTEM_X_PR_DB_READ_EEPROM (SYSTEM_PR_DB_READ_EEPROM)
////////////////////////////////////////////////////////////////////

class SYSTEM_X_PR_DB_READ_EEPROM : public UTL_PROPERTY_UNSIGNED_S1D
{
public:
	SYSTEM_X_PR_DB_READ_EEPROM()
    : UTL_PROPERTY_UNSIGNED_S1D(UTL::SYSTEM_PR_DB_READ_EEPROM,
    						   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_READ_ONLY)) {}

	void Read (UnsignedS1D& data)
	{
		Core::Resource lbrdHandlers("LoadBoardHandler");
		if (lbrdHandlers.empty()) {
		  // Can't happen; an Xseries can't exist without an SSBA - Lew
		  UTL_ReportError(UTL_ERR_INTERNAL, "SYSTEM_ERROR: LoadBoardHandler Resource not found.");
		  return;
		}
		if (!UTL_DRIVER_MANAGER::isSimulator() && StiIDriver::IsDutSiteOff())
		  UTL_ReportError(UTL_ERR_GENERIC_CRITICAL , "DUT POWER OFF: Please turn the dut power on",
				  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		if (dutBoardReadSetup->IDProm != DUT_BOARD_MAIN && dutBoardReadSetup->IDProm != DUT_BOARD_AUX1) {
		  std::stringstream space;
		  space << "Invalid PROM (" << idPromToString(dutBoardReadSetup->IDProm) << ")";
		  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, space.str().c_str());
		  return;
		}

		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
        {
            CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
            CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
            CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(hwIf.getHandler());
            lbh.initialize(hwc); // Reads the eeprom(s)
        }
        CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
        CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
		if ( !hwIf.isLbrdPresent(hwc)) {
		  return; // initialize() did not detect a loadboard
		}

		// The parameter (MAIN v.s. AUX1) selects which i2C interface to use.
		// Note that the Xseries convention is for
		// the loadboard eeprom to be on MAIN,
		// and adapter eeprom to be on AUX, but they could be swapped.
		// This function reads the specified eeprom
		// regardless of which board (loadboard v.s. adapter) it is on.

        std::string errDetail;
        Core::I2C_EepromT0 *eep(0);
        Core::Eeprom *user_section(0);
        if (dutBoardReadSetup->IDProm == DUT_BOARD_MAIN) {
            user_section = loadBoard.findEeprom("Lbrd-User");
            if (!user_section) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "InstrumentId not found for LoadBoard IDProm");
                return;
            }
        }
        else if ( DUT_BOARD_AUX1 == dutBoardReadSetup->IDProm ) {
            int eepAddr(0);
            int eeSize = 1024;
            if (!UTL_DRIVER_MANAGER::isSimulator())
                eeSize = Xseries::LBEepSec::determineSize(hwc,hwIf.i2cBus()); // Usually 2048 (24LC16), but could be 1024 (24LC08)
            if (eeSize == 0)
                eeSize = 1024; // Eeprom doesn't exist, let it continue and get an invalid Eeprom object
            eep = new Core::I2C_EepromT0(loadBoard.getInstrInfo(), "User", hwIf.i2cBus(), eepAddr, eeSize, Core::I2C_Bus::S100k);
            user_section = new Xseries::LBEepUserSec(*eep, eepAddr);
        }

		//read process will be terminated if the customer
		//tries to read more bytes than will fit into eeprom
		if ((dutBoardReadSetup->Address + dutBoardReadSetup->Count) > user_section->getSize())
		{
			errDetail = "Address + Count is out of eeprom user space( " + std::to_string(user_section->getSize()) + " )";
		}

		unsigned char result[(unsigned int)dutBoardReadSetup->Count];
		user_section->read(hwc, dutBoardReadSetup->Address, result, dutBoardReadSetup->Count);
		for(int i = 0; i < (unsigned int)dutBoardReadSetup->Count; ++i)
			data[i] = (unsigned int)result[i];

        if (eep) {
            delete eep; 
            delete user_section;
        }
        if (!errDetail.empty()) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errDetail.c_str());
            return;
        }
    }

};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Property: SYSTEM_X_PR_FLASH_HEADER (SYSTEM_PR_FLASH_HEADER)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class SYSTEM_X_PR_FLASH_HEADER : public UTL_PROPERTY_STRUCT
{
  public:

    // constructor
    SYSTEM_X_PR_FLASH_HEADER(SYSTEM_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
    {
    }

    // write
    void Write (const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const SYSTEM_FLASH_HEADER_STRUCT& st = (const SYSTEM_FLASH_HEADER_STRUCT&)value;

      //
      StiFlashHeader header;
      ReadEEPromHeader(st.Slot, header, st.Address);   

      // check task
      switch (st.Task)
      {
        case SYSTEM_FLASH_SERIAL_NUMBER_TASK: 
          st.Value = header.GetSerialNumber();
          break;

        case SYSTEM_FLASH_PART_NUMBER_TASK: 
          st.Value = header.GetPartNumber();
          break;

        case SYSTEM_FLASH_BOARD_VERSION_TASK: 
          st.Value = header.GetBoardVersion();
          break;

        case SYSTEM_FLASH_BOARD_REVISION_TASK: 
          st.Value = header.GetBoardRevision();
          break;

        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          return;
      }
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Property: SYSTEM_X_PR_BOARD_TEMP (SYSTEM_PR_BOARD_TEMP)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class SYSTEM_X_PR_BOARD_TEMP : public UTL_PROPERTY_STRUCT
{
  public:

    // constructor
    SYSTEM_X_PR_BOARD_TEMP(SYSTEM_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
    {
    }

    // write
    void Write (const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
      const SYSTEM_BOARD_TEMP_STRUCT& st = (const SYSTEM_BOARD_TEMP_STRUCT&)value;

      // read temperature
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Instrument *inst(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(st.Slot));
      st.Temperature = ((inst != 0) ? inst->getBus().getTemp(hwc) : -1);
    }
};

// ***************************************************************************** 
// Model interface for setting the master clock value

class SYSTEM_X_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    SYSTEM_X_MASTER_CLOCK () : UTL_PROPERTY_FLOAT_S( UTL::SYSTEM_PR_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~SYSTEM_X_MASTER_CLOCK ()
    {}
    void Write (const FloatS &val);
};  
    
void SYSTEM_X_MASTER_CLOCK::Write(const FloatS &val)
{   
    long double clock_freq = UTLTestProgSupport::GetActiveMasterClock();
// This should drive the update of the synthesizer. Presently it is being implemented by the
// MASTER_CLOCK call in the xs_digital driver because it is using the enVision code to implement
// the clock. The enVision code is limited in resolution to 1/64 of a Hz. The hardware is capable
// of 1/524288 ofa Hz resolution but the handler using ev_conf in the xs_digital driver cannot
// handle the resolution because it is stored in a 32 bit integer (needs at least 39 bits for this
// resolution. Once that broken up and fixed so the full resolution is used the SetMasterClock call
// below will need to be updated.
    // fprintf(stdout, "XS - Master Clock Frequency set to %20.10LfHz\n", clock_freq);
}   

// ***************************************************************************** 
// SyncReference Task property; multiple tasks are performed using this property.
//                              The task performed is controlled by the property
//                              struct 'Task' enumerated value.

class SYSTEM_X_PR_SYNC_MODEL_TASK : public UTL_PROPERTY_STRUCT
{
public:
    SYSTEM_X_PR_SYNC_MODEL_TASK() :
        UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_SYNC_MODEL_TASK, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WRITE_ONLY) )
    { }
    void Write(const UTL_GENERIC_STRUCT& value);
    bool Validate(const UTL_GENERIC_STRUCT&) const;
};

bool SYSTEM_X_PR_SYNC_MODEL_TASK::Validate(const UTL_GENERIC_STRUCT& value) const
{
    bool isPass = true;
    UTL_SR_TASK_STRUCT& st = (UTL_SR_TASK_STRUCT&)value;
    if (st.Task == UTL_SR_SYNCREF_EXECPREP)
    {
        // perform X-Series specific validation of the sync table
        int syncRefId = st.ObjId1;

        isPass = SysSyncReference::ValidateSyncTable(syncRefId);
    }
    else if(st.Task == UTL_SR_GET_SRC_LINES)
    {
        isPass = SysSyncReference::ValidateSyncAllocation(st.SyncName, st.Pins, true);
    }
    else if(st.Task == UTL_SR_GET_DEST_LINES)
    {
        isPass = SysSyncReference::ValidateSyncAllocation(st.SyncName, st.Pins, false);
    }
    st.Result = isPass;
    return (isPass);
}

void SYSTEM_X_PR_SYNC_MODEL_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SR_TASK_STRUCT& st = (UTL_SR_TASK_STRUCT&)value;
    st.Result = true;
    int syncRefId = st.ObjId1;
    int loaderId = st.ObjId2;
    SysSyncReferenceMgr *const syncRefMgr(SysSyncReferenceMgr::Instance());
    SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(syncRefId));
    SysSyncReference *const curSyncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1));
    GlobalPatternSyncResolver *const patternSyncResolver(GlobalPatternSyncResolver::Instance());

    try
    {
        switch (st.Task)
        {
  case UTL_SR_SYNCREF_EXECPREP:
            st.Result = syncRef ? syncRef->execPrep(st.ObjId2) : false;
    break;
  case UTL_SR_SYNCREF_EXECUTE:
            // switch to the requested synctable; returns false if syncRef is already active on another section
            st.Result = syncRefMgr->currentSyncReference(syncRefId >= 0 ? syncRefMgr->GetSyncReference(syncRefId) : NULL);
            break;
        case UTL_SR_GET_SRC_LINES:  // -1 means get current one
            st.Result = curSyncRef ? curSyncRef->getSyncLine(st.SyncName, st.Pins, st.Lines, true) : false;
            break;
        case UTL_SR_GET_DEST_LINES:  // -1 means get current one
            st.Result = curSyncRef ? curSyncRef->getSyncLine(st.SyncName, st.Pins, st.Lines, false) : false;
            break;
        case UTL_SR_GET_BKP_LINES:  // -1 means get current one
            st.Result = curSyncRef ? curSyncRef->getBackplaneSyncLine(st.SyncName, st.Line) : false;
            break;
        case UTL_SR_GET_PATTERN_TRIGGER:
            st.Result = curSyncRef ? curSyncRef->getPatternTriggerAndSyncLines(st.HwTypes, st.SlotId, st.SegmentId, st.InstanceId, st.SyncLinesVal, st.SyncRefs) : false;
            break;
        case UTL_SR_GET_GDT_LINES:  // -1 means get current one
            st.Result = curSyncRef ? curSyncRef->getSyncLineForGDT(st.SyncName, st.Pins, st.Crates, st.Lines) : false;
            break;
        case UTL_SR_GET_PAT_TRIG_GDT_LINE:
            st.Result = curSyncRef ? curSyncRef->getSyncLineForPatternTriggerGDT(st.SyncName, st.Crates, st.Lines) : false;
            break;
        case UTL_SR_SUBMIT_THREAD:
            st.Result = patternSyncResolver->SubmitThreadSyncRefs(syncRefId, loaderId);
            break;
        case UTL_SR_UNSUBMIT_THREAD:
            st.Result = patternSyncResolver->UnsubmitThreadSyncRefs(loaderId);
    break;
        case UTL_SR_CHANGE_THREAD:
            st.Result = patternSyncResolver->ChangeNotifySyncRefs(loaderId);
            break;
        case UTL_SR_CONNECT_PAT:
            // check to make sure that the passed in sync ref matches the current sync ref?
            st.Result = curSyncRef ? curSyncRef->ConnectPatternBaseSyncRef(loaderId) : false;
            break;
        case UTL_SR_DISCONNECT_PAT:
            if (curSyncRef)
                curSyncRef->DisconnectPatternBasedSyncRef();
            break;
  case UTL_SR_GLOBAL_RESOLVE:
            st.Result = patternSyncResolver->GlobalResolveSyncRefs();
            break;
        case UTL_SR_LINE_ALLOC_REPORT:
            st.Result = (syncRef) ? syncRef->LineAllocationReport() : false;
            break;
        case UTL_SR_PAT_TRIG_REPORT:
            st.Result = patternSyncResolver->PatternTriggerReport(st.OnStartSubFlowName);
            break;
  case UTL_SR_REPORT_RF_TRIGGGER_PINS:
            st.Result = curSyncRef ? curSyncRef->reportRFTriggerPins(st.SyncName,
                                                                     st.Pins,
                                                                     st.SubstitutePins,
                                                                     st.IsSource,
                                                                     st.ContextID,
                                                                     st.TransactionCount) : false;
            break;
  case UTL_SR_RESOLVE_RF_TRIGGGERS:
            st.Result = curSyncRef ? curSyncRef->resolveRFTriggerPins() : false;
    break;
  case UTL_SR_REPORT_DELETED_RF_SETUP:
            if (curSyncRef)
                curSyncRef->reportDeletedRFSetup(st.ContextID);
            break;
  default:
    UTL_ReportError(UTL_ERR_INTERNAL, 
                    "SYSTEM ERROR: Invalid Sync Reference task number from object interpreters.");
    st.Result = false;
    break;
  }
}
  UTL_COSMOS_HANDLE_EXCEPTIONS(UTL_VOID, NO_SITES,
                                 "Property", this->GetName(), "Task", IntS(st.Task))
}

////////////////////////////////////////////////////////////////////////////////
// PowerSequence support
// The base class does the ramping. This one wraps it in a bus sequence for a
// more deterministic behavior.

class SYSTEMX_MCL_EXECUTIVE : public SYSTEM_MCL_EXECUTIVE
{
public:
  SYSTEMX_MCL_EXECUTIVE (UTL_DRIVER* parent_driver) :
    SYSTEM_MCL_EXECUTIVE(parent_driver) {}

  void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
  {
    // The bus sequence wrap below is commented out because it was decided
    // that it causes extra overhead and we really care about the relationship
    // between the ramping power supplies for which we don't need a bus sequence.

    // The stored state manager SetSequenceRecording method is used here
    // so that the delay manager can know to post bus sequence delays
    // instead of waiting on the workstation.

    // static UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
    // SeqStartRecording (NULL);
    // ssm->SetSequenceRecording (true);

    SYSTEM_MCL_EXECUTIVE::Write (pins, value);

    // ssm->SetSequenceRecording (false);
    // SeqStartHandle(SeqEndRecording());
    // SeqFastWaitFor(SysSequenceTimeout->GetCache());
  }
};

//-------------------------------------------------------------------------------
// Property: SYSTEM_X_PR_DCV_REG_ACCESS (SYSTEM_PR_DCV_REG_ACCESS)
//-------------------------------------------------------------------------------

class SYSTEM_X_PR_DCV_REG_ACCESS : public UTL_PROPERTY_STRUCT
{
public:
	SYSTEM_X_PR_DCV_REG_ACCESS() :  // xtor
		UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_REGISTER_ACCESS,  // generic driver property id
            // 
            // Stored states (SS) are used in conjunction with the data
            // sequencer; we don't need them for low-level register read /
            // write.  Because of the nature of diags using register read /
            // write, we do not want the driver to cache the data; we want to
            // always read from hardware.
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
   {
      // initialize member data here.
   }

	virtual ~SYSTEM_X_PR_DCV_REG_ACCESS() {} ;
	void Write(UTL_GENERIC_STRUCT const &Reg_Access_Struct);
	void Read(UTL_GENERIC_STRUCT &Reg_Access_Struct);
   // Constraints do not apply to raw register r/w.

private:
   // Private class member data and internal-use functions.
};

//-------------------------------------------------------------------------------
// SYSTEM_X_PR_DCV_REG_ACCESS(SYSTEM_PR_DCV_REG_ACCESS)::Read
//-------------------------------------------------------------------------------
void SYSTEM_X_PR_DCV_REG_ACCESS::Read(UTL_GENERIC_STRUCT &Value)
{

   // The read and write property functions are essentially the same:  the
   // difference is in the "action" member of the struct, and branching on
   // action is best handled from within a single function.  So, Read()
   // becomes just a wrapper around Write.
   SYSTEM_X_PR_DCV_REG_ACCESS::Write(Value);

}

//-------------------------------------------------------------------------------
// SYSTEM_X_PR_DCV_REG_ACCESS(SYSTEM_PR_DCV_REG_ACCESS)::Write
//-------------------------------------------------------------------------------
void SYSTEM_X_PR_DCV_REG_ACCESS::Write(UTL_GENERIC_STRUCT const &Value)
{
  SYSTEM_DCV_REGISTER_ACCESS_STRUCT const &v = static_cast<SYSTEM_DCV_REGISTER_ACCESS_STRUCT const &> (Value);
  SYSTEM_DCV_REGISTER_ACCESS_STRUCT &value = const_cast<SYSTEM_DCV_REGISTER_ACCESS_STRUCT &> (v);
  unsigned short data = 0;
  unsigned int numReads = 2;
  int preRead = 0;
  StiSba* pSba = (StiSba*) GetIDriverPointer (TH_SLOT_SSBA);

  switch (value.getAction()) {
  case SYSTEM_DCV_REG_ACCESS_READ:
    // 1.  Use value to identify appropriate resources (slot).
    // 2   Determine the number of times to read based on slot.
    // 2.  Read data from register.
    // 3.  Store data in property struct.

    switch ((unsigned int)value.getSlot()) {
      // sba slot
    case 0: 
      numReads=1;
      break;
      // rf32 slots
    case 228:
    case 229:
    case 230:
    case 231:
      numReads=3;
      break;
      // all other slots
    default:
      numReads=2;
      break;
    }
    for  (unsigned int r=0; r<numReads; ++r)
      pSba->ReadRegister( (unsigned int)value.getSlot(), (unsigned int)value.getRegAddr(), &data, preRead);// (slot, offset, &data, preRead);
    value.setData(data);
    break;

  case SYSTEM_DCV_REG_ACCESS_WRITE:
    // 1.  Use value to identify appropriate resources (slot & segment).
    // 2.  Write data to register.
    pSba->WriteRegister( value.getSlot(), value.getRegAddr(), value.getData() ); // (slot, offset, data);
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown Read/Write action.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    break;
  }
  return;
}

void SYSTEM_X_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
 // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if ( testerType.empty() || (testerType.compare("Xseries") != 0) )
  {
    return; // no tester type found (when no user_config) or not Xseries tester
  }

    if (getenv( "SystemXConnectDebugFlag") != NULL )
        SYSTEM_X_DEBUG_FLAG = 1;
    else if (getenv( "SystemXConnectDebugFlagClear") != NULL )
        SYSTEM_X_DEBUG_FLAG = 0;
        
  UTL_RESOURCE_BOARD_INFO	boardInfo;
  if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    UTL_RESOURCE_DESCRIPTOR *abusResource = new UTL_RESOURCE_DESCRIPTOR("SSBAABUS", 4, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN );
    boardInfo.HardwareType 	= HWTypeSYS_ABUS;
    boardInfo.BoardName	 	= "ssba";
    boardInfo.PartNumber	= "974-0026";
    boardInfo.Revision	 	= "";
    boardInfo.MinVariation	= 0;
    boardInfo.MaxVariation	= 255;
    abusResource->AddHardwareType( HWTypeSYS_ABUS, boardInfo );
    boardInfo.PartNumber	= "974-0021";
    abusResource->AddHardwareType( HWTypeSYS_ABUS, boardInfo );
    boardInfo.PartNumber	= "974-1046";
    abusResource->AddHardwareType( HWTypeSYS_ABUS, boardInfo );
    boardInfo.PartNumber        = "974-1674";
    abusResource->AddHardwareType( HWTypeSYS_ABUS, boardInfo );
    abusResource->SetPrefix( "ABUS" );
    RegisterResource(abusResource);

    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    int ResTypeABUS = mgr->GetResourceType("SSBAABUS");  
    first_abus_instance = mgr->GetFirstResource(ResTypeABUS);

#if 0
// TODO: use proper dmm rsrc desc.
    {
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DESCRIPTOR("DMMURV5", 1, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN, true );
      boardInfo.HardwareType 	= HWTypeSYS_DMMURV5;
      boardInfo.BoardName	 	= "ssba";
      boardInfo.PartNumber	= "974-0026";
      boardInfo.Revision	 	= "";
      boardInfo.MinVariation	= 0;
      boardInfo.MaxVariation	= 255;
      rsrc->AddHardwareType( HWTypeSYS_DMMURV5, boardInfo );
      boardInfo.PartNumber	= "974-0021";
      rsrc->AddHardwareType( HWTypeSYS_DMMURV5, boardInfo );
      boardInfo.PartNumber	= "974-1046";
      rsrc->AddHardwareType( HWTypeSYS_DMMURV5, boardInfo );
      rsrc->SetPrefix( "DMM" );
      RegisterResource(rsrc);
    }
#endif

    UTL_RESOURCE_DESCRIPTOR *ssbaSyncResource = new UTL_RESOURCE_DESCRIPTOR("SSBASYNC", 1, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN );
    boardInfo.HardwareType 	= HWTypeSYS_SSBASYNC;
    boardInfo.BoardName	 	= "ssba";
    boardInfo.PartNumber	= "974-0026";
    boardInfo.Revision	 	= "";
    boardInfo.MinVariation	= 0;
    boardInfo.MaxVariation	= 255;
    ssbaSyncResource->AddHardwareType( HWTypeSYS_SSBASYNC, boardInfo );
    boardInfo.PartNumber	= "974-0021";
    ssbaSyncResource->AddHardwareType( HWTypeSYS_SSBASYNC, boardInfo );
    boardInfo.PartNumber	= "974-1046";
    ssbaSyncResource->AddHardwareType( HWTypeSYS_SSBASYNC, boardInfo );
    boardInfo.PartNumber	= "974-1674";
    ssbaSyncResource->AddHardwareType( HWTypeSYS_SSBASYNC, boardInfo );
    ssbaSyncResource->SetPrefix( "SYNC" );
    RegisterResource(ssbaSyncResource);

    if (Core::Resource("PXISYNC").any()) {
        UTL_RESOURCE_DESCRIPTOR *pxiSyncResource = new UTL_RESOURCE_DESCRIPTOR("PXISYNC", 4, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN );
        boardInfo.HardwareType 	= HWTypeSYS_PXISYNC;
        boardInfo.BoardName	= "mmw";
        boardInfo.PartNumber	= "974-1844";
        boardInfo.Revision	= "";
        boardInfo.MinVariation	= 0;
        boardInfo.MaxVariation	= 255;
        pxiSyncResource->AddHardwareType( HWTypeSYS_PXISYNC, boardInfo );
        pxiSyncResource->SetPrefix( "SYNC" );
        RegisterResource(pxiSyncResource);
    }

    UTL_RESOURCE_DESCRIPTOR *ssbaXioResource = new UTL_RESOURCE_DESCRIPTOR("SSBAIO", 4, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN );
    boardInfo.HardwareType 	= HWTypeSYS_XIO;
    boardInfo.BoardName	 	= "ssba";
    boardInfo.PartNumber	= "974-0026";
    boardInfo.Revision	 	= "";
    boardInfo.MinVariation	= 0;
    boardInfo.MaxVariation	= 255;
    ssbaXioResource->AddHardwareType( HWTypeSYS_XIO, boardInfo );
    boardInfo.PartNumber	= "974-0021";
    ssbaXioResource->AddHardwareType( HWTypeSYS_XIO, boardInfo );
    boardInfo.PartNumber	= "974-1046";
    ssbaXioResource->AddHardwareType( HWTypeSYS_XIO, boardInfo );
    boardInfo.PartNumber	= "974-1674";
    ssbaXioResource->AddHardwareType( HWTypeSYS_XIO, boardInfo );
    ssbaXioResource->SetPrefix( "IO" );
    RegisterResource(ssbaXioResource);

      if (GetResourceManager()->GetResourceType("SYSTEM") != -1)
        // already registered, do special registration
        RegisterResource("SYSTEM");
      else { // not yet registered, do creation and initial registration
      UTL_RESOURCE_DESCRIPTOR *sysPinlessResource = new UTL_RESOURCE_DESCRIPTOR("SYSTEM", 1, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN, true );
      boardInfo.HardwareType 	= HWTypeSYS_PINLESS;
      boardInfo.BoardName	 	= "ssbi";
      boardInfo.PartNumber	= "974-0026";
      boardInfo.Revision	 	= "";
      boardInfo.MinVariation	= 0;
      boardInfo.MaxVariation	= 255;
      sysPinlessResource->AddHardwareType( HWTypeSYS_PINLESS, boardInfo );
      boardInfo.PartNumber	= "974-0021";
      sysPinlessResource->AddHardwareType( HWTypeSYS_PINLESS, boardInfo );
      boardInfo.PartNumber	= "974-1046";
      sysPinlessResource->AddHardwareType( HWTypeSYS_PINLESS, boardInfo );
      boardInfo.PartNumber      = "974-1674";
      sysPinlessResource->AddHardwareType( HWTypeSYS_PINLESS, boardInfo );
        RegisterResource(sysPinlessResource);
      }

      if (GetResourceManager()->GetResourceType("SYSTRIGIN") != -1)
        // already registered, do special registration
        RegisterResource("SYSTRIGIN");
      else { // not yet registered, do creation and initial registration
      UTL_RESOURCE_DESCRIPTOR *triggerResource = new UTL_RESOURCE_DESCRIPTOR("SYSTRIGIN", 8, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN, true );
      boardInfo.HardwareType 	= HWTypeSYSX_TRIGGERIN;
      boardInfo.BoardName	 	= "ssbi";
      boardInfo.PartNumber	= "974-0026";
      boardInfo.Revision	 	= "";
      boardInfo.MinVariation	= 0;
      boardInfo.MaxVariation	= 255;
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGERIN, boardInfo );
      boardInfo.PartNumber	= "974-0021";
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGERIN, boardInfo );
      boardInfo.PartNumber	= "974-1046";
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGERIN, boardInfo );
      boardInfo.PartNumber      = "974-1674";
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGERIN, boardInfo );
        RegisterResource(triggerResource);
      }
      if (GetResourceManager()->GetResourceType("SYSTRIGOUT") != -1)
        // already registered, do special registration
        RegisterResource("SYSTRIGOUT");
      else { // not yet registered, do creation and initial registration
      UTL_RESOURCE_DESCRIPTOR *triggerResource = new UTL_RESOURCE_DESCRIPTOR("SYSTRIGOUT", 8, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN, true );
      boardInfo.HardwareType 	= HWTypeSYSX_TRIGGEROUT;
      boardInfo.BoardName	 	= "ssbi";
      boardInfo.PartNumber	= "974-0026";
      boardInfo.Revision	 	= "";
      boardInfo.MinVariation	= 0;
      boardInfo.MaxVariation	= 255;
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGEROUT, boardInfo );
      boardInfo.PartNumber	= "974-0021";
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGEROUT, boardInfo );
      boardInfo.PartNumber	= "974-1046";
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGEROUT, boardInfo );
      boardInfo.PartNumber      = "974-1674";
      triggerResource->AddHardwareType( HWTypeSYSX_TRIGGEROUT, boardInfo );
      RegisterResource(triggerResource);
    }
  }

  UTLTestProgSupport::SetMasterClock(
	50e6,		// Master clock default is 50MHz
	49e6,		// Master clock minimum is 49MHz (-2%)
	1.0/524288.0);	// synthesizer has resolution of 1/524288 Hz (2 to the 19th power)

  // Enable concurrent test execution on X-Series system
  UTLTestProgSupport::UpdateSystemSupportsConcurrentExec(false);

  // Tell the pattern sim to use FX style loop counters
  UTLTestProgSupport::SetLoopCounterStyle(UTL_PatternGeneratorLoopCounterStyle_B);

  // register all properties
  InitializeDiags();  //Register DCV property

  RegisterProperty(                        new SYSTEM_X_MASTER_CLOCK());
  // ABUS
  //RegisterProperty(new SYSTEM_ABUS_PR_CONNECT_STATE());

  // registering sba sequencer related properties
  RegisterProperty(SysSequenceDelaySetup = new SYSTEM_X_PR_SEQ_DELAY_SETUP());
  RegisterProperty(SysSequenceSetup      = new SYSTEM_X_PR_SEQ_SETUP());
  RegisterProperty(SysSequenceTimeout    = new SYSTEM_X_PR_SEQ_TIMEOUT());
  RegisterProperty(                        new SYSTEM_X_PR_SEQ_WAIT());
  RegisterProperty(                        new SYSTEM_X_PR_SEQ_TRIGGER_SETUP());
  RegisterProperty(                        new SYSTEM_X_PR_SEQ_NAMES()         );
#if 0
  RegisterProperty(                        new SYSTEM_X_PR_SEQ_MEM_SIZE()      );
#endif

  // SyncRef
  RegisterProperty(new SYSTEM_X_PR_SYNC_SETUP());
  RegisterProperty(new SYSTEM_X_PR_SYNC_TRIGGER());
  RegisterProperty(new SYSTEM_X_PR_SYNC_READ_TRIGGER());
  RegisterProperty(new SYSTEM_X_PR_SYNC_CLEAR_TRIGGER());
  RegisterProperty(new SYSTEM_X_PR_SYNC_MODEL_TASK());
  RegisterProperty(SysPRTrigStatusCpuOut    = new SYSTEM_X_PR_TRIGGER_STATUS_CPU(MAX_TRIG_OUT_XS));
  RegisterProperty(SysPRTrigStatusSequence  = new SYSTEM_X_PR_TRIGGER_STATUS_SEQUENCE( MAX_TRIG_OUT_XS));
  RegisterProperty(SysPRTrigSyncRefCpuOut   = new SYSTEM_X_PR_TRIGGER_SYNCREF_CPU(MAX_TRIG_OUT_XS));
  RegisterProperty(SysPRTrigSyncRefSequence = new SYSTEM_X_PR_TRIGGER_SYNCREF_SEQUENCE(MAX_TRIG_OUT_XS));
  SysPRTrigStatusCpuIn  = new SYSTEM_X_PR_TRIGGER_STATUS_CPU(MAX_TRIG_IN_XS);
  SysPRTrigSyncRefCpuIn = new SYSTEM_X_PR_TRIGGER_SYNCREF_CPU(MAX_TRIG_IN_XS);

  // DUT Bus related properties
  RegisterProperty(new SYSTEM_X_PR_BUS_IO_SETUP());
  RegisterProperty(new SYSTEM_X_PR_BUS_READ_DATA());
  RegisterProperty(new SYSTEM_X_PR_BUS_NO_PIN_IO_SETUP());
  RegisterProperty(new SYSTEM_X_PR_BUS_NO_PIN_READ_DATA());

  // DUTBoard/TestHead related properties
  RegisterProperty(                    new SYSTEM_X_PR_HEAD_TYPE());
  RegisterProperty(                    new SYSTEM_X_PR_HEAD_POWER());
  RegisterProperty(                    new SYSTEM_X_PR_DB_PRESENT());
  RegisterProperty(                    new SYSTEM_X_PR_DB_POWER());
  RegisterProperty(                    new SYSTEM_X_PR_DB_IDPROM());
  RegisterProperty(                    new SYSTEM_X_PR_DB_EEPROM_SETUP());
  RegisterProperty(                    new SYSTEM_X_PR_DB_READ_EEPROM());
  RegisterProperty(SysDbPrefix       = new SYSTEM_X_PR_DB_PREFIX());
  RegisterProperty(SysDbPartNumber   = new SYSTEM_X_PR_DB_PART_NUMBER());
  RegisterProperty(SysDbVariation    = new SYSTEM_X_PR_DB_VARIATION());
  RegisterProperty(SysDbRevision     = new SYSTEM_X_PR_DB_REVISION());
  RegisterProperty(SysDbSerialNumber = new SYSTEM_X_PR_DB_SERIAL_NUMBER());
  RegisterProperty(SysDbDate         = new SYSTEM_X_PR_DB_DATE());

  // ABUS
  RegisterProperty(new SYSTEM_X_PR_CONNECT_PIN_SETUP());
  RegisterProperty(new SYSTEM_X_PR_ABUS_CONNECT_QUERY());
  RegisterProperty(new SYSTEM_X_PR_ABUS_CONNECT_SETUP());

	// Power Sequence Levels support:
  RegisterProperty(new SYSTEMX_MCL_EXECUTIVE (this));

  // SystemPropertyManager
  systemPropMan = ::SYSTEMXDriver->GetPropertyManager();

  // register diag properties
  if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG) {
    RegisterProperty(new SYSTEM_X_PR_FLASH_HEADER(SYSTEM_PR_FLASH_HEADER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty(new SYSTEM_X_PR_BOARD_TEMP  (SYSTEM_PR_BOARD_TEMP,   static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty(new SYSTEM_X_PR_DCV_REG_ACCESS());
  }

  // Register GDT instruments for the supported hardware types
  RegisterGDTInstrument(new SYSTEM_X_DUTBUS_IO_GDT_Instrument(SYSTEMXDriver->HWTypeSYS_XIO));

  // initizlize DMM
  if (!(UTL_DRIVER_MANAGER::isSimulator())) {
#if 0
    systemPropMan->WriteProperty(SYSTEM_PR_DMM_INITIALIZE, pins, 0);
#else
    StiMeterMan* meter = (StiMeterMan*) GetIDriverPointer(BOX_METERMAN);
    if (meter) {
      meter->BoxInit(DVM_34401A);
      meter->BoxInit(9);
    }
#endif
  }

  // Register system model properties
  InitializeSystemModels();

  // Get the Property Managers
  viPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
  digitalPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
  dspPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DSP_NAME);
  dmmPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DMM_NAME);

} // SYSTEM_X_DRIVER::Initialize ()

