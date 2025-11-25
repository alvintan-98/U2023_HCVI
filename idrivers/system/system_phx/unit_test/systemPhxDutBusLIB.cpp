///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemPhxDutBusLIB.cpp
//
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

//#define DEBUG_DutBUS
//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

//#define DEBUG_TEST

namespace {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
      static bool isSim = dvrMgr->isSimulator();
      return isSim;
    }
  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("PHX_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }

  /* The following will unlock the eeprom for writes and read. No need to run in sim*/
  void unlockEpprom( PinM ioPin){
    if (isSim())
      return;
    DumpDebug1ML("SYS.WriteDUTBus Unlocking the eeprom for writes");
    SYS.WriteDUTBus(ioPin, 0x55,0xAA );
    SYS.WriteDUTBus(ioPin, 0xAA,0x55 );
    SYS.WriteDUTBus(ioPin, 0x55,0xA0 );
  }

  /* The following will unlock the eeprom for writes and read. No need to run in sim*/
  void unlockEpprom(UnsignedS   busInstance){
    if (isSim())
      return;
    DumpDebug1ML("SYS.WriteDUTBus Unlocking the eeprom for writes");
    SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, 0x55,0xAA );
    SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, 0xAA,0x55 );
    SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, 0x55,0xA0 );
  }

 std::string idPromToString(DUTBoardIDPromS const &IDProm)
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

  void DebugBoardInfoStruct(DUTBoardIDPromS const &IDProm, const BoardInfoStruct &info) {
    if (isDebug())
        std::cout << "SYS.ReadDUTBoardInfo(" << idPromToString(IDProm) << ")"
                << "\n  Prefix:      " << info.Prefix
                << "\n  Part Number: " << info.PartNumber
                << "\n  Variation:   " << info.Variation
                << "\n  Revision:    " << info.Revision
                << "\n  Serial Num:  " << info.SerialNumber
                << "\n  Date:        " << info.Date << std::endl;
  }

  bool isVTAP = false;

}//namespace

TEST(InitializeAdapterBoard)
{
  bool DBDone = false;
  StringS DB = "my_lb";
  
  if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP"){
    isVTAP=true;
    DB = "my_lb_vtap";
  }    
  Adapterboard AB(DB);
  if (AB.Valid()) {
    BaseSymbol *symb = TR_FindSymbol((const char *)DB);
    if (symb != NULL) {
      EV_CURTP -> SetActiveLoadboard(symb);
      std::cout << "Setting Adapterboard to " << DB << std::endl;
      DBDone = true;
    }
  }
  
  CHECK(DBDone == true);
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");

  char const drivername[] = "system_phx";
  int hwType;

  if (!isVTAP){
   hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUIO");
   UTL_AddValidationTypes("pinBusIO", &hwType, 1);
  }

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUI2C");
  UTL_AddValidationTypes("pinI2C", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SDUSPI");
  UTL_AddValidationTypes("pinSPI", &hwType, 1);
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

TEST(DUTBUS_IO)
{ 
  DumpDebug0("DUT Bus IO");
  if (isVTAP){
    DumpDebug0(" Skipping Dut Bus IO. It is Not supported on VTAP");
    return;
  }

  // If on HW, only run if the DMDX EEPROM Jig is installed.
  if (!isSim() || SYS.GetProgramFileName().Length() != 0){
    BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    DebugBoardInfoStruct(DUT_BOARD_MAIN, info);

    // No need to inform about missing eeprom Jig. 
    //The Dut Bus I2c test will put out a message and fail the test if none of the jigs is detected.

    int partNum = 1505;
    if (isVTAP)
      partNum = 1713;
    
    if ((info.Prefix != 974) || (info.PartNumber != partNum))
      return; 
  }

  PinM ioPin("pinBusIO");
  
  UnsignedS   address;
  UnsignedM   writeData, readData;
  UnsignedM    expectedData;
 

  Sites        savedSites = ActiveSites;

  // testing per site because the eeprom requires that writes cannot be less than 100uS apart.
  for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter){
      RunTime.SetActiveSites(*siter);

      unlockEpprom( ioPin); // need to unlock the eeprom before writes
      if (!isSim())  TIME.Wait(0.02); // some delay until the write has taken effect.

      for (int addr = 1; addr<=7; addr++){
        address = (UnsignedS) addr;
  
      // walk bits 1 thru 8 of data line
        for (int idx = 0; idx <= 7; idx++)
          {	
            writeData    = 0xFF & (0x1<<idx);
            expectedData = UnsignedM(writeData);
            DumpDebug1ML("SYS.WriteDUTBus");
            unlockEpprom( ioPin); // need to unlock the eeprom before writes
            SYS.WriteDUTBus(ioPin, address, writeData);
            DumpDebug1ML("SYS.ReadDUTBus");

            if (!isSim())  TIME.Wait(0.02); // some delay until the write has taken effect.
            SYS.ReadDUTBus(ioPin, address, readData, expectedData);
            CHECK_EQUAL(expectedData, readData );
            
            DumpDebug1ML("SYS.WriteDUTBus");
            unlockEpprom( ioPin); // need to unlock the eeprom before writes
            SYS.WriteDUTBus(ioPin, UnsignedS(addr+1),  UnsignedS(0x00));

            if (!isSim())  TIME.Wait(0.02); // some delay until the write has taken effect.
            DumpDebug1ML("SYS.ReadDUTBus");
            SYS.ReadDUTBus(ioPin, address, readData, expectedData);
            CHECK_EQUAL(expectedData, readData );
          }
        }
    }
  RunTime.SetActiveSites(savedSites);

  //      Pinless DUT Bus IO

  IntS imaMod(SYS.GetIMAModuleNumber());
  UnsignedS   busInstance((imaMod == 0) ? 0 : 32);
  UnsignedS   writeDataS, readDataS;
  UnsignedS   expectedDataS;
  
  for (int addrIdx = 0; addrIdx <=7; addrIdx++){
    address = (UnsignedS) (0xFF & (0x1<<addrIdx)); 

    // walk bits 1 thru 8 of data line
    for (int idx = 0; idx <= 6; idx++){	
        writeDataS    = 0xFF & (0x3<<idx);
        expectedDataS = UnsignedS(writeDataS);
        
        DumpDebug1ML("SYS.WriteDUTBus Pinless ");
        unlockEpprom( busInstance);
        SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, address, writeDataS);       
        DumpDebug1ML("SYS.ReadDUTBus Pinless ");
        if (!isSim())  TIME.Wait(0.02); // some delay until the write has taken effect.
        SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, readDataS, expectedDataS);
        CHECK_EQUAL( expectedDataS, readDataS);

        DumpDebug1ML("SYS.WriteDUTBus Pinless ");
        unlockEpprom( busInstance);
        SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, UnsignedS(0x6), UnsignedS(0x00));       
        DumpDebug1ML("SYS.ReadDUTBus Pinless ");
        if (!isSim())  TIME.Wait(0.02); // some delay until the write has taken effect.
        SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, readDataS, expectedDataS);
        CHECK_EQUAL(expectedDataS, readDataS );
      }
  }
}

TEST(DUTBUS_I2C)
{ 
  DumpDebug0("DUT Bus I2C");

  // If on HW, only run if the DMDX EEPROM Jig or DMD EEPROM JIG is installed.
  if (!isSim() || SYS.GetProgramFileName().Length() != 0){
    BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    DebugBoardInfoStruct(DUT_BOARD_MAIN, info);

    int partNum = 1505;
    if (isVTAP)
      partNum = 1713;
    
    if ((info.Prefix != 974) || (info.PartNumber != partNum)){
      std::cout << "  **EEPROM Jig with a part number 974-"<<partNum<<" was not detected **. skipping test " << std::endl;
      CHECK_EQUAL(0, 1 ); // force a fail.
      return;
    }
  }
  
  PinM i2cPin("pinI2C");
  PinML cbitPins("cbitPinGroup"); // cbits are needed to change the slave ID from (87-80)
  
  UnsignedS address;
  UnsignedM writeData, readData;
  UnsignedM expectedData;
  Sites     savedSites = ActiveSites;
  
  int dataCount(8); // 8 data elements (one slot)
  int IntDataArr1[] = {0x11, 0x22, 0x44, 0x53, 0x61, 0x76, 0x83, 0x99}; // 8 data elements (one slot)
  UnsignedS dataCountS(dataCount); // 8 data elements (one slot)
  UnsignedM1D writeDataArr(dataCount);
  UnsignedM1D readDataArr(dataCount);
  UnsignedM1D expectedDataArr;

  for (int idx=0; idx < dataCount; idx++){
    writeDataArr[SITE_1][idx] = IntDataArr1[idx];
  } 
  
  SYSBusConfigInfoStruct Config;
  Config.ClockFrequency = 0.4 MHz;
  Config.AddressLength = 2;
  
  // by setting the Cbits from 0-7 we get a different ID# see below.
  int slaveIdArr[]={87,86,85,84,83,82,81,80};
  
  int slaveIdArrSize=sizeof slaveIdArr/sizeof(int);

  // Loop on all Slave 8 available ID's
  for (int sIdIndx=0; sIdIndx < slaveIdArrSize; sIdIndx++){
    
    CBIT.Set(cbitPins, sIdIndx); // cbits 30-32
    UnsignedM maskStatus = CBIT.GetUnsignedStatus(cbitPins);

    Config.SlaveID = slaveIdArr[sIdIndx];
    SYS.ConfigDUTBus(i2cPin, Config); 
    
    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter){
      RunTime.SetActiveSites(*siter);
      
      for (int addr = 1; addr<=7; addr++){
        address = (UnsignedS) addr;
        
        // walk bits 1 thru 8 of data line
        for (int idx = 0; idx <= 7; idx++){
          writeData    = 0xFF & (0x1<<idx);
          expectedData = UnsignedM(writeData);
          DumpDebug1ML("SYS.WriteDUTBus I2C");
          SYS.WriteDUTBus(i2cPin, address, writeData);
          
          DumpDebug1ML("SYS.ReadDUTBus I2C");
          if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
          SYS.ReadDUTBus(i2cPin, address, readData, expectedData);
          CHECK_EQUAL(expectedData, readData );
          
          DumpDebug1ML("SYS.WriteDUTBus I2C");
          SYS.WriteDUTBus(i2cPin, UnsignedS(addr+1),  UnsignedS(0x00));
          
          if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
          DumpDebug1ML("SYS.ReadDUTBus I2C");
          SYS.ReadDUTBus(i2cPin, address, readData, expectedData);
          CHECK_EQUAL(expectedData, readData );
        }
      }
      
      expectedDataArr =  writeDataArr;
      
      DumpDebug1ML("SYS.WriteDUTBus I2C");
      SYS.WriteDUTBus(i2cPin, address, writeDataArr);
      
      DumpDebug1ML("SYS.ReadDUTBus I2C");
      if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
      SYS.ReadDUTBus(i2cPin, address, dataCountS, readDataArr, expectedDataArr);
      CHECK_EQUAL(expectedDataArr, readDataArr );
    }
    RunTime.SetActiveSites(savedSites);
    
    //      Pinless DUT Bus IO
    
    IntS imaMod(SYS.GetIMAModuleNumber());
    UnsignedS   busInstance((imaMod == 0) ? 0 : 32);
    UnsignedS   writeDataS, readDataS;
    UnsignedS   expectedDataS;
    
    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstance, Config);
    
    for (int upperIdx = 0;upperIdx < 0x200;upperIdx += 0x100) { // Check 2 byte addressing
      for (int addrIdx = 0; addrIdx <=7; addrIdx++){
	address = (UnsignedS) ((0xFF & (0x1<<addrIdx)) + upperIdx); 
      
	// walk bits 1 thru 8 of data line
	for (int idx = 0; idx <= 6; idx++){	
	  writeDataS    = 0xFF & (0x3<<idx) | (upperIdx ? 0x80 : 0);
	  expectedDataS = UnsignedS(writeDataS);

	  DumpDebug1ML("SYS.WriteDUTBus I2C Pinless ");
	  SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS);       
	  DumpDebug1ML("SYS.ReadDUTBus I2C Pinless ");
	  if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
	  SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, readDataS, expectedDataS);
	  CHECK_EQUAL( expectedDataS, readDataS);

	  DumpDebug1ML("SYS.WriteDUTBus I2C Pinless ");
	  SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, UnsignedS(0x6), UnsignedS(0x00));       
	  DumpDebug1ML("SYS.ReadDUTBus I2C Pinless ");
	  if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
	  SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, readDataS, expectedDataS);
	  CHECK_EQUAL(expectedDataS, readDataS );
	}
      }
    }

    UnsignedS1D writeDataS1D(dataCount);
    UnsignedS1D readDataS1D(dataCount);
    int IntDataArr2[] = {0x13, 0x25, 0x46, 0x57, 0x63, 0x71, 0x89, 0x93}; // 8 data elements (one slot)
  
    for (int idx=0; idx < dataCount; idx++){
      writeDataS1D[idx] = IntDataArr2[idx];
    } 
    UnsignedS1D expectedDataS1D =  writeDataS1D;
    
    DumpDebug1ML("SYS.WriteDUTBus I2C Array Pinless");
    SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, writeDataS1D);
    
    DumpDebug1ML("SYS.ReadDUTBus I2C Array Pinless");
    if (!isSim())  TIME.Wait(0.004); // some delay until the write has taken effect.
    SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, dataCountS, readDataS1D, expectedDataS1D);
    CHECK_EQUAL(expectedDataS1D, readDataS1D );


  }
  int openAll=0;
  CBIT.Set(cbitPins, openAll); // cbits 30-32
}

TEST(NegativeTests_DUTBUS_IO)
{ 
  DumpDebug0("Negative test DUT Bus IO");

  if (isVTAP){
    DumpDebug0("Skipping, Dut Bus IO is Not supported on VTAP");
    return;
  }

  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;  

  UnsignedS   address;
  UnsignedS   busInstance;
  UnsignedM   data;
  UnsignedM   simData;
  UnsignedS   data_NoPin;
  UnsignedS   simData_NoPin;

  PinM ioPin("pinBusIO");
  PinML ioPinML(ioPin);

  UnsignedM1D invalidData(ioPinML.GetNumPins(), 10);
  UnsignedM1D invalidSimData(ioPinML.GetNumPins(), 10);

  DumpDebug1ML("SYS.WriteDUTBus invalid address");
  address = 0x1FFFF;
  data    = 0xFF;
  SYS.WriteDUTBus(ioPin, address, data);
  
  DumpDebug1ML("SYS.WriteDUTBus invalid data");
  address = 0x0F;
  data    = 0x1FF;
  SYS.WriteDUTBus(ioPin, address, data);
  
  DumpDebug1ML("SYS.WriteDUTBus invalid task/data");
  address = 0x0F;
  SYS.WriteDUTBus(ioPin, address, invalidData);
  
  DumpDebug1ML("SYS.ReadDUTBus invalid address");
  address = 0x3ffff;
  simData = 0x10;
  SYS.ReadDUTBus(ioPin, address, data, simData);
  
  DumpDebug1ML("SYS.ReadDUTBus invalid task/data");
  address = 0x0F;
  SYS.ReadDUTBus(ioPin, address, 1, invalidData, invalidSimData);
  
  //      Pinless DUT Bus IO
  
  DumpDebug1ML("SYS.WriteDUTBus invalid bus instance (pinless)");
  address = 1;
  data_NoPin    = 0xFF;
  busInstance = 40;
  SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, address, data_NoPin);
  
  DumpDebug1ML("SYS.WriteDUTBus invalid Data (pinless)");
  address = 0xF0;
  data_NoPin    = 0x1FF;
  busInstance = 1;
  SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, address, data_NoPin);
  
  DumpDebug1ML("SYS.ReadDUTBus invalid bus instance (pinless)");
  address = 1;
  data_NoPin    = 0xFF;
  simData_NoPin = 0xFF;
  busInstance = 40;
  SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, data_NoPin, simData_NoPin);
  
  DumpDebug1ML("SYS.ReadDUTBus invalid Address (pinless)");
  address = 0x100;
  data_NoPin   = 0xFF;
  busInstance = 1;
  SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, data_NoPin, simData_NoPin);
}

TEST(NegativeTests_DUTBUS_I2C)
{ 
  DumpDebug0("Negative test DUT Bus I2C");

  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;  

  UnsignedS   address;
  UnsignedS   busInstance;
  UnsignedM   data;
  UnsignedM   simData;
  UnsignedS   data_NoPin;
  UnsignedS   simData_NoPin;

  PinM i2CPin("pinI2C");
  PinML i2CPinML(i2CPin);

  UnsignedM1D invalidData(i2CPinML.GetNumPins(), 10);
  UnsignedM1D invalidSimData(i2CPinML.GetNumPins(), 10);

  SYSBusConfigInfoStruct Config;
  Config.ClockFrequency = 0.4 MHz;
  Config.AddressLength = 5;
  Config.SlaveID = 0x3A;
  DumpDebug1ML("SYS.WriteDUTBus I2C invalid AddressLength");
  SYS.ConfigDUTBus(i2CPin, Config); 

  Config.AddressLength = 2;
  Config.SlaveID = 0xfA;
  DumpDebug1ML("SYS.WriteDUTBus I2C invalid SlaveID");
  SYS.ConfigDUTBus(i2CPin, Config); 

  DumpDebug1ML("SYS.WriteDUTBus I2C invalid address");
  address = 0x1FFFF;
  data    = 0xFF;
  SYS.WriteDUTBus(i2CPin, address, data);
  
  DumpDebug1ML("SYS.WriteDUTBus I2C invalid data");
  address = 0x0F;
  data    = 0x1FF;
  SYS.WriteDUTBus(i2CPin, address, data);
  
  DumpDebug1ML("SYS.WriteDUTBus I2C invalid task/data");
  address = 0x0F;
  SYS.WriteDUTBus(i2CPin, address, invalidData);
  
  DumpDebug1ML("SYS.ReadDUTBus I2C invalid address");
  address = 0x3ffff;
  simData = 0x10;
  SYS.ReadDUTBus(i2CPin, address, data, simData);
  
  DumpDebug1ML("SYS.ReadDUTBus I2C invalid task/data");
  address = 0x0F;
  SYS.ReadDUTBus(i2CPin, address, 1, invalidData, invalidSimData);
  
  //      Pinless DUT Bus I2C
  
  DumpDebug1ML("SYS.WriteDUTBus I2C invalid bus instance (pinless)");
  address = 1;
  data_NoPin    = 0xFF;
  busInstance = 40;
  SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, data_NoPin);
  
  DumpDebug1ML("SYS.WriteDUTBus I2C invalid Data (pinless)");
  address = 0xF0;
  data_NoPin    = 0x1FF;
  busInstance = 1;
  SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, data_NoPin);
  
  DumpDebug1ML("SYS.ReadDUTBus I2C invalid bus instance (pinless)");
  address = 1;
  data_NoPin    = 0xFF;
  simData_NoPin = 0xFF;
  busInstance = 40;
  SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, data_NoPin, simData_NoPin);
  
  DumpDebug1ML("SYS.ReadDUTBus I2C invalid Address (pinless)");
  address = 0x100;
  data_NoPin   = 0xFF;
  busInstance = 1;
  SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, data_NoPin, simData_NoPin);
}

TEST(NegativeTests_DUTBUS_SPI)
{ 
  DumpDebug0("Negative test DUT Bus SPI");

  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;  

  UnsignedS   address;
  UnsignedS   busInstance;
  UnsignedM   data;
  UnsignedM   simData;
  UnsignedS   data_NoPin;
  UnsignedS   simData_NoPin;

  PinM spiPin("pinSPI");
  PinML spiPinML(spiPin);

  UnsignedM1D invalidData(spiPinML.GetNumPins(), 10);
  UnsignedM1D invalidSimData(spiPinML.GetNumPins(), 10);

  SYSBusExtendedConfigInfoStruct Config;
  Config.ClockFrequency = 1562500; // Speed
  Config.SPIEnable = 5;
  Config.SPIMode = SYS_SPI_CPOL0_CPHA0;
  DumpDebug1ML("SYS.WriteDUTBus SPI invalid SPI Init");
  SYS.ConfigDUTBus("pinSPI", Config); 

  Config.SPIEnable = true;
  Config.SPIMode = (DUTBusSpiModeS)0x4; // Invalid SPI mode
  DumpDebug1ML("SYS.WriteDUTBus SPI invalid SPI Mode");
  SYS.ConfigDUTBus(spiPin, Config); 

  DumpDebug1ML("SYS.WriteDUTBus SPI invalid data");
  address = 0x0;
  data    = 0x1FF;
  SYS.WriteDUTBus(spiPin, address, data);
  
  //      Pinless DUT Bus SPI
  
  DumpDebug1ML("SYS.WriteDUTBus SPI invalid bus instance (pinless)");
  address = 0x0;
  data_NoPin    = 0xFF;
  busInstance = 40;
  SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, address, data_NoPin);
  
  DumpDebug1ML("SYS.WriteDUTBus SPI invalid Data (pinless)");
  address = 0x0;
  data_NoPin    = 0x1FF;
  busInstance = 1;
  SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, address, data_NoPin);
  
  DumpDebug1ML("SYS.ReadDUTBus SPI invalid bus instance (pinless)");
  address = 0x0;
  data_NoPin    = 0xFF;
  simData_NoPin = 0xFF;
  busInstance = 40;
  SYS.ReadDUTBus(SYS_BUS_SPI, busInstance, address, data_NoPin, simData_NoPin);
  
}

TEST(DUTBUS_SPI)
{ 
  DumpDebug0("DUT Bus SPI");

  unsigned char CMD_RDSR = 0x05; // Read status register
  unsigned char CMD_WREN = 0x06; // WriteEnable, 1 byte cmd only
  unsigned char CMD_SEGC = 0xD8; // Clear Sector command, 1 byte cmd only
  unsigned char CMD_PPRG = 0x02; // Page Program
  unsigned char CMD_READ = 0x03; // Read (slow, 30Mhz max)
  unsigned int BUSY_STAT = 0x01; // Busy status bit

  int partNum = 1505;
  if (isVTAP)
    partNum = 1713;

  // If on HW, only run if the DMDX EEPROM Jig or DMD EEPROM JIG is installed.
  if (!isSim() || SYS.GetProgramFileName().Length() != 0){
    BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    DebugBoardInfoStruct(DUT_BOARD_MAIN, info);
    if ((info.Prefix != 974) || (info.PartNumber != partNum)){
      std::cout << "  **EEPROM Jig with a part number 974-"<<partNum<<" was not detected **. skipping test " << std::endl;
      CHECK_EQUAL(0, 1 ); // force a fail.
      return;
    }
  }
  
  PinM spiPin("pinSPI");
  
  UnsignedS holdCS(1), releaseCS(0);
  UnsignedM writeData, readData;
  UnsignedM expectedData;
  Sites     savedSites = ActiveSites;
  int dataCount(8); // 8 data elements (one slot)
  int IntDataArr1[] = {0x11, 0x22, 0x44, 0x53, 0x61, 0x76, 0x83, 0x99}; // 8 data elements (one slot)
  UnsignedS dataCountS(dataCount); // 8 data elements (one slot)
  UnsignedM1D writeDataArr(dataCount);
  UnsignedM1D readDataArr(dataCount);
  UnsignedM1D expectedDataArr;

  for (int idx=0; idx < dataCount; idx++){
    writeDataArr[SITE_1][idx] = IntDataArr1[idx];
  } 
  
  SYSBusExtendedConfigInfoStruct Config;
  Config.ClockFrequency = 1562500; // Speed
  Config.SPIEnable = true; // Means init SPI
  Config.SPIMode = SYS_SPI_CPOL0_CPHA0; // SPI mode
  UnsignedS1D addrS1D(4);
  
  for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter){
    RunTime.SetActiveSites(*siter);
      
    UnsignedM cmdWren(CMD_WREN);
    UnsignedM cmdRdsr(CMD_RDSR);
    Config.SPIEnable = true;
    SYS.ConfigDUTBus(spiPin, Config); // Init SPI
    { // Erase sector
      UnsignedS1D addrS1D(4);
      SYS.WriteDUTBus(spiPin, releaseCS, cmdWren); // Write enable command
      addrS1D[0] = CMD_SEGC; // Clear sector command
      for (int i(1);i < 4;i++)
        addrS1D[i] = 0; // Clear sector 0
      SYS.WriteDUTBus(spiPin, releaseCS, addrS1D); // Write clear sector command and 3 address bytes
      if (!isSim()) TIME.Wait(0.5); // Clear sector takes more than 0.5S

      expectedData = 0; // For sim, return not busy
      readData = BUSY_STAT; // Loop at least once
      int dlyCnt;
      for (dlyCnt=0;((readData & BUSY_STAT) == BUSY_STAT) && dlyCnt < 50;dlyCnt++) { // Wait till not busy, but 5S max
        SYS.WriteDUTBus(spiPin, holdCS, cmdRdsr); // Read status register command
        SYS.ReadDUTBus(spiPin, releaseCS, readData, expectedData);
        if (!isSim()) TIME.Wait(0.1); // Wait 100ms at a time
      }
      CHECK(dlyCnt < 50); // Should not take more than 5.5S
    }
    { // Program bytes
      SYS.WriteDUTBus(spiPin, releaseCS, cmdWren); // Write enable command
      addrS1D[0] = CMD_PPRG; // Page program command
      for (int i(1);i < 4;i++)
        addrS1D[i] = 0; // Program page 0
      SYS.WriteDUTBus(spiPin, holdCS, addrS1D); // Write page program command and 3 address bytes
      SYS.WriteDUTBus(spiPin, releaseCS, writeDataArr);
      if (!isSim()) TIME.Wait(0.0008); // Program takes 800us minimum
      expectedData = 0; // For sim, return not busy
      readData = BUSY_STAT; // Loop at least once
      int dlyCnt;
      for (dlyCnt=0;((readData & BUSY_STAT) == BUSY_STAT) && dlyCnt < 42;dlyCnt++) { // Wait till not busy, but 5S max
        SYS.WriteDUTBus(spiPin, holdCS, cmdRdsr);
        SYS.ReadDUTBus(spiPin, releaseCS, readData, expectedData);
        if (!isSim()) TIME.Wait(0.0001); // Wait 100us at a time
      }
      CHECK(dlyCnt < 42); // Should not take more than 5.5S
    }
    expectedDataArr =  writeDataArr;
      
    DumpDebug1ML("SYS.ReadDUTBus SPI");
    addrS1D[0] = CMD_READ; // Read command
    SYS.WriteDUTBus(spiPin, holdCS, addrS1D);
    if (!isSim())  TIME.Wait(0.001); // some delay until the command has taken effect.
    SYS.ReadDUTBus(spiPin, releaseCS, dataCountS, readDataArr, expectedDataArr);
    CHECK_EQUAL(expectedDataArr, readDataArr );
    Config.SPIEnable = false;
    SYS.ConfigDUTBus(spiPin, Config); // Disable SPI
  }
  RunTime.SetActiveSites(savedSites);
  {
  //      Pinless SPI Bus IO
    UnsignedS1D writeDataArrS1D(dataCount);
    UnsignedS1D expectedDataArrS1D(dataCount);
    UnsignedS1D readDataArrS1D(dataCount);
    UnsignedS cmdWren(CMD_WREN);
    UnsignedS cmdRdsr(CMD_RDSR);
    IntS imaMod(SYS.GetIMAModuleNumber());
    UnsignedS   busInstance((imaMod == 0) ? 0 : 32);
    UnsignedS   readDataS, expectedDataS;
    int IntDataArr2[] = {0x13, 0x25, 0x46, 0x57, 0x63, 0x71, 0x89, 0x93}; // 8 data elements (one slot)
  
    for (int idx=0; idx < dataCount; idx++){
      writeDataArrS1D[idx] = IntDataArr2[idx];
    } 
    
    Config.SPIEnable = true; // Means init SPI
    SYS.ConfigDUTBus(SYS_BUS_SPI, busInstance, Config); // Init SPI
    UnsignedS1D addrS1D(4);
    SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, releaseCS, cmdWren); // Write enable command
    addrS1D[0] = CMD_PPRG; // Page program command
    for (int i(1);i < 4;i++)
      addrS1D[i] = 0; // Program page 1
    addrS1D[2] = 1; // Program page 1
    SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, holdCS, addrS1D); // Write page program command and 3 address bytes
    SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, releaseCS, writeDataArrS1D);
    if (!isSim()) TIME.Wait(0.0008); // Program takes 800us minimum
    expectedData = 0; // For sim, return not busy
    readDataS = BUSY_STAT; // Loop at least once
    int dlyCnt;
    for (dlyCnt=0;((readDataS & BUSY_STAT) == BUSY_STAT) && dlyCnt < 42;dlyCnt++) { // Wait till not busy, but 5S max
      SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, holdCS, cmdRdsr);
      SYS.ReadDUTBus(SYS_BUS_SPI, busInstance, releaseCS, readDataS, expectedDataS);
      if (!isSim()) TIME.Wait(0.0001); // Wait 100us at a time
    }
    CHECK(dlyCnt < 42); // Should not take more than 5.5S
    expectedDataArrS1D =  writeDataArrS1D;
      
    DumpDebug1ML("SYS.ReadDUTBus SPI");
    addrS1D[0] = CMD_READ; // Read command
    SYS.WriteDUTBus(SYS_BUS_SPI, busInstance, holdCS, addrS1D);

    if (!isSim())  TIME.Wait(0.001); // some delay until the command has taken effect.
    SYS.ReadDUTBus(SYS_BUS_SPI, busInstance, releaseCS, dataCountS, readDataArrS1D, expectedDataArrS1D);
    CHECK_EQUAL(expectedDataArrS1D, readDataArrS1D );
    Config.SPIEnable = false; // Means disable SPI
    SYS.ConfigDUTBus(SYS_BUS_SPI, busInstance, Config); // Init SPI
  }
}
