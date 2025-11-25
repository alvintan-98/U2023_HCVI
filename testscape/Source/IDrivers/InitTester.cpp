#include "IDrivers.h"
#include "InitTester.h"
#include "Sequencer.h"
#include "ISharedMemory.h"
#include "Ddp/DdpPinList.h"
#include "FX1/FxStub.h"

static  StiSba      sba;

static  AwgHR       awghr;
static  DspHR       dsphr;
static  DigHR       dighr;
static  Qtmu        qtmu;
static  StiAwgHsb   awghsb;
static  StiDigHsb   dighsb;
static  StiHcovi    hcovi;
static  StiHvvi     hvvi;
static  StiVi       ovi;
static  StiQfvi     qfvi;

static  StiDpc      dpc;
static  StiDsq      dsq;
static  StiDdp      ddp;
static  StiHvdp     hvdp;                                    

static  StiMeterMan meterMan;

static  StiGpib     gpib;

static  StiTmbdfx   tmbdfx;
static  StiPecfx    pecfx;

#ifndef    WIN32
    // Testscape does not support DCTM, PecHV, etc
static  Dctm        dctm;
static  StiPechv    pechv;
static  StiPechs    pechs;
static  StiPechd    pechd;
static  StiPecUnknown    pecUnknown;
static  StiHsio    hsio;
#else
static  StiPmux     pmux;
#endif /* !WIN32 */

static  LtxFxBase * fx1=NULL;

BOOL g_TesterDetected;

StiInstrumentConfig g_testerConfiguration;
StiInstrumentConfig g_neededConfiguration;
static BOOL g_oemTesterPresent = FALSE;
static BOOL g_dynamicDigitalPresent= FALSE;
static BOOL g_fx1DigitalPresent= FALSE;
static BOOL g_allowFx1Detection = TRUE;
static void PrintInventory();

static BOOL disable_debug_extm_inventory = true;

//This variable should be used as return value of InitializeIDriversStandAlone_Dual function.
//The return value should be analyzed in VATE and the corresponding error message should be appeared.
#ifdef    WIN32
extern  START_X_TESTER_STATUS g_TesterDetectionStatus;
#endif

#define AXIA_ID 0x04F8

void tracef(const char * buf)
{
	TraceInitialization(buf, MESSAGE_TYPE_STEPBUS );
}

static TESTHEAD_SLOT_TYPE XLateDspSlotType (UINT slot, TESTHEAD_SLOT_TYPE slotType)
{
//------------------------------------------------------------------------------
// User the EEProm part number to determine which type of rider boards are on
// the DSP board.
//------------------------------------------------------------------------------
    if (slotType == TH_SLOT_DSP)
    {
        StiFlashHeader eeProm;
        StiIDriver::ReadEEPromHeader(slot, eeProm);
        slotType = StiInstrumentConfig::SlotTypeFromPartNumber(eeProm.GetPartNumber());
        if (slotType == TH_SLOT_EMPTY)
            slotType = TH_SLOT_DSP;
    }
    return slotType;
}

static void ValidateTesterConfigurationAgainstNeededConfiguration ()
{
//------------------------------------------------------------------------------
// Display error message when the tester does not contain all the requested
// boards or boxes.
//------------------------------------------------------------------------------
    if (g_testerConfiguration < g_neededConfiguration)
    {
//        if (! m_debugging)
//            AfxMessageBox (IDS_CHECKCONFIG);
//        TraceInitialization (IDS_CHECKCONFIG);
    }
}

static BOOL PowerSuppliesOk()
{
    BOOL suppliesOk = TRUE;
    //double level;
	int i,j;
	for (j=0 ; j<OEM_CAGES;j++)
		if (sba.IsSba(j*OEM_TESTHEAD_SLOTS+1))
			for (i = 0 ; i < POWER_SUPPLY_SV ; i++)
			{
		        /*level =*/ sba.PowerSupplyLevel(j*OEM_TESTHEAD_SLOTS+1,(POWER_SUPPLY) i); //checking power supplies for all 4 cages
			}
	
	if (StiIDriver::IsPowerFault())
	{
		suppliesOk = FALSE;
	}
    return suppliesOk;
}

static BOOL DutSitePowered()
{
    BOOL dutOk = TRUE;
	
	if (StiIDriver::IsDutSiteOff())
	{
		dutOk = FALSE;
	}
    return dutOk;
}

static BOOL CheckExternalReference()
{
    BOOL ok = TRUE;
	
    if (! StiIDriver::IsExternalReferencePresent())
	{
		ok = FALSE;
	}
    return ok;
}

static BOOL InventoryOptionalSsba (int slot, StiSsbaBoard& board)
{
//------------------------------------------------------------------------------
// Inventory any changes to Ssba optional boards.
//------------------------------------------------------------------------------
    BOOL anyOptionalChanged = FALSE;

    StiFlashHeader eeProm;
    STEPREG ssbiFPGARev = sba.ReadSsbiFpgaRev(slot);
    if (ssbiFPGARev != board.GetSsbiFPGARev())
    {
        anyOptionalChanged = TRUE;
        board.SetSsbiFPGARev(ssbiFPGARev);
    }
    if (ReadHssEEPromHeader(eeProm) == STISTATUS_ERROR)
    {
        TraceInitialization ("Ssbi EEProm read failed.");
        eeProm.Init();
    }
    if (eeProm != board.GetSsbiEEProm())
    {
        anyOptionalChanged = TRUE;
        board.SetSsbiEEProm(eeProm);
    }

    BOOL EXBaseBoardPresent = sba.DetectEXBaseBoard(slot);
    if (EXBaseBoardPresent != board.IsEXBaseBoardPresent())
    {
        anyOptionalChanged = TRUE;
        board.SetEXBaseBoardPresent(EXBaseBoardPresent);
    }
    if (EXBaseBoardPresent)
    {
        StiFlashHeader eeProm;
		if (StiIDriver::ReadEEPromHeader(0, eeProm, 0x07E000) == STISTATUS_ERROR)
        {
            TraceInitialization ("EX Base Board EEProm read failed.");
            eeProm.Init();
        }
        if (eeProm != board.GetEXBaseBoardEEProm())
        {
            anyOptionalChanged = TRUE;
            board.SetEXBaseBoardEEProm(eeProm);
        }
    }
    return anyOptionalChanged;
}

static const char* ModuleTypeOdd[8] =
{
    "Ports 1,9",
    "Ports 3,11",
    "Ports 5,13",
    "Ports 7,15",
    "Source A Mux",
    "Lo Mux",
    "Source B Mux",
    "Spare"
};

static const char* ModuleTypeEven[8] =
{
    "Ports 2,10",
    "Ports 4,12",
    "Ports 6,14",
    "Ports 8,16",
    "Source A Mux",
    "Lo Mux",
    "Source B Mux",
    "Spare"
};

static UINT ModuleMask[8] = {0x0000, 0x0071, 0x0073, 0x0077, 0x007F, 0x0000, 0x0000, 0x0000};

static BOOL InventoryOptionalDsq (int slot, StiDsqBoard& board)
{
//------------------------------------------------------------------------------
// Inventory any changes to DSQ optional (rider) boards.
//------------------------------------------------------------------------------
    BOOL anyOptionalChanged = FALSE;
    BOOL tmuPresent = dsq.DetectTmu(slot);
    if (tmuPresent != board.IsTmuPresent())
    {
        anyOptionalChanged = TRUE;
        board.SetTmuPresent(tmuPresent);
    }
    if (tmuPresent)
    {
        StiFlashHeader eeProm;
        if (dsq.ReadTmuEEPromHeader(slot, eeProm) == STISTATUS_ERROR)
        {
            char message[128];
            sprintf(message, "Tmu EEProm read on slot %d failed.", slot);
            TraceInitialization (message);
            eeProm.Init();
        }
        if (eeProm != board.GetTmuEEProm())
        {
            anyOptionalChanged = TRUE;
            board.SetTmuEEProm(eeProm);
        }
    }
    if (! IsHWEmulating())
    {
        SYS_TYPE sysType = g_testerConfiguration.DetermineSysType(); 
        int requiredDsqSlot = StiInstrumentConfig::GetSysDsqSlot(sysType);
        requiredDsqSlot += BackPlaneSlotForCageSlot(slot);
        if (requiredDsqSlot != slot)
        {
            char message[128];
            sprintf(message, "DSQ board in slot %d.  The %s backplane requires the DSQ board to be in slot %d", 
                    slot, StiInstrumentConfig::GetSysTypeString(sysType), requiredDsqSlot);
            TraceInitialization (message, MESSAGE_TYPE_ERROR);
        }
    }
    return anyOptionalChanged;
}

static BOOL InventoryOptionalQtmuRider (int slot, QtmuBoard& board, UINT rider)
{
//------------------------------------------------------------------------------
// Inventory any changes to DSQ optional (rider) boards.
//------------------------------------------------------------------------------
    BOOL anyOptionalChanged = FALSE;

    BOOL riderPresent = qtmu.DetectRider(slot, rider);
    if (riderPresent != board.IsRiderPresent(rider))
    {
        anyOptionalChanged = TRUE;
        board.SetRiderPresent(rider, riderPresent);
    }
    if (riderPresent)
    {
        UINT riderFPGARev = qtmu.ReadRiderFpgaRev(slot, rider);
        if (riderFPGARev != board.GetRiderFPGARev(rider))
        {
            anyOptionalChanged = TRUE;
            board.SetRiderFPGARev(rider, riderFPGARev);
        }
        StiFlashHeader eeProm;
        if (qtmu.ReadRiderEEPromHeader(slot, eeProm, rider) == STISTATUS_ERROR)
        {
            char message[128];
            sprintf(message, "TMU rider %d EEProm read on slot %d failed.", rider, slot);
            TraceInitialization (message);
            eeProm.Init();
        }
        if (eeProm != board.GetRiderEEProm(rider))
        {
            anyOptionalChanged = TRUE;
            board.SetRiderEEProm(rider, eeProm);
        }
    }
    return anyOptionalChanged;
}

static const char* riderNames [3] = {"FAC", "REFCLK", "TMU"};

static BOOL InventoryOptionalTmbdfxRider (int slot, StiTmbdfxBoard& board, TMBD_RIDER rider)
{
//------------------------------------------------------------------------------
// Inventory any changes to DSQ optional (rider) boards.
//------------------------------------------------------------------------------
    BOOL anyOptionalChanged = FALSE;

    BOOL riderPresent = tmbdfx.DetectRider(slot, rider);
    if (riderPresent != board.IsRiderPresent(rider))
    {
        anyOptionalChanged = TRUE;
        board.SetRiderPresent(rider, riderPresent);
    }
    if (riderPresent)
    {
        UINT riderFPGARev = tmbdfx.ReadRiderFpgaRev(slot, rider);
        if (riderFPGARev != board.GetRiderFPGARev(rider))
        {
            anyOptionalChanged = TRUE;
            board.SetRiderFPGARev(rider, riderFPGARev);
        }
        StiFlashHeader eeProm;
        if (tmbdfx.ReadRiderEEPromHeader(slot, eeProm, rider) == STISTATUS_ERROR)
        {
            char message[128];
            sprintf(message, "%s EEProm read on slot %d failed.", riderNames[rider], slot);
            TraceInitialization (message);
            eeProm.Init();
        }
        if (eeProm != board.GetRiderEEProm(rider))
        {
            anyOptionalChanged = TRUE;
            board.SetRiderEEProm(rider, eeProm);
        }
    }
    return anyOptionalChanged;
}

static BOOL InventoryOptional (StiInstrumentConfig& testerConfiguration)
{
//------------------------------------------------------------------------------
// Inventory any changes to optional (rider) boards.
//------------------------------------------------------------------------------
    int i;   
    BOOL anyOptionalChanged = FALSE;
    TESTHEAD_SLOT_TYPE slotType = TH_SLOT_EMPTY;
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
    {
        slotType = testerConfiguration.GetTHSlotType(i);
		if (slotType == TH_SLOT_SSBA && i == SBASLOT)
		{
            StiSsbaBoard& board = (StiSsbaBoard&) testerConfiguration.GetTHBoard(i);
            anyOptionalChanged |= InventoryOptionalSsba(i, board);
		}
		if (slotType == TH_SLOT_DSQ)
        {
            StiDsqBoard& board = (StiDsqBoard&) testerConfiguration.GetTHBoard(i);
            anyOptionalChanged |= InventoryOptionalDsq(i, board);
        }
		if (slotType == TH_SLOT_TMBDFX)
        {
            StiTmbdfxBoard& board = (StiTmbdfxBoard&) testerConfiguration.GetTHBoard(i);
            anyOptionalChanged |= InventoryOptionalTmbdfxRider (i, board, TMBD_RIDER_FAC);
            anyOptionalChanged |= InventoryOptionalTmbdfxRider (i, board, TMBD_RIDER_REFCLK);
            anyOptionalChanged |= InventoryOptionalTmbdfxRider (i, board, TMBD_RIDER_TMU);
        }
		if (slotType == TH_SLOT_QTMU )
        {
            QtmuBoard& board = (QtmuBoard&) testerConfiguration.GetTHBoard(i);
            anyOptionalChanged |= InventoryOptionalQtmuRider (i, board, 0);
            anyOptionalChanged |= InventoryOptionalQtmuRider (i, board, 1);
        }
    }
    return anyOptionalChanged;
}

BOOL InventoryTesterConfiguration ()
{
//------------------------------------------------------------------------------
// Read and translate the board/box IDs from the test head.
// Read all of the Flash and EEProm headers.
// Compare with tester configuration file.
// Funny business:  There is a direct translation between boardId and board type.
// Except for RF.  RF and the SBB board share the same Board Id, yet have different
// types.
// Except for DSP.  DSP, DIG, and AWG share the same Board Id, yet have different
// types.
// Other funny business:  If any DPC board has moved, then invalidate DSQ calibration.
//------------------------------------------------------------------------------
    StiInstrumentConfig& testerConfiguration = g_testerConfiguration;
    UINT diagFlags = GetDiagnosticFlags();
    ::SetDiagnosticFlags(INITIAL_DIAGS);
    BOOL testerConfigChanged = FALSE;
    STEPREG boardId;
    UINT firstDsqBoard = 0;
    BOOL anyDpcChanged = FALSE;
    char message[1024];
	int i;

    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
    {
		bool is_axia = false;

		//sboyajya: slotType must be initialized for each slot to prevent crash.
		TESTHEAD_SLOT_TYPE slotType = TH_SLOT_EMPTY;

        if ((i % OEM_TESTHEAD_SLOTS) < ACTUAL_TESTHEAD_SLOTS)
        {
			StiFlashHeader eeProm;
            boardId = StiIDriver::GetTestHeadBoardId(i);
			if (AXIA_ID == boardId)
				is_axia = true;
			boardId = StiInstrumentConfig::ValidateBoardId(boardId);
			slotType = StiInstrumentConfig::BoardIdToType (boardId);

#if 0
			sprintf ( message, " Board id %8d : slotType %4d\n", boardId, slotType );
			TraceInitialization (message);
#endif


            if (testerConfiguration.GetTHSlotType(i) != TH_SLOT_EMPTY)
                eeProm = testerConfiguration.GetTHBoard(i).ModEEProm();
            slotType = XLateDspSlotType (i, slotType);

            if (slotType == TH_SLOT_PECFX || slotType == TH_SLOT_TMBDFX || slotType == TH_SLOT_PECHV ||
                slotType == TH_SLOT_PECHS || slotType == TH_SLOT_PECHD ||  slotType == TH_SLOT_HSIO ||
                slotType == TH_SLOT_PECUNKNOWN)
               g_fx1DigitalPresent= TRUE;

	    if (slotType == TH_SLOT_TMBDFX)						
	    {	
		    //pt - this is the only way to be sure REFCLK bus is enabled during inventory
		   tmbdfx.BoardReset(i);
		   tmbdfx.BoardInit(i);
		}
				
			if (slotType == TH_SLOT_DSQ)
                if (firstDsqBoard == 0)
                    firstDsqBoard = i;
			if (testerConfiguration.BoardHasBeenRestored(i, slotType))
			    testerConfigChanged = TRUE;
            if (boardId != testerConfiguration.GetTHBoardBoardId(i) ||
				slotType != testerConfiguration.GetTHSlotType(i))
            {   // Board ID changed for this slot.
#ifdef WIN32
                testerConfigChanged = TRUE;
                if (slotType == TH_SLOT_DPC || testerConfiguration.GetTHSlotType(i) == TH_SLOT_DPC)
                    anyDpcChanged = TRUE;
                if (slotType == TH_SLOT_DPC2 || testerConfiguration.GetTHSlotType(i) == TH_SLOT_DPC2)
                    anyDpcChanged = TRUE;
#endif
                testerConfiguration.MakeTHBoard(i, slotType);
                testerConfiguration.SetTHBoardBoardId(i, boardId);
				//  In UNIX land testerConfiguration will always start as empty, so we want to load board calibration at this point
#ifndef WIN32
				CArchive ar; 
				ar.SetStoring(FALSE);
				testerConfiguration.SerializeTHBoard(i, ar);
				if (boardId != testerConfiguration.GetTHBoardBoardId(i) ||
					slotType != testerConfiguration.GetTHSlotType(i)) // Lets repeat this check for the case of the possible read failure
				{
	                testerConfiguration.MakeTHBoard(i, slotType);
		            testerConfiguration.SetTHBoardBoardId(i, boardId);	
				}
#endif
            }
            if (slotType != TH_SLOT_EMPTY)
            {
                StiIDriver* iDriver = (StiIDriver*) GetIDriverPointer(slotType);
                STEPREG fpgaRev = 0;
                bool skipEEProm(false);
                if (iDriver)
                    fpgaRev = iDriver->ReadInterfaceFpgaRev(i);
                if (fpgaRev != testerConfiguration.GetTHBoard(i).GetInterfaceFPGARev())
                {
                    testerConfigChanged = TRUE;
                    testerConfiguration.GetTHBoard(i).SetInterfaceFPGARev(fpgaRev);
                }
                if ((i == 225) && (slotType == TH_SLOT_SBC))// SBC, doesn't exist on StepBus3
                {
                    
                    StiTestHeadBoard &thBoard(testerConfiguration.GetTHBoard(1));
                    const char *partNumber = thBoard.GetEEProm().GetPartNumber();
                    if (strncmp(partNumber, "974-1674", 8) == 0) // don't bother with eeProm
                    {
                        skipEEProm = true;
                    }
                }
                if (!skipEEProm && (StiIDriver::ReadEEPromHeader(i, eeProm) == STISTATUS_ERROR))
                {
                    sprintf (message, "EEProm read on slot %d failed.", i);
                    TraceInitialization (message);
                    eeProm.Init();
                }
                if (!skipEEProm && (eeProm != testerConfiguration.GetTHBoard(i).GetEEProm()))
                {   // Board EEProm changed for this slot, but board ID is the same.
                    testerConfigChanged = TRUE;
					// Here is where we have do deal with moving boards and their calibrations.
					// For now, just clear calibration.
                    StiTestHeadBoard& board = testerConfiguration.GetTHBoard(i);
                    board.SetChecked   (CCV_NOT_RUN);
                    board.SetCalibrated(CCV_NOT_RUN);
                    board.SetVerified  (CCV_NOT_RUN);
                    board.SetEEProm    (eeProm);
                    if (slotType == TH_SLOT_DPC)
                        anyDpcChanged = TRUE;
                    if (slotType == TH_SLOT_DPC2)
                        anyDpcChanged = TRUE;
                }
				if ((i % OEM_TESTHEAD_SLOTS) == SBBSLOT)
				{	// Check back known plane.
					if (testerConfiguration.DetermineSysType() == SYS_UNKNOWN)
					{
		                sprintf (message, "Back plane EEProm part number %s does not match any known system type.", 
			                     eeProm.GetPartNumber());
				        TraceInitialization (message);
					}
				}
                else if (!skipEEProm && (strcmp(eeProm.GetPartNumber(), StiInstrumentConfig::GetBoardPartString(slotType)) != 0))
				{

					//	check for Kevin's special port expander
					if ( 230 == i )
					{
                		if (strcmp(eeProm.GetPartNumber(), StiInstrumentConfig::GetBoardPartString(TH_SLOT_RFEXP)) == 0)
						{
							break;
						}
					}

					int count;
					count=StiInstrumentConfig::BoardHasAltPartNumber(slotType);
					while (count && strcmp(eeProm.GetPartNumber(), StiInstrumentConfig::GetBoardAltPartString(slotType, count)))
						count--;

                    if (count==0)
                    {	// Check for known boards.
		        if (slotType == TH_SLOT_PECUNKNOWN ) {
			    sprintf (message, "EEProm part number %s on slot %d does not Support for this release.", 
                                 eeProm.GetPartNumber(), i);
			} 
			else {
                        sprintf (message, "EEProm part number %s on slot %d does not match board type %s.", 
                                 eeProm.GetPartNumber(), i, StiInstrumentConfig::GetBoardPartString(slotType));
			}
                        if (StiInstrumentConfig::BoardHasAltPartNumber(slotType))
                        {
							count=StiInstrumentConfig::BoardHasAltPartNumber(slotType);
							while (count)
							{
								strcat (message, " or ");
								strcat (message, StiInstrumentConfig::GetBoardAltPartString(slotType,count--));
							}
                        }
                        TraceInitialization (message);
                    }
				}
            }
        }

		//Sets the type, maintenance status, serial number and restored state
		//of the detected boards.The X_GetDetectedBoardType(), X_GetDetectedBoardMaintInfo(),
		//X_GetDetectedBoardRestoredState() functions provides the access to this informations in the VATE.
		testerConfiguration.SetDetectedSlotType(i, is_axia ? TH_SLOT_AXIA: slotType);
		
		StiTestHeadBoard& board = testerConfiguration.GetTHBoard(i); 
		if(slotType == TH_SLOT_EMPTY)
		{
			testerConfiguration.SetDetectedSlotMaintInfo(i, CCV_NOT_RUN,CCV_NOT_RUN, CCV_NOT_RUN);
			testerConfiguration.SetSlotSerialNumber(i, "00000000");
		}
		else
		{
			testerConfiguration.SetDetectedSlotMaintInfo(i, board.GetChecked(), board.GetCalibrated(), board.GetVerified());
			testerConfiguration.SetSlotSerialNumber(i, board.GetEEProm().GetSerialNumber());
		}

		testerConfiguration.SetDetectedSlotRestoredState(i, testerConfiguration.BoardHasBeenRestored(i, slotType));
		//
	}
	if (firstDsqBoard)
		g_dynamicDigitalPresent=TRUE;
	else
		g_dynamicDigitalPresent=FALSE;

    if (anyDpcChanged && firstDsqBoard)
    {
		// Invalidate the calibration whenever a DPC board has been touched.
        testerConfigChanged = TRUE;
        StiTestHeadBoard& board = testerConfiguration.GetTHBoard(firstDsqBoard);
        board.SetChecked   (CCV_NOT_RUN);
        board.SetCalibrated(CCV_NOT_RUN);
        board.SetVerified  (CCV_NOT_RUN);

		//Invalidate the maintenance status of DSQ board.The X_GetDetectedBoardMaintInfo() function
		//provides the access to this information in the VATE.
		testerConfiguration.SetDetectedSlotMaintInfo(firstDsqBoard, CCV_NOT_RUN,CCV_NOT_RUN, CCV_NOT_RUN);
    }

    for (i = 0 ; i < TESTHEAD_BOX ; i++)
    {
		StiFlashHeader flash;
		StiBox *pBox = 0;

        if (StiIDriver::ReadBoxFlashHeader (i, flash) == STISTATUS_OK)
		{
            BOX_TYPE boxType = StiInstrumentConfig::BoxTypeFromFlash (flash);
            if (testerConfiguration.GetBoxType(i) == BOX_EMPTY)
            {
                testerConfigChanged = TRUE;
                testerConfiguration.MakeBox(i, boxType);
                testerConfiguration.GetBox(i).SetFlash(flash);
            }
            else if (flash != testerConfiguration.GetBox(i).GetFlash() ||
				boxType != testerConfiguration.GetBoxType(i))
            {
                testerConfigChanged = TRUE;
                testerConfiguration.MakeBox(i, boxType);
                testerConfiguration.GetBox(i).SetFlash(flash);
            }
		}
        else if (StiIDriver::FlashIdPresent(i))
		{
            testerConfigChanged = TRUE;
			testerConfiguration.MakeBox(i, BOX_UNKNOWN);
        }
		else
		{
			if (testerConfiguration.GetBoxType(i) != BOX_EMPTY)
            {
                testerConfigChanged = TRUE;
                testerConfiguration.MakeBox(i, BOX_EMPTY);
            }
		}
    }
    testerConfiguration.MakeBox(TESTHEAD_BOX, BOX_TESTHEAD);
    testerConfiguration.SetSysType (testerConfiguration.DetermineSysType());   
    
    testerConfigChanged |= InventoryOptional(testerConfiguration);
    ::SetDiagnosticFlags(diagFlags);
    return testerConfigChanged;
}

BOOL InitializeStepBus (BOOL configure, const char* userFpgaFileName)
{
    BOOL testerPresent = FALSE;
    StiTesterIO &bigBus = StiTesterIO::GetTesterIO(); // TesterBus system config determines bus type. Get evaluated state.
    testerPresent = bigBus.OemTesterPresent ();
    if (bigBus.GetStepBusType() == STEPBUS_2) {
        if 	(testerPresent) {
            StiFlashHeader eeProm;
            ReadHssEEPromHeader(eeProm);
            const char *partNumber = eeProm.GetPartNumber();
            if (strncmp(partNumber, "974-1674", 8) == 0)
                TraceInitialization ("Tester found on StepBus3", MESSAGE_TYPE_INFO);
            else
                TraceInitialization ("Tester found on StepBus2", MESSAGE_TYPE_INFO);
        }
        else
            TraceInitialization ("Tester assumed to be on StepBus2", MESSAGE_TYPE_INFO);
    }
    else if (bigBus.GetStepBusType() == STEPBUS_1) {
        if 	(testerPresent)
            TraceInitialization ("Tester found on StepBus1", MESSAGE_TYPE_INFO);
        else
            TraceInitialization ("Tester assumed to be on StepBus1", MESSAGE_TYPE_INFO);
    }
    else {
        if 	(testerPresent)
            TraceInitialization ("Tester found on *unknown* StepBus", MESSAGE_TYPE_INFO);
        else
            TraceInitialization ("Simulation on unknown bus", MESSAGE_TYPE_INFO);
    }
    return testerPresent;
}

C_DRIVER_API IDRIVERS_API void InitializeFx()
{
	char buff[1024];
	fx1=LoadFxDriver(g_fx1DigitalPresent);
	if (fx1->IsLtxFx()==1)
	{
		TraceInitialization ("FX1 Load success.");
        StiTesterIO::GetTesterIO().EnableHugeBus(); //enable huge box in ssba
		fx1->SetTraceFunc(tracef);
		fx1->SetSimulation(!StiIDriver::OemTesterPresent());
		fx1->Init(); // creating hssbox here. should be done only once.
		tmbdfx.AllBoardReset();
		pecfx.AllBoardReset();

#ifndef    WIN32
		// Testscape does not support PecHV, etc
		pechv.AllBoardReset();		
		pechs.AllBoardReset();
		pechd.AllBoardReset();		
		pecUnknown.AllBoardReset();		
                hsio.AllBoardReset();
#endif /* !WIN32 */

		pecfx.Wait(0.5);
	}
	else
	{
		if (fx1->IsLtxFx()!=0)
		{
			sprintf(buff,"FX1 Load failure: %s.",GetFxLoadErrorMessage(fx1->IsLtxFx()));
			TraceInitialization (buff);
		}
	}
}

void CheckForDigitalPresence(StiInstrumentConfig& testerConfiguration)
{
	//lets check desired config to detect digital subsystem
	//to make it work under emulator	
	// there is no good way to do it now =((
	//g_dynamicDigitalPresent=FALSE;
	//g_fx1DigitalPresent=FALSE;
	if (g_dynamicDigitalPresent==FALSE)
	{
        int i;   
		for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		{
			if (testerConfiguration.GetTHSlotType(i)==TH_SLOT_DSQ)
				g_dynamicDigitalPresent=TRUE;
		}
	}
	if (g_fx1DigitalPresent==FALSE && g_allowFx1Detection == TRUE)
	{
        int i;   
		for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		{
			if (testerConfiguration.GetTHSlotType(i)==TH_SLOT_PECFX ||
                            testerConfiguration.GetTHSlotType(i)==TH_SLOT_PECHV ||
                            testerConfiguration.GetTHSlotType(i)==TH_SLOT_PECHS ||
                            testerConfiguration.GetTHSlotType(i)==TH_SLOT_PECHD ||
                            testerConfiguration.GetTHSlotType(i)==TH_SLOT_PECUNKNOWN ||
                            testerConfiguration.GetTHSlotType(i)==TH_SLOT_TMBDFX ||
                            testerConfiguration.GetTHSlotType(i)==TH_SLOT_HSIO)
                           g_fx1DigitalPresent=TRUE;
		}
	}
	if (!fx1)
		InitializeFx(); // Load FX1 driver
	else
           if (g_fx1DigitalPresent && (fx1->IsLtxFx()!=1))
		{
				//If presence of FX digital was detected but stub was loaded instead of real driver, reload the driver
				delete fx1;
				InitializeFx(); // Load FX1 driver
		}

}

void InitializeAllDtts (StiInstrumentConfig *config)
{	// These devices have a long and variable settling time.
  StiInstrumentConfig &testerConfiguration((config) ? *config : g_testerConfiguration);
    int i;   
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{

		TESTHEAD_SLOT_TYPE slotType = testerConfiguration.GetTHSlotType(i);
        if (testerConfiguration.BoardHasDtt(slotType, 1))
            StiIDriver::InitDtt(i);
        if (testerConfiguration.BoardHasDtt(slotType, 2))
            StiIDriver::InitDtt(i,2);
        if (testerConfiguration.BoardHasDtt(slotType, 3))
            StiIDriver::InitDtt(i,3);
        if (slotType == TH_SLOT_TMBDFX)
        {
            if (tmbdfx.IsFacPresent(i))
                tmbdfx.InitRiderDtt(i, TMBD_RIDER_FAC);
            if (tmbdfx.IsRefClkPresent(i))
                tmbdfx.InitRiderDtt(i, TMBD_RIDER_REFCLK);
            if (tmbdfx.IsTmuPresent(i))
                tmbdfx.InitRiderDtt(i, TMBD_RIDER_TMU);
        }
        if (slotType == TH_SLOT_QTMU )
        {
            if (qtmu.IsRiderPresent(i, 0))
                qtmu.InitRiderDtt(i, 0);
            if (qtmu.IsRiderPresent(i, 1))
                qtmu.InitRiderDtt(i, 1);
        }
	}
}

static void InitializeAndInventory ()
{
//------------------------------------------------------------------------------
// Initialize SBA enough to talk to back plane.
// Read board Ids, EEProms, Flash, and initialize thermomiters.
// Note: The Thermometers do not work for about a second after initialization,
//		 which is why they are initialized so early in the process.
//------------------------------------------------------------------------------
    BOOL configureHss = TRUE;
#ifdef WIN32
    configureHss = FALSE;
#endif
    g_TesterDetected  = InitializeStepBus (configureHss);

//g_TesterDetectionStatus should be used as return value of InitializeIDriversStandAlone_Dual function.
//The return value should be analyzed in VATE and the corresponding error message should be appeared.
#ifdef WIN32
	if(!g_TesterDetected && (g_TesterDetectionStatus == X_TESTER_NO_ERROR))
		g_TesterDetectionStatus = X_TESTER_NOT_PRESENT;
#endif

    sba.SystemInit();

	StiIDriver::CheckSequencerMemSize();

	// need to initialize GPIB before bus activity in InventoryTesterConfiguration()
    if (StiIDriver::OemTesterPresent ())
	{
		gpib.BoxInit(0);
		gpib.BoxInit(0); //Temp for Linux
		BOOL testerConfigChanged = InventoryTesterConfiguration ();
		InitializeAllDtts();
        if (sba.PowerUpFailed())
        {
            TraceInitialization ("Power Up Failure, tester must be power cycled.");
        }
        if (testerConfigChanged)
		{
			SaveTesterConfig(g_testerConfiguration); //!!!
		}
	}
	else
		CheckForDigitalPresence(g_neededConfiguration);
}


BOOL InitializeConfiguration() 
{
//------------------------------------------------------------------------------
// Basic Object Initialization called at start up.
// Initialize SBA enough to talk to back plane.
// Read board Ids, EEProms, Flash, and initialize thermomiters.
//------------------------------------------------------------------------------

//This should go to Win only function
// Move to ReadTesterConfigFile?
/*
    CheckAndFixDirectory (m_registry.GetTesterConfigPath());
    CheckAndFixDirectory (m_registry.GetCalPath());
    CheckAndFixDirectory (m_registry.GetDLogPath());
    CheckAndFixDirectory (m_registry.GetTempPath());
*/
// pt - this is done to guarantee that the tester configuration is cleared and reloaded on every program load
    StiInstrumentConfig noConfig;
    g_testerConfiguration = noConfig;

#ifdef WIN32
// pt - Envision should inventory the tester to determine what cal files to read
    ReadTesterConfigFile  (g_testerConfiguration); //should be system-dependent function
#endif 
    ReadUserConfigFile    (g_neededConfiguration);
    InitializeAndInventory();
    if (StiIDriver::OemTesterPresent ())
	{
		g_oemTesterPresent = TRUE;
        ValidateTesterConfigurationAgainstNeededConfiguration ();
        BOOL powerOk = PowerSuppliesOk();
	    BOOL dutSitePowered = DutSitePowered ();
        CheckExternalReference();
		PrintInventory();
        return true;
	}
	else
	{
#if 0
		//	SPR 127303 
		//
		//	no reason for this message - just adds confusion when using a Diamond tester for real
		//
        if(!disable_debug_extm_inventory )
		    {TraceInitialization("No actual hardware found", MESSAGE_TYPE_INFO );} 
#endif
    	return false;
	}
    return true;

}

void ConnectConfiguration() 
{
//------------------------------------------------------------------------------
// Basic Object Initialization called at start up.
// Initialize SBA enough to talk to back plane.
// Read board Ids, EEProms, Flash, and initialize thermomiters.
//------------------------------------------------------------------------------

//This should go to Win only function
// Move to ReadTesterConfigFile?
/*
    CheckAndFixDirectory (m_registry.GetTesterConfigPath());
    CheckAndFixDirectory (m_registry.GetCalPath());
    CheckAndFixDirectory (m_registry.GetDLogPath());
    CheckAndFixDirectory (m_registry.GetTempPath());
*/

    ReadTesterConfigFile  (g_testerConfiguration); //should be system-dependent function
    ReadUserConfigFile    (g_neededConfiguration);

	g_allowFx1Detection = FALSE;

    InitializeStepBus (FALSE);

    if (StiIDriver::OemTesterPresent ())
	{
		g_oemTesterPresent = TRUE;
        ValidateTesterConfigurationAgainstNeededConfiguration ();
        CheckExternalReference();
		//PrintInventory();
	}
	else
	{
		g_dynamicDigitalPresent=TRUE; //to make it work under emulator
#if 0
		//	SPR 127303 
		//
		//	no reason for this message - just adds confusion when using a Diamond tester for real
		//
        if(!disable_debug_extm_inventory )
            {TraceInitialization("No actual hardware found", MESSAGE_TYPE_INFO );}	
#endif
	}
}


void InitializeIDrivers (StiInstrumentConfig& testerConfiguration)
{
	CheckForDigitalPresence(testerConfiguration);
    StiIDriver::SetInstrumentConfig (&testerConfiguration);
	if (g_dynamicDigitalPresent)
	{
		dsq.SetupBoards();
		dpc.SetupBoards();
		ddp.InitCages();
		VPinMap::InitDefaultMapping();
		ddp.InitFromSharedMemory(); // to connect pattern list to shared memory
	}
	if (g_fx1DigitalPresent)
	{
		//fx1->SetTraceFunc(tracef);
		//fx1->SetSimulation(!StiIDriver::OemTesterPresent());
		pecfx.SetupBoards();

#ifndef    WIN32
		// Testscape does not support PecHV, etc
		pechv.SetupBoards();		
		pechs.SetupBoards();
		pechd.SetupBoards();				
		pecUnknown.SetupBoards();				
                hsio.SetupBoards();
#endif /* !WIN32 */

	}
}

// read data from shared memory into internal IDriver structures
void InitIDriversFromSharedMemory()
{
	ddp.InitFromSharedMemory();
}

void ConnectIDriversStandAlone(void)
{
	SetupRegistry();
    ConnectConfiguration();
    ConnectToTestProgram();
}


#ifdef    WIN32
//Main process should be able to initialize tester in online mode or offline mode.
//Secondary process should be able to connect to tester without changing HW status and
//with predefinly known mode  - online or offline.
//No registry information should be used.
void ConnectIDriversStandAlone_Dual(BOOL bOffLine)
{
	SetupTesterConfigFile(bOffLine);

    ConnectConfiguration();
    ConnectToTestProgram();
}

BOOL GetDetectedBoardType(int slot, int& type)
{
	return g_testerConfiguration.GetDetectedSlotType(slot, type);
}

BOOL GetDetectedBoardMaintInfo(int slot, CCV_STATE& slotCheckState, CCV_STATE& slotCalibrateState, CCV_STATE& slotVerifyState)
{
	return g_testerConfiguration.GetDetectedSlotMaintInfo(slot, slotCheckState, slotCalibrateState, slotVerifyState);
}

BOOL GetDetectedBoardRestoredState(int slot, BOOL& slotRestoredState)
{
	return g_testerConfiguration.GetDetectedSlotRestoredState(slot, slotRestoredState);
}

BOOL GetBoardSerialNumber (int slot, char* slotSerialNumber)
{
	return g_testerConfiguration.GetSlotSerialNumber(slot, slotSerialNumber);
}

//sboyajya: This function should be used in VATE to get the part number of test head board adapter. 
BOOL GetTestHeadPartNumber (char* testHeadPartNumber)
{
	if(!testHeadPartNumber)
		return FALSE;

	StiFlashHeader eeprom;
	if (StiIDriver::ReadEEPromHeader(0, eeprom, INV_EEPROM_DUT_MAIN + 0)==STISTATUS_OK)
	{
		strncpy(testHeadPartNumber, eeprom.GetPartNumber(), STRINGSIZE);
		testHeadPartNumber[STRINGSIZE] = '\0';

		return TRUE;
	}

	return FALSE;
}

#endif /* WIN32 */




void InitializeInstrumentBoards()
{
    sba.AllBoardInit    ();

	if (g_dynamicDigitalPresent)
	{
			dsq.AllBoardInit    ();   // make sure that the DD sequencer is initialized before pin cards
			dpc.AllBoardInit    ();  
		if (dsq_count > 0) 			
			ddp.BoardInit       (0);
	}

	if (g_fx1DigitalPresent)
	{
		pecfx.AllBoardInit();

#ifndef    WIN32
		// Testscape does not support PecHV, etc
		pechv.AllBoardInit();		
		pechs.AllBoardInit();
		pechd.AllBoardInit();				
		pecUnknown.AllBoardInit();				
                hsio.AllBoardInit();
#endif /* !WIN32 */

		tmbdfx.AllBoardInit();
		//fx1->Init(); - creating hssbox here. should be done only once.
	}

	hvdp.AllBoardInit   ();

    hcovi.AllBoardInit  ();
    hvvi.AllBoardInit   ();
    ovi.AllBoardInit    ();
	qfvi.AllBoardInit   ();

    dighsb.AllBoardInit ();
	awghsb.AllBoardInit	();

	dsphr.AllBoardInit  ();
	awghr.AllBoardInit  ();
	dighr.AllBoardInit  ();

    qtmu.AllBoardInit   ();
#ifndef    WIN32
    dctm.AllBoardInit   ();
#endif /* !WIN32 */

#ifdef    WIN32
/*
04/07/2010 - sboyajya: Only 1 PMUX board should be installed on ASLX tester, in the slot PMUXSLOT = 196.
					   To avoid the unnecessary checking of OEM_TOTAL_SLOTS slots in AllBoardInit() function, 
					   the BoardInit(...) function of Pmax is called.
*/ 
    pmux.BoardInit   (PMUXSLOT);
#endif /* WIN32 */
}

void LoadIDriversInTestProgram (BOARDDRIVERLOAD loadBoardDriver, BOXDRIVERLOAD loadBoxDriver)
{
    if (loadBoxDriver)
    {
        (*loadBoxDriver)   (0, BOX_METERMAN,      &meterMan);
        (*loadBoxDriver)   (0, BOX_GPIB,          &gpib    );
    }

    if (loadBoardDriver)
    {
        (*loadBoardDriver) (0, TH_SLOT_SBA,       &sba);

        (*loadBoardDriver) (0, TH_SLOT_SSBA,      &sba );

        (*loadBoardDriver) (0, TH_SLOT_HVVI,      &hvvi);
        (*loadBoardDriver) (0, TH_SLOT_HCOVI,     &hcovi);
        (*loadBoardDriver) (0, TH_SLOT_OVI,       &ovi );
        (*loadBoardDriver) (0, TH_SLOT_QFVI,      &qfvi);
        (*loadBoardDriver) (0, TH_SLOT_VI16,      &ovi );
        (*loadBoardDriver) (0, TH_SLOT_VI16B,     &ovi );

		(*loadBoardDriver) (0, TH_SLOT_DSPHR,     &dsphr);
		(*loadBoardDriver) (0, TH_SLOT_DIGHR,     &dighr);
		(*loadBoardDriver) (0, TH_SLOT_AWGHR,     &awghr);
        (*loadBoardDriver) (0, TH_SLOT_DIGHSB,    &dighsb);
		(*loadBoardDriver) (0, TH_SLOT_AWGHSB,    &awghsb);

		(*loadBoardDriver) (0, TH_SLOT_DSQ,       &dsq );
		(*loadBoardDriver) (0, TH_SLOT_DPC,       &dpc );
		(*loadBoardDriver) (0, TH_SLOT_DPC2,      &dpc );
		(*loadBoardDriver) (0, TH_SLOT_HVDP,      &hvdp);
		(*loadBoardDriver) (0, TH_SLOT_DDP,       &ddp );
        
		(*loadBoardDriver) (0, TH_SLOT_QTMU,      &qtmu );

#ifndef    WIN32
	    // Testscape does not support DCTM
    (*loadBoardDriver) (0, TH_SLOT_DCTM,      &dctm );
#endif /* !WIN32 */
        		
		(*loadBoardDriver) (0, TH_SLOT_PECFX,     &pecfx );

#ifndef    WIN32
	    // Testscape does not support PecHV, etc
		(*loadBoardDriver) (0, TH_SLOT_PECHV,     &pechv );
		(*loadBoardDriver) (0, TH_SLOT_PECHS,     &pechs );
		(*loadBoardDriver) (0, TH_SLOT_PECHD,     &pechd );
		(*loadBoardDriver) (0, TH_SLOT_HSIO,      &hsio );
#endif /* !WIN32 */

		(*loadBoardDriver) (0, TH_SLOT_TMBDFX,    &tmbdfx );
		(*loadBoardDriver) (0, TH_SLOT_LTXFX,     fx1 );
    }
}

BOOL LoadAndInitializeTestProgram()
{
//------------------------------------------------------------------------------
// Program and hardware initialization. Called the first time a test program
// executed following a program load.  Initializes all test head boards.
//------------------------------------------------------------------------------
    StiInstrumentConfig* testerConfiguration = &g_neededConfiguration;
    if (g_oemTesterPresent=StiIDriver::OemTesterPresent())
        testerConfiguration = &g_testerConfiguration;

    StiIDriver::SetInstrumentConfig (testerConfiguration);

	SetupHardwareStatus(*testerConfiguration);
    BOOL emulating = ! g_oemTesterPresent;
    StiIDriver::SetEmulating(emulating);
    InitializeIDrivers        (*testerConfiguration);   // Sets up board pointers.
    InitializeInstrumentBoards();                       // Hardware Initialization, potentially long execution.
	if (fx1)
		fx1->InitShadow();
	VPinMap::MapDefault();

    return TRUE;
}

BOOL ConnectToTestProgram()
{
//------------------------------------------------------------------------------
// Program and hardware initialization. Called the first time a test program
// executed following a program load.  Initializes all test head boards.
//------------------------------------------------------------------------------

	StiInstrumentConfig* testerConfiguration;
    //testerConfiguration = &g_neededConfiguration;
    //if (g_oemTesterPresent=StiIDriver::OemTesterPresent())
        testerConfiguration = &g_testerConfiguration;

    StiIDriver::SetInstrumentConfig (testerConfiguration);

	ConnectHardwareStatus(*testerConfiguration);
    BOOL emulating = ! g_oemTesterPresent;
    StiIDriver::SetEmulating(emulating);
    InitializeIDrivers        (*testerConfiguration);   // Sets up board pointers.
	InitIDriversFromSharedMemory();  // reads data from shared memory into internal IDrivers structures
	if (fx1)
		fx1->ConnectShadow();

    return TRUE;
}

StiInstrumentConfig* GetIDriverTesterConfig()
{
    return &g_testerConfiguration;
}


void* GetIDriverPointer(BOX_TYPE boardType)
{
    void* board = NULL;
    switch (boardType)
    {
    case BOX_METERMAN:
        board = &meterMan;
        break;
	case BOX_GPIB:
		board = &gpib;
		break;
    }
    return board;
}


void* GetIDriverPointer(TESTHEAD_SLOT_TYPE boardType)
{
    void* board = NULL;
    switch (boardType)
    {
    case TH_SLOT_SBA:
    case TH_SLOT_SSBA:
        board = &sba;
        break;
    case TH_SLOT_OVI:
	case TH_SLOT_VI16:
	case TH_SLOT_VI16B:
        board = &ovi;
        break;
    case TH_SLOT_AWGHR:
        board = &awghr;
        break;
    case TH_SLOT_DIGHR:
        board = &dighr;
        break;
    case TH_SLOT_DSPHR:
        board = &dsphr;
        break;
    case TH_SLOT_DSQ:
        board = &dsq;
        break;
    case TH_SLOT_DPC:
        board = &dpc;
        break;
    case TH_SLOT_DPC2:
        board = &dpc;
        break;
    case TH_SLOT_DDP:
        board = &ddp;
        break;
    case TH_SLOT_HVDP:
        board = &hvdp;
        break;
	case TH_SLOT_QFVI:
		board = &qfvi;
		break;
	case TH_SLOT_HVVI:
        board = &hvvi;
        break;
    case TH_SLOT_HCOVI:
        board = &hcovi;
        break;
    case TH_SLOT_PECFX:
        board = &pecfx;
        break;

#ifndef    WIN32
	// Testscape does not support DCTM, PecHV, etc
    case TH_SLOT_DCTM:
        board = &dctm;
        break;
    case TH_SLOT_PECHV:
        board = &pechv;
        break;
    case TH_SLOT_PECHS:
        board = &pechs;
        break;
    case TH_SLOT_PECHD:
        board = &pechd;
        break;
    case TH_SLOT_HSIO:
        board = &hsio;
        break;
#else
	case TH_SLOT_PMUX:
		board = &pmux;
		break;
#endif /* !WIN32 */

    case TH_SLOT_TMBDFX:
        board = &tmbdfx;
        break;
    case TH_SLOT_QTMU:
        board = &qtmu;
        break;      
    case TH_SLOT_DIGHSB:
        board = &dighsb;
        break;
    case TH_SLOT_AWGHSB:
        board = &awghsb;
        break;   
    case TH_SLOT_LTXFX:
        board = fx1;
        break;
	break;
    case TH_SLOT_PECUNKNOWN:
#ifndef    WIN32
        board = &pecUnknown;
#endif /* !WIN32 */
        break;
    }

    return board;
}


/*
DRIVER_API BOX_TYPE GetBoxType(int slot)
{
	return m_testerConfiguration.GetBoxType(slot);
}

*/
DRIVER_API TESTHEAD_SLOT_TYPE GetSlotType(int slot)
{
	if (GetInstrumentConfig())
		return GetInstrumentConfig()->GetTHSlotType(slot);
	else
	return g_testerConfiguration.GetTHSlotType(slot);
}

DRIVER_API bool UpdateCalibration(int slot)
{
  bool status = true;
  if (g_oemTesterPresent)
	{
		if (slot!=1)
		{
			if (g_testerConfiguration.GetTHBoardPtr(slot))
				g_testerConfiguration.GetTHBoard(slot).SetLastCalTime(); //to force calibration file save under UNIX
		}

		status = SaveTesterConfig(g_testerConfiguration);
	}
	else if (GetInstrumentConfig()) // On PHX g_oemTesterPresent is always false
	{
		if (GetInstrumentConfig()->GetTHBoardPtr(slot))
			GetInstrumentConfig()->GetTHBoard(slot).SetLastCalTime(); //to force calibration file save under UNIX
		status = SaveTesterConfig(*GetInstrumentConfig());
	}
	return status;
}
/*
DRIVER_API void OviBoardSave(int slot)
{
	SaveTesterConfig(g_testerConfiguration);
}

DRIVER_API void DigBoardSave(int slot)
{
	SaveTesterConfig(g_testerConfiguration);
}

DRIVER_API void AwgBoardSave(int slot)
{
	SaveTesterConfig(g_testerConfiguration);
}

DRIVER_API void DigHRBoardSave(int slot)
{
	SaveTesterConfig(g_testerConfiguration);
}

DRIVER_API void AwgHRBoardSave(int slot)
{
	SaveTesterConfig(g_testerConfiguration);
}

DRIVER_API void DpcBoardSave(int slot)
{
	SaveTesterConfig(g_testerConfiguration);
}

DRIVER_API void DsqBoardSave(int slot)
{
}
*/
void UnInitializeIDrivers ()
{
    int i;   
	if (fx1)
		fx1->CloseShadow();
	// We need to remove shared memory here only on Windows 
	// because TestScape relies on this. It is done every time test program is unloaded,
	// which is redundant, but I do not know the clean way to do it right now.
	// On Unix, restart_tester script takes care of shared memory removal.
	for (i = 0; i < MAX_SHARED_MEM_ID; i++)
		sharedMemory.DeleteMemory(i);
    StiIDriver::SetInstrumentConfig(NULL);
}

// DetectDutPowerCycle()
// Return values:
//   0 = Dut Site or Testhead power is currently off.
//   1 = No Interruption in power
//  -1 = Power was off, but is on again.
//  -2 = Bus fault ... (restart tester required)
//  
DRIVER_API int DetectDutPowerCycle()
{
	// make sure that when sequencer is running or recording, 
	// no tester access will be done
	if (IsSeqRunning() || IsSeqRecording())
		return 1;

    if (!StiIDriver::OemTesterPresent())
		return 0; // testhead is OFF -> dut site is OFF
    if (StiIDriver::BusFault())
    {
        TraceInitialization("Tester Bus Fault detected on DUT site power check. Bus returns oxDEAD. Tester halted.");
        TraceInitialization("Cycle TH power, then restart tester.");
        return -2;
    }
    if (StiIDriver::IsDutSiteOff())
		return 0; // dut site is OFF
	if (sba.DutSitePowerCycled())
		return -1;
	else 
		return 1;
}

DRIVER_API void InitDutSite()
{
		sba.InitDutSite();
		hcovi.AllBoardInit();
		hvvi.AllBoardInit();
		ovi.AllBoardInit();
		qfvi.AllBoardInit();
#ifndef    WIN32
		dctm.AllBoardInit();
#endif /* !WIN32 */

}

// CheckForDutSitePowerCycle()
// Return values: (same as DetectDutPowerCycle())
//   0 = Dut Site or Testhead power is currently off.
//   1 = No Interruption in power
//  -1 = Power was off, but is on again (Dut Site has been re-initialized).
//  -2 = Bus fault ... (restart tester required)
//  
DRIVER_API int CheckForDutSitePowerCycle()
{
	int result = DetectDutPowerCycle();
	if (result == -1)
		InitDutSite();
	return result;
}

DRIVER_API int DetectTHPowerCycle()
{
	// make sure that when sequencer is running or recording, 
	// no tester access will be done
	if (IsSeqRunning() || IsSeqRecording())
		return 1;

    if (g_oemTesterPresent)
	{
        if (sba.BusFault())
        {
            TraceInitialization("Tester Bus Fault. Bus returns oxDEAD. Tester halted.");
            TraceInitialization("Cycle TH power, then restart tester.");
            return -2;
        }
        if (StiIDriver::OemTesterPresent())
		{
            if (sba.PowerCycled())
                return -1; //tester was power-cycled
            else
                return 1; //tester wasn't power-cycled
		}
		else
			return 0; //tester is off
	}
	else 
	{
		TraceInitialization("Tester power was off during software startup.", MESSAGE_TYPE_ERROR );
		if (StiIDriver::OemTesterPresent())	// Power up after software start.
			return -1;
		else
			return 0; //tester is off
	}

}



static void PrintInventory()
{
	char boardName[20];
	char message[512];
//	CCV_STATE calState;

	int slot;
	BOX_TYPE boxType;

	for (slot=0;slot<OEM_BOXES;slot++)
	{
		boxType=g_testerConfiguration.GetBoxType(slot);
		
		if ((boxType==BOX_EMPTY) || (boxType==BOX_TESTHEAD))
			continue;
		strcpy(boardName,StiInstrumentConfig::GetBoxTypeString(boxType));
		//Changing box name for user convenience
		switch (boxType)
		{
		/*
		case BOX_UNKNOWN:
			strcpy(boardName,"Unknown");
			break;

		case BOX_AWG:
			strcpy(boardName,"AwgBox");
			break;

		case BOX_IQ_MODULATOR:
			strcpy(boardName,"IQBox");
			break;
*/

/*
		case BOX_STINGRAY:
			strcpy(boardName,"Stingray");
			break;

		case BOX_TESTHEAD:
			strcpy(boardName,"Testhead");
			break;
*/
		case BOX_GPIB:
			strcpy(boardName,"PCI-GPIB");
			break;
/*
		default:
			strcpy(boardName,"Unknown");
			break;
			*/
		}
		
        if(!disable_debug_extm_inventory )
        {
			switch ( boxType )
			{
				default :
					sprintf( message,"%s is in slot %d.", boardName, slot );
					break;
			}
			TraceInitialization(message, MESSAGE_TYPE_INFO );
        }
	}

    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if ((slot % OEM_TESTHEAD_SLOTS) < ACTUAL_TESTHEAD_SLOTS)
    	{
    		if (g_testerConfiguration.GetTHSlotType(slot)==TH_SLOT_EMPTY) continue;
    		strcpy(boardName,StiInstrumentConfig::GetBoardTypeString(g_testerConfiguration.GetTHSlotType(slot)));
            if(!disable_debug_extm_inventory )
    			{
    			sprintf(message,"%s board is in slot %d.",boardName,slot);
    			TraceInitialization(message, MESSAGE_TYPE_INFO );
    			}
    
    	if (g_testerConfiguration.GetTHBoardPtr(slot))
    	{
    		if (!StiInstrumentConfig::BoardHasCalibration(g_testerConfiguration.GetTHSlotType(slot)))
    			continue;
    		/*
    		if (g_testerConfiguration.GetTHSlotType(slot)==TH_SLOT_SBA ||
    			g_testerConfiguration.GetTHSlotType(slot)==TH_SLOT_SBB ||
    			g_testerConfiguration.GetTHSlotType(slot)==TH_SLOT_SBC)
    			continue;
    		if (g_testerConfiguration.GetTHSlotType(slot)==TH_SLOT_HVDP )
    			continue;
    			*/
    		switch (g_testerConfiguration.GetTHBoard(slot).GetCalibrated())
    		{
    		case CCV_NOT_RUN:
    			sprintf(message,"WARNING: CALIBRATION INVALID! Board: %s, slot: %d, status: %s", boardName, slot ,"NOT_RUN");
    			TraceInitialization(message, MESSAGE_TYPE_ERROR );
    			break;
    		case CCV_PASSED:
    			//sprintf(message,"Calibration status:PASSED");
    			break;
    		case CCV_FAILED:
    			sprintf(message,"WARNING: CALIBRATION INVALID! Board: %s, slot: %d, status: %s", boardName, slot ,"FAILED");
    			TraceInitialization(message, MESSAGE_TYPE_ERROR );
    			break;
    
    		case CCV_ABORTED:
    			sprintf(message,"WARNING: CALIBRATION INVALID! Board: %s, slot: %d, status: %s", boardName, slot ,"ABORTED");
    			TraceInitialization(message, MESSAGE_TYPE_ERROR );
    			break;
    
    		case CCV_INCOMPLETE:
    			sprintf(message,"WARNING: CALIBRATION INVALID! Board: %s, slot: %d, status: %s", boardName, slot ,"INCOMPLETE");
    			TraceInitialization(message, MESSAGE_TYPE_ERROR );
    			break;
    
    		case CCV_NONE:
    			//sprintf(message,"Calibration status:NO_CCV");
    			break;
    
    		default:
    			sprintf(message,"ERROR: CANNOT DETERMINE CALIBRATION STATUS! Board: %s, slot: %d", boardName, slot);
    			TraceInitialization(message, MESSAGE_TYPE_ERROR );
    			break;	
    		}
    
    	}
	}
}


DRIVER_API void OnInitializeDutTest() 
{
    StiIDriver::SetTIP(TRUE);
}

DRIVER_API void OnEndDutTest() 
{
	StiIDriver::AbortSequence();
    StiIDriver::SetTIP(FALSE);
}

DRIVER_API void OnUnloadDutTest() 
{
	StiIDriver::ClearSequencer();
}

