1. SystemAppsTest Hut
=====================

   Purpose:  The purpose of this HUT is to test the system bifs and the GPIB
                     driver.
   Owner:    Kenneth Basque
   Created:  November 2009

   History:
   Date:	Name		Description of change			
   ================================================
   02/24/2010   kbasque         Added README.txt
   10/21/2010   kbasque         Lines 146-151 have been ifdef'd out because they
                                refer to syntax that is no longer supported.
                                Also, while I'm here, deleting those APIs from
                                the list below.
   06/14/2010   kbasque         Removed 3 Syncref functions. Marked 2 callback
                                functions SYS.InstallDriverCallbackHandler and
                                SYS.UninstallDriverCallbackHandler as now being
                                tested.  
   10/29/2010   kbasque         Added tests for Tester OS that only reports the
                                OS found.  
                                Added InventoryUnitPresent tests.  Some tests
                                only report what is found, but there are tests
                                that rely on cbit_dibu channels 55-60 being
                                present and channel 66 not being present.
   11/24/2010   dbaghdas        Modified Makefile and files names according to 
   								standard (SPR_131287)  
   09/14/2011   tlamson         Renamed SYS.SocketAdapterPresent()
                                to      SYS.DUTBoardPresent ()
                                Renamed SYS.ReadSocketAdapterInfo(const SocketAdapterComponentS &Component)
                                to      SYS.ReadDUTBoardInfo(const DUTBoardIDPromS &IDProm)
   09/20/2011   jpridham        Modified system Bif test to check for correct 
                                return values. Also added additional support
				to make sure both possitive and negative return values
				where completely exercised for System Inventory calls
   05/01/2012   mdeome          Modified GetTesterOS method and added test.
   11/06/2013   aday            Added GetHardwareType and TesterBoardInfo
   11/18/2013   aday            Removed InventoryUnitPresent tests.
   08/17/2016   tlamson         Updated .una file to use Standard cal
   09/19/2016   tlamson         Update the test to work with the "Keysight Technologies,34461A" DMM
                                configured as either "HEWLETT-PACKARD,34401A" or
                                "Keysight Technologies,34461A". 
                                Note the test will abort with 34461A meter configured as "Agilent Technologies,34461A"
   11/16/2018   dlam            Update GetHardwareType test (Note: test should not belong here but in EUT).

   Supported Testers:  Because of the need for cbit_dibu channels may be limited
                       to diamond testers.  

   Required Hardware:  GPIB system board and HEWLETT-PACKARD,34401A connected at
                       GPIB addr 22
                       Cbit_dibu channels 55-60 and missing cbit_dibu channel 66.

   Required Loadboard:  None

   API's Tested:

/vobs/idrivers/system/apps/SYSTEM.h

*NOTE:  The system bif part of the unit test is not complete.  

        Many of the APIs return information which may vary from run to run.
        This information prints out, but is not checked.  Things like GetTesterName
        fall into this category.

        The APIs below marked with an XX are not yet present in the unit test. 

XX	static void 	SYS.EnableDUTPower (const PinML &Pins)
XX	static void 	SYS.DisableDUTPower (const PinML &Pins)
XX	static SYSPowerStateM1D 	SYS.ReadDUTPowerStatus (const PinML &Pins)
	static BoolS 	SYS.TesterSimulated ()
XX	static BoolS 	SYS.TestHeadPowered ()
XX	static BoolS 	SYS.DUTBoardPresent ()
XX	static BoolS 	SYS.DUTBoardPowered ()
XX	static BoardInfoStruct 	SYS.ReadDUTBoardInfo (const DUTBoardIDPromS &IDProm)
	static StringS 	SYS.GetTesterName ()
	static StringS 	SYS.GetTesterOS ()
	static StringS 	SYS.GetTestHeadType ()
XX	static UnsignedS 	SYS.GetHardwareBaseline (const StringS &HardwareType)
	static StringS 	SYS.GetProgramFileName ()
	static StringS 	SYS.GetProgramPath ()
XX	static ObjectSL 	SYS.GetProgramContext ()
	static StringS 	SYS.GetStatementName ()
	static IntM 	SYS.GetSoftwareBin ()
XX	static void 	SYS.ConnectSyncRef (const PinML &Pins, const StringS &SyncRef)
XX	static void 	SYS.DisconnectSyncRef (const PinML &Pins)
XX	static void 	SYS.GenerateTrigger (const PinML &Pins)
XX	static BoolM1D 	SYS.ReadTriggerState (const PinML &Pins, const BoolM1D &SimulatedData)
XX	static void 	SYS.ClearTrigger (const PinML &Pins)
XX	static void 	SYS.Connect (const PinML &Pins1, const SYSConnectPathS &Path1, const SYSConnectModeS &Mode1, const PinML &Pins2, const SYSConnectPathS &Path2, const SYSConnectModeS &Mode2)
XX	static void 	SYS.Disconnect (const PinML &Pins1, const PinML &Pins2)
XX	static void 	SYS.DisconnectAll ()
XX	static ConnectStateM1D 	SYS.GetConnectState (const PinML &Pins)
XX	static void 	SYS.ConfigDUTBus (const PinM &Pin, const SYSBusConfigInfoStruct &ConfigInfo)
XX	static void 	SYS.WriteDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedM &Data)
XX	static void 	SYS.WriteDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedM1D &DataArray)
XX	static void 	SYS.ReadDUTBus (const PinM &Pin, const UnsignedS &Address, UnsignedM &Data, const UnsignedM &SimulatedData)
XX	static void 	SYS.ReadDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedS &Count, UnsignedM1D &Data, const UnsignedM1D &SimulatedData)
  	static void 	SYS.InstallDriverCallbackHandler (const void(*Handler)())
  	static void 	SYS.UninstallDriverCallbackHandler ()
	static BoardInfoStruct 	SYS.TesterBoardInfo(const TesterCrateS& Crate, const IntS& Slot, BoolS& SlotValid)
	static StringS1D 		SYS.GetHardwareType(const IntS& Slot, BoolS& SlotValid)
  	
	
*NOTE:  None of the GPIB tests run in a simulator
        API versions with XX in front of them are not present in the unit test.
        These are usually versions of Listen without size arguments or features
        not supported by the GPIB meter.
	
	static void 	GPIB.Initialize (const UnsignedS &Address, const UnsignedS &EOSData, const UnsignedS &EOSChar)
	static UnsignedS 	GPIB.GetEosMode (const UnsignedS &Address)
	static UnsignedS 	GPIB.GetEosChar (const UnsignedS &Address)
	static BoolS 	GPIB.Detect (const UnsignedS &Address)
	static void 	GPIB.SetTimeout (const UnsignedS &Address, const FloatS &Timeout)
	static FloatS 	GPIB.GetTimeout (const UnsignedS &Address)
	static void 	GPIB.SetRemoteMode (const BoolS &Mode)
	static BoolS 	GPIB.GetRemoteMode ()
	static void 	GPIB.Talk (const UnsignedS &Address, const StringS &Message)
XX	static void 	GPIB.Talk (const UnsignedS &Address, const UnsignedS1D &Data)
XX	static StringS 	GPIB.Listen (const UnsignedS &Address)
	static StringS 	GPIB.Listen (const UnsignedS &Address, const UnsignedS &NumBytes)
XX	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address)
	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const UnsignedS &Size)
XX	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const BoolS LittleEndian)
	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
XX	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address)
	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const UnsignedS &Size)
XX	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const BoolS LittleEndian)
	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
XX	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address)
	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const UnsignedS &Size)
XX	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const BoolS LittleEndian)
	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
	static void 	GPIB.UntalkUnlisten ()
	static void 	GPIB.DeviceClear (const UnsignedS &Address=0xFF)
	static void 	GPIB.Trigger (const UnsignedS &Address)
	
	
2) XSystemAppsTest Hut

   Purpose:  The purpose of this HUT is to test the system bifs and the GPIB
                     driver, on the X-series
   Owner:    Jason Pridham
   Created:  Sept. 2011

   History:
   Date:	Name		Description of change			
   ================================================
   09/20/2011   jpridham        Original creation of program copied from Diamond 
                                version, switch negative and positive tests around 
				to produce pass on X-series.
   09/30/2011   tlamson         Updated jpridham 09/20/2011 changes:
				Renamed SYS.SocketAdapterPresent()
                                to      SYS.DUTBoardPresent ()
                                Renamed SYS.ReadSocketAdapterInfo(const SocketAdapterComponentS &Component)
                                to      SYS.ReadDUTBoardInfo(const DUTBoardIDPromS &IDProm)
   11/10/2011   jpridham        corrected line 186 was CHECK_EQUAL(BoolS (true), SYS.InventoryUnitPresent(IuName));
                                and is now CHECK_EQUAL(BoolS (true), SYS.InventoryUnitPresent(IuName, tchans));			
   11/18/2013   aday            Removed InventoryUnitPresent tests.
   08/17/2016   tlamson         Updated .una file to use Standard cal
   09/19/2016   tlamson         Update the test to work with the "Keysight Technologies,34461A" DMM
                                configured as either "HEWLETT-PACKARD,34401A" or
                                "Keysight Technologies,34461A". 
                                Note the test will abort with 34461A meter configured as "Agilent Technologies,34461A"
   10/18/2022   tmiller         Test GPIB.DeviceClear() with default argument

   Supported Testers:  X-Series  

   Required Hardware:  GPIB system board and HEWLETT-PACKARD,34401A connected at
                       GPIB addr 22
                       minimum single OVI in each create. Adaptor board will scale 
                       according to EX, MX, LX

   Required Loadboard:  None

   API's Tested:

/vobs/idrivers/system/apps/SYSTEM.h

*NOTE:  The system bif part of the unit test is not complete.  

        Many of the APIs return information which may vary from run to run.
        This information prints out, but is not checked.  Things like GetTesterName
        fall into this category.

        The APIs below marked with an XX are not yet present in the unit test. 

XX	static void 	SYS.EnableDUTPower (const PinML &Pins)
XX	static void 	SYS.DisableDUTPower (const PinML &Pins)
XX	static SYSPowerStateM1D 	SYS.ReadDUTPowerStatus (const PinML &Pins)
	static BoolS 	SYS.TesterSimulated ()
XX	static BoolS 	SYS.TestHeadPowered ()
XX	static BoolS 	SYS.DUTBoardPresent ()
XX	static BoolS 	SYS.DUTBoardPowered ()
XX	static BoardInfoStruct 	SYS.ReadDUTBoardInfo (const DUTBoardIDPromS &&IDProm)
	static StringS 	SYS.GetTesterName ()
	static StringS 	SYS.GetTesterOS ()
	static StringS 	SYS.GetTestHeadType ()
XX	static UnsignedS 	SYS.GetHardwareBaseline (const StringS &HardwareType)
	static StringS 	SYS.GetProgramFileName ()
	static StringS 	SYS.GetProgramPath ()
XX	static ObjectSL 	SYS.GetProgramContext ()
	static StringS 	SYS.GetStatementName ()
	static IntM 	SYS.GetSoftwareBin ()
XX	static void 	SYS.ConnectSyncRef (const PinML &Pins, const StringS &SyncRef)
XX	static void 	SYS.DisconnectSyncRef (const PinML &Pins)
XX	static void 	SYS.GenerateTrigger (const PinML &Pins)
XX	static BoolM1D 	SYS.ReadTriggerState (const PinML &Pins, const BoolM1D &SimulatedData)
XX	static void 	SYS.ClearTrigger (const PinML &Pins)
XX	static void 	SYS.Connect (const PinML &Pins1, const SYSConnectPathS &Path1, const SYSConnectModeS &Mode1, const PinML &Pins2, const SYSConnectPathS &Path2, const SYSConnectModeS &Mode2)
XX	static void 	SYS.Disconnect (const PinML &Pins1, const PinML &Pins2)
XX	static void 	SYS.DisconnectAll ()
XX	static ConnectStateM1D 	SYS.GetConnectState (const PinML &Pins)
XX	static void 	SYS.ConfigDUTBus (const PinM &Pin, const SYSBusConfigInfoStruct &ConfigInfo)
XX	static void 	SYS.WriteDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedM &Data)
XX	static void 	SYS.WriteDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedM1D &DataArray)
XX	static void 	SYS.ReadDUTBus (const PinM &Pin, const UnsignedS &Address, UnsignedM &Data, const UnsignedM &SimulatedData)
XX	static void 	SYS.ReadDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedS &Count, UnsignedM1D &Data, const UnsignedM1D &SimulatedData)
  	static void 	SYS.InstallDriverCallbackHandler (const void(*Handler)())
  	static void 	SYS.UninstallDriverCallbackHandler ()README.txt
  	
	
*NOTE:  None of the GPIB tests run in a simulator
        API versions with XX in front of them are not present in the unit test.
        These are usually versions of Listen without size arguments or features
        not supported by the GPIB meter.
	
	static void 	GPIB.Initialize (const UnsignedS &Address, const UnsignedS &EOSData, const UnsignedS &EOSChar)
	static UnsignedS 	GPIB.GetEosMode (const UnsignedS &Address)
	static UnsignedS 	GPIB.GetEosChar (const UnsignedS &README.txtAddress)
	static BoolS 	GPIB.Detect (const UnsignedS &Address)
	static void 	GPIB.SetTimeout (const UnsignedS &Address, const FloatS &Timeout)
	static FloatS 	GPIB.GetTimeout (const UnsignedS &Address)
	static void 	GPIB.SetRemoteMode (const BoolS &Mode)
	static BoolS 	GPIB.GetRemoteMode ()
	static void 	GPIB.Talk (const UnsignedS &Address, const StringS &Message)
XX	static void 	GPIB.Talk (const UnsignedS &Address, const UnsignedS1D &Data)
XX	static StringS 	GPIB.Listen (const UnsignedS &Address)
	static StringS 	GPIB.Listen (const UnsignedS &Address, const UnsignedS &NumBytes)
XX	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address)
	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const UnsignedS &Size)
XX	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const BoolS LittleEndian)
	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
XX	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address)
	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const UnsignedS &Size)
XX	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const BoolS LittleEndian)
	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
XX	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address)
	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const UnsignedS &Size)
XX	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const BoolS LittleEndian)
	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
	static void 	GPIB.UntalkUnlisten ()
	static void 	GPIB.DeviceClear (const UnsignedS &Address=0xFF)
	static void 	GPIB.Trigger (const UnsignedS &Address)
		
	
	
	
3. PhxSystemAppsTest Hut
========================

   Purpose:  The purpose of this HUT is to test the system bifs and the GPIB
                     driver.
   Owner:    Davit Baghdasaryan
   Created:  October 2011

   History:
   Date:	Name		Description of change			
   ================================================
   10/25/2011   dbaghdas  Created test (SPR_138184)
   11/10/2011   jpridham  added addition checking
                          updated adapter board
			  removed systax making gpib test optional
			  changed HUT name to PhxSystemAppsTest for consistency
   08/28/2013   dbaghdas  corrected README.txt - HP meter connected via GPIB interface 
                          is not optional it is required.
                          Removed HP meter version checking, currently test checks only model 
   11/06/2013   aday            Added GetHardwareType and TesterBoardInfo
   08/17/2016   tlamson   Updated .una file to use Standard cal
   09/19/2016   tlamson   Update the test to work with the "Keysight Technologies,34461A" DMM
                          configured as either "HEWLETT-PACKARD,34401A" or
                          "Keysight Technologies,34461A". 
                          Note the test will abort with 34461A meter configured as "Agilent Technologies,34461A"
                          Update required hardware to require DMM connected at GPIB addr 22.
   07/28/2020   mekbote   Changed SystemBifTest to check slot 0 (SDU) instead of slot 30 (THCTL) in the testerboard info test.
   			  Updated GPIBBifTest to support the HP3458 meter, pulled from the U1909 PhxSystemAppsTestLIB file
			  Emptied the contents of the PhxSystemAppsTestLIB.err file
   10/18/2022   tmiller   Test GPIB.DeviceClear() with default argument

   Supported Testers:  Phoenix tester.  

   Required Hardware:  GPIB system board and HEWLETT-PACKARD,34401A connected at
                       GPIB addr 1-30
                       SDU

   Required Loadboard:  None

   API's Tested:

/vobs/idrivers/system/apps/SYSTEM.h

*NOTE:  The system bif part of the unit test is not complete.  

        Many of the APIs return information which may vary from run to run.
        This information prints out, but is not checked.  Things like GetTesterName
        fall into this category.

        The APIs below marked with an XX are not yet present in the unit test. 

XX	static void 	SYS.EnableDUTPower (const PinML &Pins)
XX	static void 	SYS.DisableDUTPower (const PinML &Pins)
XX	static SYSPowerStateM1D 	SYS.ReadDUTPowerStatus (const PinML &Pins)
	static BoolS 	SYS.TesterSimulated ()
XX	static BoolS 	SYS.TestHeadPowered ()
XX	static BoolS 	SYS.DUTBoardPresent ()
XX	static BoolS 	SYS.DUTBoardPowered ()
XX	static BoardInfoStruct 	SYS.ReadDUTBoardInfo (const DUTBoardIDPromS &&IDProm)
	static StringS 	SYS.GetTesterName ()
	static StringS 	SYS.GetTesterOS ()
	static StringS 	SYS.GetTestHeadType ()
XX	static UnsignedS 	SYS.GetHardwareBaseline (const StringS &HardwareType)
	static StringS 	SYS.GetProgramFileName ()
	static StringS 	SYS.GetProgramPath ()
XX	static ObjectSL 	SYS.GetProgramContext ()
	static StringS 	SYS.GetStatementName ()
	static IntM 	SYS.GetSoftwareBin ()
XX	static void 	SYS.ConnectSyncRef (const PinML &Pins, const StringS &SyncRef)
XX	static void 	SYS.DisconnectSyncRef (const PinML &Pins)
XX	static void 	SYS.GenerateTrigger (const PinML &Pins)
XX	static BoolM1D 	SYS.ReadTriggerState (const PinML &Pins, const BoolM1D &SimulatedData)
XX	static void 	SYS.ClearTrigger (const PinML &Pins)
XX	static void 	SYS.Connect (const PinML &Pins1, const SYSConnectPathS &Path1, const SYSConnectModeS &Mode1, const PinML &Pins2, const SYSConnectPathS &Path2, const SYSConnectModeS &Mode2)
XX	static void 	SYS.Disconnect (const PinML &Pins1, const PinML &Pins2)
XX	static void 	SYS.DisconnectAll ()
XX	static ConnectStateM1D 	SYS.GetConnectState (const PinML &Pins)
XX	static void 	SYS.CoCHECK_EQUAL(BoolS (true), SYS.InventoryUnitPresent(IuName, tchans));nfigDUTBus (const PinM &Pin, const SYSBusConfigInfoStruct &ConfigInfo)
XX	static void 	SYS.WriteDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedM &Data)
XX	static void 	SYS.WriteDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedM1D &DataArray)
XX	static void 	SYS.ReadDUTBus (const PinM &Pin, const UnsignedS &Address, UnsignedM &Data, const UnsignedM &SimulatedData)
XX	static void 	SYS.ReadDUTBus (const PinM &Pin, const UnsignedS &Address, const UnsignedS &Count, UnsignedM1D &Data, const UnsignedM1D &SimulatedData)
  	static void 	SYS.InstallDriverCallbackHandler (const void(*Handler)())
  	static void 	SYS.UninstallDriverCallbackHandler ()README.txt
	static BoardInfoStruct 	SYS.TesterBoardInfo(const TesterCrateS& Crate, const IntS& Slot, BoolS& SlotValid)
	static StringS1D 		SYS.GetHardwareType(const IntS& Slot, BoolS& SlotValid)
  	
	
*NOTE:  None of the GPIB tests run in a simulator
        API versions with XX in front of them are not present in the unit test.
        These are usually versions of Listen without size arguments or features
        not supported by the GPIB meter.
	
	static void 	GPIB.Initialize (const UnsignedS &Address, const UnsignedS &EOSData, const UnsignedS &EOSChar)
	static UnsignedS 	GPIB.GetEosMode (const UnsignedS &Address)
	static UnsignedS 	GPIB.GetEosChar (const UnsignedS &README.txtAddress)
	static BoolS 	GPIB.Detect (const UnsignedS &Address)
	static void 	GPIB.SetTimeout (const UnsignedS &Address, const FloatS &Timeout)
	static FloatS 	GPIB.GetTimeout (const UnsignedS &Address)
	static void 	GPIB.SetRemoteMode (const BoolS &Mode)
	static BoolS 	GPIB.GetRemoteMode ()
	static void 	GPIB.Talk (const UnsignedS &Address, const StringS &Message)
XX	static void 	GPIB.Talk (const UnsignedS &Address, const UnsignedS1D &Data)
XX	static StringS 	GPIB.Listen (const UnsignedS &Address)
	static StringS 	GPIB.Listen (const UnsignedS &Address, const UnsignedS &NumBytes)
XX	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address)
	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const UnsignedS &Size)
XX	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const BoolS LittleEndian)
	static IntS1D 	GPIB.ListenInt (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
XX	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address)
	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const UnsignedS &Size)
XX	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const BoolS LittleEndian)
	static UnsignedS1D 	GPIB.ListenUnsigned (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
XX	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address)
	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const UnsignedS &Size)
XX	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const BoolS LittleEndian)
	static FloatS1D 	GPIB.ListenFloat (const UnsignedS &Address, const UnsignedS &Size, const BoolS LittleEndian)
	static void 	GPIB.UntalkUnlisten ()
	static void 	GPIB.DeviceClear (const UnsignedS &Address=0xFF)
	static void 	GPIB.Trigger (const UnsignedS &Address)
