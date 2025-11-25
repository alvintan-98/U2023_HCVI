HUT's
-----

1. TestSystemXABusHUT.ut

   Purpose:  The purpose of this HUT is to test the Analog Bus Connection functions for  system_x 
   Owner:    Kenneth Basque
   Created:  July 2010 

   History:
   Date:        Name            Description of change                   
   ================================================
   07/15/2010   kbasque         Added README.txt
   10/19/2010   kbasque         Created TestSystemXABusHUT files
                                NOTE:  Only the *ABus* files are ready for
                                submission. None of the other files are being
                                submitted at this time.
   04/25/2011   kbasque         Modified force currents to avoid limit errors
   05/03/2011   JPridham        Modified README.txt to accurately reflect needed
                                instrumentation
   05/06/2011   tpetrov         Corrected the pin types in the following UNAs:
				   				TestSystemSSyncRefHUT.una
                                TestSystemXSeqHUT.una
                                TestSystemXDmmHUT.una
                                TestSystemXAbusHUT.una
   08/02/2011   tpetrov         Replaced SEQ.Delete with SEQ.DeleteAll. The former
   								is no longer supported on X.
   08/16/2011   tpetrov         Added coverage for SYS.getConnectState in the 
   								TestSystemXABusHUT.

   Supported Testers:  X-Series

   Required Hardware:  OVI 1-8 and 65-72, Digital 1-16

   Required Loadboard:  N/A


   API's Tested:
  --------------

   SYS.Connect (Pins1, Path1, Mode1, Pins2, Path2, Mode2);
   SYS.Disconnect (Pins1, Pins2);



2. TestSystemXSyncRefHUT.ut

   Purpose:  The purpose of this HUT is to test the SyncRef functions for system_x
   Owner:    Kyo Jin
   Created:  November 2010

   History:
   Date:        Name            Description of change                   
   ================================================
   11/30/2010   kjin            Created TestSystemXSyncRefHUT files and 
                                edited README.txt to include SyncRef Syntaxes
   06/23/2011   kjin            Updated SynRef HUT to require swg or awg baseline 3 or greater				
   08/01/2011   jpridham        updated to reflect no loadboard needed
   08/10/2011   kjin		Replaced ConnectMarker() with ConnectTrigger()
   07/12/2022   azunino         Added test coverage to SyncReferences for connecting
                                two different SyncRefs with the same pin-based SourcePin
                                and DestinationPins in a SyncTable. See: SPR187799.
   09/07/2022 azunino           Moved SYS.ReadTriggerState() after SYS.ConnectSyncRef() so the
                                SYSTRIGIN pin is properly connected and in context. The behavior
                                is needed for PHX, updating this test in case it is copied. 
                                See SPR188333

   Supported Testers:  X-Series

   Required Hardware:  awghsb[3,4], dighsb[1,2], ovi[1], fx1/2[1,2]
                       (marker is used thus swghsb or awghsb baseline 3 or greater is required)

   Required Loadboard:  SQA UT Loadboard (P/N 974-1555)


   API's Tested:
  --------------

   SYS.ConnectSynRef (trigPin, "Awg1ToSysTrigIn1", SYNC_REF_SOURCE_CPU);     
   SYS.ConnectSynRef (trigPin, "Awg1ToSysTrigIn1");                          
   SYS.ConnectSynRef (trigPin, "Awg1ToSysTrigIn1", SYNC_REF_SOURCE_SEQUENCE);
   SYS.DisconnectSyncRef (trigPin);                               
   SYS.GenerateTrigger   (trigPin);                               
   SYS.ReadTriggerState  (trigPin, simBoolM1DState);              
   SYS.ClearTrigger      (trigPin);                               
   SEQ.WaitForTrigger    (trigPin);



3. TestSystemXDmmHUT.ut

   Purpose:  The purpose of this HUT is to test digital multi-meter (dmm) functions
             for the system_x
   Owner:    Kyo Jin
   Created:  March 2011

   History:
   Date:        Name            Description of change                   
   ================================================
   04/15/2011   dlam            SPR134793 append digit to DMM pin resources
   03/10/2011   kjin            Created TestSystemXDmmHUT files and 
                                edited README.txt to include dmm related Syntaxes
   02/22/2013   kbasque         Added coverage for connection to non-zero crate 
   09/03/14     dlam            Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   09/19/2016   tlamson         Update required HW, Add datalog, 
                                Enable second site measurements (delivered disabled via SPR132812)

   Supported Testers:  X-Series

   Required Hardware:  OVI[1..2], HCOVI[1..2], DMM(HP34401A)
                       Note The Keysight Technologies 34461A DMM will work if it is configured as HP34401A

   Required Loadboard:  N/A


   API's Tested:
  --------------

   DMM.Initialize        (dmmPin);
   DMM.SetMeasureMode    (dmmPin, DMM_MODE_MEASURE_V);                
   DMM.SetMeasureSamples (dmmPin, 10);                                
   DMM.Measure           (dmmPin, range, resolution, dataM, simDataM);



4. TestSystemXSeqHUT.ut

   Purpose:  The purpose of this HUT is to test ssbi sequence relation fuctions for system_x 
   Owner:    Kyo Jin
   Created:  March 2011

   History:
   Date:        Name            Description of change                   
   ================================================
   03/10/2011   kjin            Created TestSystemXSeqHUT files and 
                                edited README.txt to include SEQ Syntaxes
   11/25/2014   tlamson         Added TEST(SeqGetLastEvent) to validate UTL_DRIVER_MANAGER::GetLastEvent().
   09/16/2016   tlamson         SPR163979 Fix "Propery not supported Measure Method"

   Supported Testers:  X-Series

   Required Hardware:  OVI [1..2]

   Required Loadboard:  N/A


   API's Tested:
  --------------

   SEQ.SetTimeout     (timeout);           
   SEQ.QueueDelay     (delayName, timeout);
   SEQ.Wait           (delayName);         
   SEQ.Wait           (timeout);           
   SEQ.Wait           ();                  
   SEQ.BeginRecording (sequenceName);      
   SEQ.EndRecording   ();                  
   SEQ.Start          (sequenceName);      
   SEQ.Stop           ();                  
   SEQ.DeleteAll      (); 
   SEQ.Delete         (sequenceName);             
   SEQ.WaitForTrigger (triggerPin);               <<---- Tested in TestSystemXSyncRefHUT.cpp   




5. TestSystemXSysHUT.ut

   Purpose:  The purpose of this HUT is to test misc syntaxes for system_x 
   Owner:    Kyo Jin
   Created:  March 2011

   History:
   Date:        Name            Description of change                   
   ================================================
   03/10/2011   kjin            Created TestSystemXSysHUT files and 
                                edited README.txt to include misc Syntaxes
   06/15/2011   kjin            Added test cases for GetSocketAdapterInfo(SOCKET_ADAPTER_DUT_BASE)
   09/07/2011   kjin            Removed test cases for GetSocketAdapterInfo(SOCKET_ADAPTER_DUT_BASE)
   09/14/2011   tlamson         Replaced SYS.SocketAdapterPowered() 
                                with     SYS.DUTBoardPowered().
                                Replaced SYS.ReadSocketAdapterInfo(SOCKET_ADAPTER_DUT_BOARD)
                                with     SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN).

   Supported Testers:  X-Series

   Required Hardware:  XIO[1..4]  (steptech bus  ssbi boards)
                       This test must be run on an EX tester (needs 4 cages)
                       and all 4 sites must load.

   Required Loadboard:  UILB (974-0296) or UILB2 (974-1164)

   API's Tested:
  --------------

   SYS.WriteDUTBus(ioPin, UnsignedS(0x04), writeData);                            
   SYS.ReadDUTBus (ioPin, UnsignedS(0x04), readData, expectedData);               
   SYS.WriteDUTBus(SYS_BUS_PARALLEL, UnsignedS(cage), 0x4, writeData);            
   SYS.ReadDUTBus (SYS_BUS_PARALLEL, UnsignedS(cage), 0x4, readData, expectedData);
   SYS.TestHeadPowered();                                                         
   SYS.DUTBoardPowered();                                                    
   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);                           

6. TestSystemXSdmlHUT.ut

   Purpose:  The purpose of this HUT is to test SYS_DIGITAL_MODE_LOCAL mode for system_x for fx1, fx2, or fxhv
   Owner:    Tom Lamson
   Created:  Jan 2013

   History:
   Date:        Name            Description of change                   
   ================================================
   01/30/2013   tcanup          Created TestSystemXSdmlHUT files and 
                                edited README.txt to include SDML Syntaxes
   09/03/14     dlam            Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   06/09/2016   tlamson         SPR162690 Updated test to run faster and loosened tolerances.
                                Fixed datalogging.
   09/19/2016   tlamson         Update required HW

   Supported Testers:  X-Series

   Required Hardware:  Any combination of x-series fx1, fx2, or fxhv digital boards, DMM(HP34401A)
                       Note The Keysight Technologies 34461A DMM will work if it is configured as HP34401A

   Required Loadboard:  none

   Instructions: Execute TestSystemXSdmlHUT.ut from command line.

7. TestSystemXSdmlFxhsHUT.ut

   Purpose:  The purpose of this HUT is to test SYS_DIGITAL_MODE_LOCAL mode for system_x for fxhs
   Owner:    Tom Lamson
   Created:  June 2016

   History:
   Date:        Name            Description of change                   
   ================================================
   06/09/2016   tlamson         Initial release
   09/19/2016   tlamson         Update required HW

   Supported Testers:  X-Series

   Required Hardware:  One or more x-series fxhs digital boards, DMM(HP34401A)
                       Note The Keysight Technologies 34461A DMM will work if it is configured as HP34401A

   Required Loadboard:  none

   Instructions: Execute TestSystemXSdmlFxhsHUT.ut from command line.
7. TestSystemXHUT.ut

   Purpose:  The purpose of this HUT is to test system API's 
   Owner:    Mkhitar Mkhitaryan
   Created:  October 2013

   History:
   Date:        Name            Description of change                   
   ================================================
   23/10/2013   mmkhitar		SPR146065 Created test for ReadDUTBoardInfo and WriteDUTBoardInfo API's, 
   					   			which are intended to read/write to EEPROM(type: 1byte addressing) user psace
   14/03/2018   rpoffen			SPR166288 Updated test to include DUT_BOARD_AUX1 on UILBII (974-1164) loadboard if installed,
   						  	        Added test for illegal PROM (DUT_BOARD_AUX2) and message in .err file


   Supported Testers:  X-Series

   Required Hardware:  XIO[1..4]  (steptech bus  ssbi boards)

   Required Loadboard:  SQA xUT LoadBoard(974-1555) or SQA UILBII(974-1164)

   API's Tested:
  --------------
                                                   
   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);                           
   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, data, simulatedData)
   SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, dataS1D, simulatedDataS1D)
   SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, data)
   SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, dataS1D)
   SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, address, data, simulatedData) // When on the 974-1164 load board
   SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, address, count, dataS1D, simulatedDataS1D) // When on the 974-1164 load board
   SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, address, data) // When on the 974-1164 load board
   SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, address, dataS1D) // When on the 974-1164 load board

8. TestSystemXSyncSharedHUT.ut

   Purpose:  The purpose of this HUT is to verify the correct operation of the
sequencer's WaitForTrigger on a shared SYSTRIG_IN pin.
   Owner:    Tony Miller
   Created:  May 2017

   History:
   Date:        Name            Description of change
   ================================================
   12/05/2017   tmiller         SPR165177 Created two site test for WaitForTrigger API,
                                which is intended to end playback of a recorded sequence
                                once a trigger is detected on the waited for pin.
   09/07/2022   azunino         Added SYS.DisconnectSyncRef() for SYSTRIGIN and SYSTRIGOUT pins
                                at the end of the test because otherwise it will be left connected
                                for the next test and may cause issues. See SPR188333.

   Supported Testers:  X-Series

   Required Hardware:  FX1 or FX2 in slot 16

   Required Loadboard: none 

   API's Tested:
  --------------
   SEQ.WaitForTrigger
   SEQ.Wait
   SYS.ReadTriggerState
   DIGITAL.ReadPatternStatus
