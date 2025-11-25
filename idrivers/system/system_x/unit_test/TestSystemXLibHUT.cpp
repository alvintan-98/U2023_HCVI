///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXLibHUT.cpp
//
// HUT for SystemX (requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

TEST(BANNER)
{
    printf("###############################################################\n");
    printf("###############################################################\n");
    printf("######                                                    #####\n");
    printf("######           Test Head must be powered for            #####\n");
    printf("######           this HUT to PASS                         #####\n");
    printf("######                                                    #####\n");
    printf("###############################################################\n");
    printf("###############################################################\n\n");
}

TEST(TEST_HEAD_POWER)
{
    printf("############ TestHeadPowered()      ###########################\n");
    printf("----- Test Head MUST be powered for this test to PASS     -----\n");

    BoolS powerStatus = BoolS(false);

    powerStatus = SYS.TestHeadPowered();

    if (isSim())
    {
        powerStatus = BoolS(true);
    }

    CHECK_EQUAL(BoolS(true), powerStatus);

}

TEST(DUT_BOARD_POWER)
{
    printf("############ DUTBoardPowered() ###########################\n");
    printf("----- DUT Board MUST be powered for this test to PASS ----\n");

    BoolS powerStatus = BoolS(false);

    powerStatus = SYS.DUTBoardPowered();

    if (isSim())
    {
        powerStatus = BoolS(true);
    }

    CHECK_EQUAL(BoolS(true), powerStatus);
}

TEST(READ_WRITE_DUT_BOARD_USER_SPACE)
{
    printf("############ Read/Write DUT Board User Space   ###########################\n");

    BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

    if (!isSim() && ((974 != info.Prefix) || ((1555 != info.PartNumber) && (1164 != info.PartNumber))))
      {
	      printf("Wrong loadboard is installed, must be 974-1555 SQA xUT Loadboard\n");
	      CHECK_EQUAL(974, info.Prefix);
	      CHECK_EQUAL(1555, info.PartNumber);
	      CHECK_EQUAL(1164, info.PartNumber);
	      return;
      }

    //test the exceptional case when user tries to read/write more bytes than will fit into eeprom
    //the errors will be recorded in .err file
    UnsignedS1D dat;
    const UnsignedS addr = 9;
    const UnsignedS cnt = 2000;
    const UnsignedS cnt1 = 4;
    const UnsignedS1D simS1D(cnt, 15);
    SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, addr, cnt, dat, simS1D);
    SYS.ReadDUTBoardInfo(DUT_BOARD_AUX2, addr, cnt1, dat, simS1D); // Invalid parameter
    UnsignedS1D w_data(cnt, 4);
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addr, w_data);
    //end of exceptional case testing

    UnsignedS save;
    const UnsignedS address = 1;
    const UnsignedS simulatedData = 14;
    DUT_BOARD_IDPROM currPROM(DUT_BOARD_MAIN);
    for (int i = 0;i < 2;i++) { // Check both DUT_BOARD_MAIN and DUT_BOARD_AUX7
      SYS.ReadDUTBoardInfo(currPROM, address, save, simulatedData);

      UnsignedS write_data(5);
      SYS.WriteDUTBoardInfo(currPROM, address, write_data);

      UnsignedS read_data;
      SYS.ReadDUTBoardInfo(currPROM, address, read_data, simulatedData);

      if (isSim())
    	CHECK_EQUAL(read_data, simulatedData);
      else
    	CHECK_EQUAL(read_data, write_data);

      //restore previous data
      write_data = save;
      SYS.WriteDUTBoardInfo(currPROM, address, write_data);
      if (info.PartNumber == 1555)
	break; // This loadboard doesn't have an AUX EEPROM
      currPROM = DUT_BOARD_AUX1;
    }

    UnsignedS1D saveS1D;
    const UnsignedS count = 4;
    const UnsignedS1D simulatedDataS1D(count, simulatedData);
    SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, saveS1D, simulatedDataS1D);

    UnsignedS1D write_dataS1D(count, 0);
    for (int i = 0; i < count; ++i)
    	write_dataS1D[i] = i;

    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_dataS1D);

    UnsignedS1D read_dataS1D;
    SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, address, count, read_dataS1D, simulatedDataS1D);

    if (isSim())
    	CHECK_EQUAL(read_dataS1D, simulatedDataS1D);
    else
    	CHECK_EQUAL(read_dataS1D, write_dataS1D);

    //restore previous data
    write_dataS1D = saveS1D;
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, address, write_dataS1D);

}
