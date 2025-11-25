//******************************************************************************
//
//  Module : InterlockFanTest.cxx
//  Purpose: Source file for InterlockFanTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110421 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

#undef AUTONUM
#define AUTONUM (-1)

extern bool g_sysPhx;

//------------------------------------------------------------------------------
CCV_STATE InterlockFanTest( UINT slot )
{
  char msg[512];
  bool overall_result = true;

  int channel;
  int channel_mask;

  STEPREG rdata, rdata_temp, expected;

  tester->DLogTestTitle("qfvi_ck: Interlock_Fan_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /**********************************************/
  /* Initalize board and check DUT Site Power,  */
  /* QFVI Cable Interlock, and QFVI Rail Power  */
  /* Supply Fan  values                         */
  /**********************************************/

  rdata = 0x0000;
  expected = 0x0054;

  qfvi->BoardInit (slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  /* QFVI_BRD_CRS Register, Address 0x0009 */
  snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_BRD_CRS", QFVI_BRD_CRS);

    qfvi->ReadRegister (slot, QFVI_BRD_CRS, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = expected;
        //rdata = 0x5aa8; //used to test the code

    overall_result &= tester->DLog(0, msg, rdata,
                                   expected, expected, U_HEX32, "", slot, 0/*channel*/);

   /* Check CPLD IF BUSY Status */
   rdata_temp = rdata & 0xf000;
   expected = 0x0000;

   for ( channel = 12; channel <= 15; channel++)
   {
	   channel_mask = 1 << channel;
	   rdata_temp = rdata & channel_mask;
	   {
		   // SPR 126072:  datalog unconditionally
		   snprintf(msg, sizeof(msg), "CPLD IF Busy status");
		   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
				   expected, expected, U_HEX32, "", slot, (channel-11));
	   }
   }

   /* Check Channel timeout Status */
   rdata_temp = rdata & 0x0f00;
   expected = 0x0000;

   for ( channel = 8; channel <= 11; channel++)
   {
	   channel_mask = 1 << channel;
	   rdata_temp = rdata & channel_mask;
	   {
		   // SPR 126072:  datalog unconditionally
		   snprintf(msg, sizeof(msg), "TimeOut status");
		   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
				   expected, expected, U_HEX32, "", slot, (channel-7));
	   }
   }

   if (g_sysPhx)
   {
	   rdata = 0x0000;
	   expected = 0x0054;

	   /* QFVI_BRD_CRS_A Register, Address 0x0109 */
	   snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_BRD_CRS_A", QFVI_BRD_CRS_A);

	   qfvi->ReadRegister (slot, QFVI_BRD_CRS_A, &rdata);

	   if (!EVt_CONNECTED_TO_TESTER)
		   rdata = expected;
	   //rdata = 0x5aa8; //used to test the code

	   overall_result &= tester->DLog(0, msg, rdata,
			   expected, expected, U_HEX32, "", slot, 0/*channel*/);

	   /* Check CPLD IF BUSY Status */
	   rdata_temp = rdata & 0xf000;
	   expected = 0x0000;

	   for ( channel = 12; channel <= 15; channel++)
	   {
		   channel_mask = 1 << channel;
		   rdata_temp = rdata & channel_mask;
		   {
			   // SPR 126072:  datalog unconditionally
			   snprintf(msg, sizeof(msg), "CPLD IF Busy status");
			   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
					   expected, expected, U_HEX32, "", slot, (channel-7));
		   }
	   }

	   /* Check Channel timeout Status */
	   rdata_temp = rdata & 0x0f00;
	   expected = 0x0000;

	   for ( channel = 8; channel <= 11; channel++)
	   {
		   channel_mask = 1 << channel;
		   rdata_temp = rdata & channel_mask;
		   {
			   // SPR 126072:  datalog unconditionally
			   snprintf(msg, sizeof(msg), "TimeOut status");
			   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
					   expected, expected, U_HEX32, "", slot, (channel-3));
		   }
	   }
   }

   /* Check DUT Site On */
   rdata_temp = rdata & 0x00c0;
   expected = 0x0040;

   if (rdata_temp == 0x0080)
    snprintf(msg, sizeof(msg), "Error DUT Site Power is OFF");
   else if (rdata_temp == 0x00c0)
    snprintf(msg, sizeof(msg), "DUT Site Power error Occured");
   else
    snprintf(msg, sizeof(msg), "DUT Site Power is ON");

   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
                                  expected, expected, U_HEX32, "", slot, 0/*channel*/);

   /* Check QFVI Cable Interlock */
   rdata_temp = rdata & 0x0030;
   expected = 0x0010;

   if (rdata_temp == 0x0020)
    snprintf(msg, sizeof(msg), "Error QFVI Cable Interlock error");
   else if (rdata_temp == 0x0030)
    snprintf(msg, sizeof(msg), "QFVI Cable Interlock error Occured");
   else
    snprintf(msg, sizeof(msg), "QFVI Cable Interlock is OK");

   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
                                  expected, expected, U_HEX32, "", slot, 0/*channel*/);

   /* Check QFVI Rail Power Supply Fan */
   rdata_temp = rdata & 0x000c;
   expected = 0x0004;

   if (rdata_temp == 0x0008)
    snprintf(msg, sizeof(msg), "Error QFVI Rail Power Supply Fan is OFF");
   else if (rdata_temp == 0x000c)
    snprintf(msg, sizeof(msg), "QFVI Rail Power Supply Fan error Occured");
   else
    snprintf(msg, sizeof(msg), "QFVI Rail Power Supply Fan is ON");

   overall_result &= tester->DLog(AUTONUM, msg, rdata_temp,
                                  expected, expected, U_HEX32, "", slot, 0/*channel*/);

   qfvi->BoardInit (slot);

   //SPR 122914 Display meassage indicating program terminated early
   // SPR 126072:  In event of test failure, datalog a message, not a test
   // title.
   if (!(overall_result))
       tester->DLogTestMessage(0, "qfvi_ck: Terminated early due to digital hardware failures");

   // SPR 121212 fix for continue testing on another slot
   //return Logger.getTestResult();
   return overall_result ? CCV_PASSED : CCV_FAILED;
} // InterlockFanTest(Slot)*/

