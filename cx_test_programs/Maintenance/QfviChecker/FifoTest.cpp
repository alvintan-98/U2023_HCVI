//******************************************************************************
//
//  Module : FifoTest.cxx
//  Purpose: Source file for FifoTest
//
// Revision history:
//
// 2011-06-22 vkurkchi   Spr 135749 test_method to testscape refactor
// 2011-04-19 armkhach   Spr 134812 Converted from DiagCriteria to tester->DLog()
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "diags/x_series/qfvi/test_methods/QfviDefines.h"
#include "DcvDlogControl.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"

using namespace LTXC;

// For FPVI. Use PhxReadReg to read the FPVI::FIFO_STAT to replace ReadRegister(QFVI_FIFO_STAT_xx)
// Because segBus2bigBus reading translation does not support resource register.
using namespace LTXC::PHX_FPVI::SEG1;
namespace FIFO{
    unsigned int seg1 = 1;
    // For a single resource, add a shift value to include resource information to register's address
    unsigned int RsrcShft = 13;
    
    // QFVI_FIFO_STAT_41 is composed of FPV2::FIFO_STAT from resources 1-4 (QFVI_FIFO_STAT_85: From 5 to 8).
    unsigned int ReadFifoStat(unsigned int slot, unsigned int pin)
    {
        unsigned int startCh(0);
        unsigned int endCh(0);
        if (pin<=4)
        {
            startCh = 1;
            endCh =4;
        }
        else
        {
            startCh = 5;
            endCh =8;
        }
        unsigned int bigBusRegVal(0);
        for(unsigned int i=startCh; i<=endCh; ++i)
        {
            unsigned int addr = ((i-1) << RsrcShft) | FPVI::FIFO_STAT;
            unsigned int segBusRegVal = PhxXAdapterUtils::PhxReadReg(addr, slot, seg1);
            // Get each bit value
            unsigned int isOverFlow  = (segBusRegVal & FPVI::FIFO_STAT_FIFO_OVERFLOW)  >> FPVI::FIFO_STAT_FIFO_OVERFLOW_OFFSET;
            unsigned int isUnderFlow = (segBusRegVal & FPVI::FIFO_STAT_FIFO_UNDERFLOW) >> FPVI::FIFO_STAT_FIFO_UNDERFLOW_OFFSET;
            unsigned int isFull      = (segBusRegVal & FPVI::FIFO_STAT_FIFO_FULL)      >> FPVI::FIFO_STAT_FIFO_FULL_OFFSET;
            unsigned int isEmpty     = (segBusRegVal & FPVI::FIFO_STAT_FIFO_EMPTY)     >> FPVI::FIFO_STAT_FIFO_EMPTY_OFFSET;

            // QFVI_FIFO_STAT_41_FIFO_OVERFLOW_OFFSET = 12
            // QFVI_FIFO_STAT_41_FIFO_UNDERFLOW_OFFSET=  8
            // QFVI_FIFO_STAT_41_FIFO_FULL_OFFSET     =  4
            // QFVI_FIFO_STAT_41_FIFO_EMPTY_OFFSET    =  0
            bigBusRegVal |= (isOverFlow)?  ((0x1<<(i-1)%4) << 12) : 0x0;
            bigBusRegVal |= (isUnderFlow)? ((0x1<<(i-1)%4) << 8)  : 0x0;
            bigBusRegVal |= (isFull)?      ((0x1<<(i-1)%4) << 4)  : 0x0;
            bigBusRegVal |= (isEmpty)?     ((0x1<<(i-1)%4) << 0)  : 0x0;
        }
        return bigBusRegVal;
    }
};
extern bool g_sysPhx;

using DCV::DcvDlogControl;

// FPVI FIFOChk shares this diagnostic code but execute a slightly different test flow.
static bool isFPVI = false;
//------------------------------------------------------------------------------
CCV_STATE FifoTest( UINT slot )
{
  char msg[512];
  int channel;
  int i;
  STEPREG wdata, rdata;
  STEPREG expected;
  bool overall_result = true;

  int burst_samples = 100;
  bool burst_read_status = TRUE;
  STEPREG  burst_results[8192];

  StiFlashHeader  eeprom;
  bool pass_test;
  const char *eeString = "Unable to read QFVI EEPROM";
  int BOARD_VERSION;

  tester->DLogTestTitle("qfvi_ck: Fifo_Test");

	if(tester->GParmExists("MaxLinesToDatalog")){
		int maxlines = tester->GetGParmBool("MaxLinesToDatalog");
		DcvDlogControl::SetMaxFailsPerTitle(maxlines);
		DcvDlogControl::SetMaxLinesPerTitle(maxlines);
	}
	if(tester->GParmExists("IsFPVI")){
		isFPVI = tester->GetGParmBool("IsFPVI");
	}

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Get the OP variables */
  Get_OptoolModVars(); 

  /********************/
  /* Initialize board */
  /********************/

  rdata = 0x0000;

  qfvi->BoardInit (slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);


  /*************************************/
  /* Start of pattern readback testing */
  /*************************************/
  tester->DLogTestSubtitle("qfvi_ck: Fifo Pattern test");

  int maxChannel = (g_sysPhx) ? 8 : 4;
  for (channel = 1; channel <= maxChannel; channel++)
  {
	  if (channel < 5)
		  qfvi->WriteRegister (slot, QFVI_CH_CRS, 0x00ff);  // reset FIFO and CPLD
	  else
		  qfvi->WriteRegister (slot, QFVI_CH_CRS_H, 0x00ff);  // reset FIFO and CPLD
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      /* check fifo sample count =0 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Reset", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Reset", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Reset", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Reset", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Reset", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Reset", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Reset", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Reset", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x0000;	

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      // Test ID's start over on each channel
      overall_result &= tester->DLog(0, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reset", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reset", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reset", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reset", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel)
      {
        case 1:
                expected = 0x000f;	
                break;
        case 2:
                expected = 0x000f;	
                break;
        case 3:
                expected = 0x000f;	
                break;
        case 4:
                expected = 0x000f;	
                break;
        case 5:
                expected = 0x000f;
                break;
        case 6:
                expected = 0x000f;
                break;
        case 7:
                expected = 0x000f;
                break;
        case 8:
                expected = 0x000f;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      for (i = 0, wdata = 0x0 ; i < 8192 ; i++, wdata++)  // address = data 
      {

          switch (channel) 
          {
		    case 1:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
                    break;
			case 2:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
                    break;
			case 3:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
					break;
			case 4:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
 					break;
		    case 5:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
                    break;
			case 6:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
                    break;
			case 7:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
					break;
			case 8:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
 					break;
          }

          StiIDriver::WaitWithSlotWrite (3, slot); // Per Jasmine Yan, must wait 3us for counter to update after each write to FIFO

      }

	qfvi->WaitWithSlotWrite(1000 * 3, slot);


      /* check fifo sample count = 8191 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x2000;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Write FIFO", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Write FIFO", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Write FIFO", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Write FIFO", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x001e;	
                break;
        case 2:
                expected = 0x002d;	
                break;
        case 3:
                expected = 0x004b;	
                break;
        case 4:
                expected = 0x0087;	
                break;
        case 5:
                expected = 0x001e;
                break;
        case 6:
                expected = 0x002d;
                break;
        case 7:
                expected = 0x004b;
                break;
        case 8:
                expected = 0x0087;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      for (i = 0, wdata = 0x0 ; i < 8192 ; i++, wdata++)  // address = data 
      {

          snprintf(msg, sizeof(msg), "Addr 0x%x, FIFO Data", wdata);

          switch (channel) 
          {
            case 1:
                    qfvi->ReadRegister (slot, QFVI_FIFO_1, &rdata);	
                    break;
            case 2:
                    qfvi->ReadRegister (slot, QFVI_FIFO_2, &rdata);	
                    break;
            case 3:
                    qfvi->ReadRegister (slot, QFVI_FIFO_3, &rdata);	
                    break;
            case 4:
                    qfvi->ReadRegister (slot, QFVI_FIFO_4, &rdata);	
                    break;
            case 5:
                    qfvi->ReadRegister (slot, QFVI_FIFO_5, &rdata);
                    break;
            case 6:
                    qfvi->ReadRegister (slot, QFVI_FIFO_6, &rdata);
                    break;
            case 7:
                    qfvi->ReadRegister (slot, QFVI_FIFO_7, &rdata);
                    break;
            case 8:
                    qfvi->ReadRegister (slot, QFVI_FIFO_8, &rdata);
                    break;
          }

          if (!EVt_CONNECTED_TO_TESTER)
             rdata = wdata;

		  // Datalog unconditionally.  SPR 126072
          {
              // SPR 126072:  Use same test ID for all FIFO locations.
              // Comment text will be different for each addr logged, but this
              // is okay when using DiagCriteriaInt.
              overall_result &= tester->DLog(10000, msg, rdata,
                                             wdata, wdata, U_HEX32, "", slot, channel);
          }
      }
      // The QFVI_FIFO_SMPL_CNT auto decrease while reading one data of QFVI_FIFO_RD_DATA.
      // In FPVI, the FPVI::FIFO_SMPL will only be clear by CH_CSR.FIFO_RST, therefore skip this verification in FPVI.
      if(isFPVI==false)
      {
          /* check fifo sample count =0 */
          switch (channel) 
          {
            case 1:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8K Read FIFO", QFVI_FIFO_SMPL_CNT_1);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                    break;
            case 2:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8K Read FIFO", QFVI_FIFO_SMPL_CNT_2);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                    break;
            case 3:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8K Read FIFO", QFVI_FIFO_SMPL_CNT_3);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                    break;
            case 4:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8K Read FIFO", QFVI_FIFO_SMPL_CNT_4);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                    break;
            case 5:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8K Read Fifo", QFVI_FIFO_SMPL_CNT_5);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                    break;
            case 6:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8K Read Fifo", QFVI_FIFO_SMPL_CNT_6);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                    break;
            case 7:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8K Read Fifo", QFVI_FIFO_SMPL_CNT_7);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                    break;
            case 8:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8K Read Fifo", QFVI_FIFO_SMPL_CNT_8);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                    break;
          }

          expected = 0x0000;	

          if (!EVt_CONNECTED_TO_TESTER)
              rdata = expected;

          overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                         expected, expected, U_HEX32, "", slot, channel);
      }
      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Read FIFO", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Read FIFO", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Read FIFO", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Read FIFO", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x000f;	
                break;
        case 2:
                expected = 0x000f;	
                break;
        case 3:
                expected = 0x000f;	
                break;
        case 4:
                expected = 0x000f;	
                break;
        case 5:
                expected = 0x000f;
                break;
        case 6:
                expected = 0x000f;
                break;
        case 7:
                expected = 0x000f;
                break;
        case 8:
                expected = 0x000f;
                break;
        }

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

  } //channel



  /**********************/
  /* Reset FIFO testing */
  /**********************/
  tester->DLogTestSubtitle("qfvi_ck: Fifo Reset test");

  for (channel = 1; channel <= maxChannel; channel++)
  {
	  if (channel < 5)
		  qfvi->WriteRegister (slot, QFVI_CH_CRS, 0x00ff);  // reset FIFO and CPLD
	  else
	      qfvi->WriteRegister (slot, QFVI_CH_CRS_H, 0x00ff);  // reset FIFO and CPLD
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      /* check fifo sample count =0 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Reset", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Reset", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Reset", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Reset", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Reset", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Reset", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Reset", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Reset", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x0000;	

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      // Test ID's start over on each channel
      overall_result &= tester->DLog(0, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reset", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reset", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reset", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reset", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x000f;	
                break;
        case 2:
                expected = 0x000f;	
                break;
        case 3:
                expected = 0x000f;	
                break;
        case 4:
                expected = 0x000f;	
                break;
        case 5:
                expected = 0x000f;
                break;
        case 6:
                expected = 0x000f;
                break;
        case 7:
                expected = 0x000f;
                break;
        case 8:
                expected = 0x000f;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      for (i = 0, wdata = 0x0 ; i < 8192 ; i++, wdata++)  // address = data 
      {

          switch (channel) 
          {
            case 1:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
                    break;
            case 2:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
                    break;
            case 3:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
                    break;
            case 4:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
                    break;
            case 5:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
                    break;
            case 6:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
                    break;
            case 7:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
                    break;
            case 8:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
                    break;
          }

          StiIDriver::WaitWithSlotWrite (3, slot); // Per Jasmine Yan, must wait 3us for counter to update after each write to FIFO
      }

	qfvi->WaitWithSlotWrite(1000 * 3, slot);

      /* check fifo sample count = 8192 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x2000;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Write Fifo", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Write Fifo", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Write Fifo", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Write Fifo", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x001e;	
                break;
        case 2:
                expected = 0x002d;	
                break;
        case 3:
                expected = 0x004b;	
                break;
        case 4:
                expected = 0x0087;	
                break;
        case 5:
                expected = 0x001e;
                break;
        case 6:
                expected = 0x002d;
                break;
        case 7:
                expected = 0x004b;
                break;
        case 8:
                expected = 0x0087;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* Reset the FIFO after writing data to it */
      if (channel < 5)
    	  qfvi->WriteRegister (slot, QFVI_CH_CRS, ( 1 << (channel + 3)));  // reset FIFO
      else
    	  qfvi->WriteRegister (slot, QFVI_CH_CRS_H, ( 1 << (channel - 1)));  // reset FIFO
	qfvi->WaitWithSlotWrite(1000 * 50, slot); // Just added to see if help

      /* check fifo sample count =0 */
      switch (channel) 
      {
        case 1:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_1);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
               break;
        case 2:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_2);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
               break;
        case 3:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_3);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
               break;
        case 4:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_4);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
               break;
        case 5:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_5);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
               break;
        case 6:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_6);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
               break;
        case 7:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_7);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
               break;
        case 8:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Reseting FIFO", QFVI_FIFO_SMPL_CNT_8);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
               break;
      }

      expected = 0x0000;	

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reseting FIFO", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reseting FIFO", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reseting FIFO", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reseting FIFO", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
               expected = 0x000f;	
               break;
        case 2:
               expected = 0x000f;	
               break;
        case 3:
               expected = 0x000f;	
               break;
        case 4:
               expected = 0x000f;	
               break;
        case 5:
               expected = 0x000f;
               break;
        case 6:
               expected = 0x000f;
               break;
        case 7:
               expected = 0x000f;
               break;
        case 8:
               expected = 0x000f;
               break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

  } //channel


  /*************************************/
  /* Start of FIFO control testing */
  /*************************************/
  tester->DLogTestSubtitle("qfvi_ck: Fifo Control test");

  for (channel = 1; channel <= maxChannel; channel++)
  {
      /* ------Check FIFO EMPTY and Not EMPTY ------*/
	  if (channel < 5)
		  qfvi->WriteRegister (slot, QFVI_CH_CRS, 0x00ff);  // reset FIFO and CPLD
	  else
	      qfvi->WriteRegister (slot, QFVI_CH_CRS_H, 0x00ff);  // reset FIFO and CPLD
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      /* check fifo sample count =0 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Reset", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Reset", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Reset", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Reset", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Reset", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Reset", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Reset", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Reset", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x0000;	

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      // Test ID's start over on each channel
      overall_result &= tester->DLog(0, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIF0_STAT, FIFO empty after Reset", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85, FIFO empty after Reset", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIF0_STAT, FIFO empty after Reset", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85, FIFO empty after Reset", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x000f;	
                break;
        case 2:
                expected = 0x000f;	
                break;
        case 3:
                expected = 0x000f;	
                break;
        case 4:
                expected = 0x000f;	
                break;
        case 5:
                expected = 0x000f;
                break;
        case 6:
                expected = 0x000f;
                break;
        case 7:
                expected = 0x000f;
                break;
        case 8:
                expected = 0x000f;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* Write 1 data sample to FIFO and check that the FIFO is note empty */
      wdata = 0x5f0a;

      switch (channel) 
      {
        case 1:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
                break;
        case 2:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
                break;
        case 3:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
                break;
        case 4:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
                break;
        case 5:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
                break;
        case 6:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
                break;
        case 7:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
                break;
        case 8:
                qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
                break;
      }

	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO

      /* check fifo sample count =1 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 1 Write", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 1 Write", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 1 Write", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 1 Write", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 1 Write", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 1 Write", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 1 Write", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 1 Write", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x0001;	

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIF0_STAT, FIFO  Not empty", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85, FIFO  Not empty", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIF0_STAT, FIFO  Not empty", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85, FIFO  Not empty", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x000e;	
                break;
        case 2:
                expected = 0x000d;	
                break;
        case 3:
                expected = 0x000b;	
                break;
        case 4:
                expected = 0x0007;	
                break;
        case 5:
                expected = 0x000e;
                break;
        case 6:
                expected = 0x000d;
                break;
        case 7:
                expected = 0x000b;
                break;
        case 8:
                expected = 0x0007;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      /* ------Check FIFO Not FULL and FULL ------*/

      if (channel < 5)
    	  qfvi->WriteRegister (slot, QFVI_CH_CRS, ( 1 << (channel + 3)));  // reset FIFO
      else
          qfvi->WriteRegister (slot, QFVI_CH_CRS_H, ( 1 << (channel - 1)));  // reset FIFO
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

      for (i = 0, wdata = 0x0 ; i < 8191 ; i++, wdata++)  // address = data 
      {

          switch (channel) 
          {
            case 1:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
                    break;
            case 2:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
                    break;
            case 3:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
                    break;
            case 4:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
                    break;
            case 5:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
                    break;
            case 6:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
                    break;
            case 7:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
                    break;
            case 8:
                    qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
                    break;
          }
          StiIDriver::WaitWithSlotWrite (3, slot); // Per Jasmine Yan, must wait 3us for counter to update after each write to FIFO

      }

	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO

      /* check fifo sample count = 8191 */
      switch (channel) 
      {
        case 1:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_1);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                break;
        case 2:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_2);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                break;
        case 3:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_3);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                break;
        case 4:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_4);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                break;
        case 5:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_5);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                break;
        case 6:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_6);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                break;
        case 7:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_7);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                break;
        case 8:
                snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8k -1 Write Fifo", QFVI_FIFO_SMPL_CNT_8);
                qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                break;
      }

      expected = 0x01fff;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Not Full", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Not Full", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Not Full", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Not Full", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
                expected = 0x000e;	
                break;
        case 2:
                expected = 0x000d;	
                break;
        case 3:
                expected = 0x000b;	
                break;
        case 4:
                expected = 0x0007;	
                break;
        case 5:
                expected = 0x000e;
                break;
        case 6:
                expected = 0x000d;
                break;
        case 7:
                expected = 0x000b;
                break;
        case 8:
                expected = 0x0007;
                break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* Write 1 more value to Fifo to fill it up */
      wdata = 0xf50a;
      switch (channel) 
      {
        case 1:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
               break;
        case 2:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
               break;
        case 3:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
               break;
        case 4:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
               break;
        case 5:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
               break;
        case 6:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
               break;
        case 7:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
               break;
        case 8:
               qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
               break;
      }

	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO

      /* check fifo sample count = 8192 */
      switch (channel) 
      {
        case 1:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_1);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
               break;
        case 2:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_2);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
               break;
        case 3:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_3);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
               break;
        case 4:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_4);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
               break;
        case 5:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_5);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
               break;
        case 6:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_6);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
               break;
        case 7:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_7);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
               break;
        case 8:
               snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8k Write Fifo", QFVI_FIFO_SMPL_CNT_8);
               qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
               break;
      }

      expected = 0x2000;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo is Full", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo is Full", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo is Full", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo is Full", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
               expected = 0x001e;	
               break;
        case 2:
               expected = 0x002d;	
               break;
        case 3:
               expected = 0x004b;	
               break;
        case 4:
               expected = 0x0087;	
               break;
        case 5:
               expected = 0x001e;
               break;
        case 6:
               expected = 0x002d;
               break;
        case 7:
               expected = 0x004b;
               break;
        case 8:
               expected = 0x0087;
               break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      /* ------Check FIFO Overflow ------*/
      /* Write 1 more value to Fifo to Over fill it */

      wdata = 0xa50f;
      switch (channel) 
      {
        case 1:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
              break;
        case 2:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
              break;
        case 3:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
              break;
        case 4:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
              break;
        case 5:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
              break;
        case 6:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
              break;
        case 7:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
              break;
        case 8:
              qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
              break;
      }

	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO

      /* check fifo sample count = 8193 */
      switch (channel) 
      {
        case 1:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_1);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
              break;
        case 2:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_2);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
              break;
        case 3:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_3);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
              break;
        case 4:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_4);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
              break;
        case 5:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_5);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
              break;
        case 6:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_6);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
              break;
        case 7:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_7);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
              break;
        case 8:
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8k +1 Write Fifo", QFVI_FIFO_SMPL_CNT_8);
              qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
              break;
      }

      expected = 0x2000;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Over Flow", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Over Flow", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Over Flow", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Over Flow", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
              expected = 0x101e;	
              break;
        case 2:
              expected = 0x202d;	
              break;
        case 3:
              expected = 0x404b;	
              break;
        case 4:
              expected = 0x8087;	
              break;
        case 5:
              expected = 0x101e;
              break;
        case 6:
              expected = 0x202d;
              break;
        case 7:
              expected = 0x404b;
              break;
        case 8:
              expected = 0x8087;
              break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* ------Read 1  value from Fifo  Clr Overflow  and re-check------*/

      switch (channel) 
      {
        case 1:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x1000);  // clear Over Flow	
             break;
        case 2:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x2000);  // clear Over Flow	
             break;
        case 3:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x4000);  // clear Over Flow	
             break;
        case 4:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x8000);  // clear Over Flow	
             break;
        case 5:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x1000);  // clear Over Flow
             break;
        case 6:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x2000);  // clear Over Flow
             break;
        case 7:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x4000);  // clear Over Flow
             break;
        case 8:
             qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x8000);  // clear Over Flow
             break;
      }


	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO

      /* check fifo sample count = 8192 */
      switch (channel) 
      {
        case 1:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Overflow clear", QFVI_FIFO_SMPL_CNT_1);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
             break;
        case 2:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Overflow clear", QFVI_FIFO_SMPL_CNT_2);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
             break;
        case 3:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Overflow clear", QFVI_FIFO_SMPL_CNT_3);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
             break;
        case 4:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Overflow clear", QFVI_FIFO_SMPL_CNT_4);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
             break;
        case 5:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Overflow clear", QFVI_FIFO_SMPL_CNT_5);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
             break;
        case 6:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Overflow clear", QFVI_FIFO_SMPL_CNT_6);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
             break;
        case 7:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Overflow clear", QFVI_FIFO_SMPL_CNT_7);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
             break;
        case 8:
             snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Overflow clear", QFVI_FIFO_SMPL_CNT_8);
             qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
             break;
      }

      expected = 0x2000;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Over Flow Cleared", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Over Flow Cleared", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Over Flow Cleared", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Over Flow Cleared", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
             expected = 0x001e;	
             break;
        case 2:
             expected = 0x002d;	
             break;
        case 3:
             expected = 0x004b;	
             break;
        case 4:
             expected = 0x0087;	
             break;
        case 5:
             expected = 0x001e;
             break;
        case 6:
             expected = 0x002d;
             break;
        case 7:
             expected = 0x004b;
             break;
        case 8:
             expected = 0x0087;
             break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);


      /* ------Check FIFO Underflow ------*/

      if (channel < 5)
    	  qfvi->WriteRegister (slot, QFVI_CH_CRS, ( 1 << (channel + 3)));  // reset FIFO
      else
    	  qfvi->WriteRegister (slot, QFVI_CH_CRS_H, ( 1 << (channel - 1)));  // reset FIFO
	qfvi->WaitWithSlotWrite(1000 * 10, slot);


      /* Read the Fifo after the reset to create an Under flow error */
      switch (channel) 
      {
         case 1:
               qfvi->ReadRegister (slot, QFVI_FIFO_1, &rdata);	
               break;
         case 2:
               qfvi->ReadRegister (slot, QFVI_FIFO_2, &rdata);	
               break;
         case 3:
               qfvi->ReadRegister (slot, QFVI_FIFO_3, &rdata);	
               break;
         case 4:
               qfvi->ReadRegister (slot, QFVI_FIFO_4, &rdata);	
               break;
         case 5:
               qfvi->ReadRegister (slot, QFVI_FIFO_5, &rdata);
               break;
         case 6:
               qfvi->ReadRegister (slot, QFVI_FIFO_6, &rdata);
               break;
         case 7:
               qfvi->ReadRegister (slot, QFVI_FIFO_7, &rdata);
               break;
         case 8:
               qfvi->ReadRegister (slot, QFVI_FIFO_8, &rdata);
               break;
      }


      /* check fifo sample count = 0 */
      switch (channel) 
      {
        case 1:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Read Fifo", QFVI_FIFO_SMPL_CNT_1);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
            break;
        case 2:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Read Fifo", QFVI_FIFO_SMPL_CNT_2);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
            break;
        case 3:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Read Fifo", QFVI_FIFO_SMPL_CNT_3);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
            break;
        case 4:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Read Fifo", QFVI_FIFO_SMPL_CNT_4);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
            break;
        case 5:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Read Fifo", QFVI_FIFO_SMPL_CNT_5);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
            break;
        case 6:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Read Fifo", QFVI_FIFO_SMPL_CNT_6);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
            break;
        case 7:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Read Fifo", QFVI_FIFO_SMPL_CNT_7);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
            break;
        case 8:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Read Fifo", QFVI_FIFO_SMPL_CNT_8);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
            break;
      }

      expected = 0x0000;

      if (!EVt_CONNECTED_TO_TESTER)
          rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Under Flow", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Under Flow", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Under Flow", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Under Flow", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
         case 1:
              expected = 0x010f;	
              break;
         case 2:
              expected = 0x020f;	
              break;
         case 3:
              expected = 0x040f;	
              break;
         case 4:
              expected = 0x080f;	
              break;
         case 5:
              expected = 0x010f;
              break;
         case 6:
              expected = 0x020f;
              break;
         case 7:
              expected = 0x040f;
              break;
         case 8:
              expected = 0x080f;
              break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);



      /* Clear the Under flow error */
      switch (channel) 
      {
        case 1:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x0100);  // clear Over Flow	
            break;
        case 2:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x0200);  // clear Over Flow	
            break;
        case 3:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x0400);  // clear Over Flow	
            break;
        case 4:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT, 0x0800);  // clear Over Flow	
            break;
        case 5:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x0100);  // clear Over Flow
            break;
        case 6:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x0200);  // clear Over Flow
            break;
        case 7:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x0400);  // clear Over Flow
            break;
        case 8:
            qfvi->WriteRegister (slot, QFVI_FIFO_STAT_85, 0x0800);  // clear Over Flow
            break;
      }


	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO

      /* check fifo sample count = 0 */
      switch (channel) 
      {
        case 1:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Underflow clear", QFVI_FIFO_SMPL_CNT_1);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
            break;
        case 2:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Underflow clear", QFVI_FIFO_SMPL_CNT_2);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
            break;
        case 3:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Underflow clear", QFVI_FIFO_SMPL_CNT_3);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
            break;
        case 4:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Underflow clear", QFVI_FIFO_SMPL_CNT_4);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
            break;
        case 5:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Underflow clear", QFVI_FIFO_SMPL_CNT_5);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
            break;
        case 6:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Underflow clear", QFVI_FIFO_SMPL_CNT_6);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
            break;
        case 7:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Underflow clear", QFVI_FIFO_SMPL_CNT_7);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
            break;
        case 8:
            snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Underflow clear", QFVI_FIFO_SMPL_CNT_8);
            qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
            break;
      }

      expected = 0x0000;

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

      /* check fifo status */
      if (isFPVI == true)
      {
          rdata = FIFO::ReadFifoStat(slot, channel);
          if (channel < 5)
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Under Flow Cleared", QFVI_FIFO_STAT);
          else
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Under Flow Cleared", QFVI_FIFO_STAT_85);
      }
      else
      {
          if (channel < 5)
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT Fifo Under Flow Cleared", QFVI_FIFO_STAT);
          }
          else
          {
              qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 Fifo Under Flow Cleared", QFVI_FIFO_STAT_85);
          }
      }

      switch (channel) 
      {
        case 1:
            expected = 0x000f;	
            break;
        case 2:
            expected = 0x000f;	
            break;
        case 3:
            expected = 0x000f;	
            break;
        case 4:
            expected = 0x000f;	
            break;
        case 5:
            expected = 0x000f;
            break;
        case 6:
            expected = 0x000f;
            break;
        case 7:
            expected = 0x000f;
            break;
        case 8:
            expected = 0x000f;
            break;
      }

      if (!EVt_CONNECTED_TO_TESTER)
         rdata = expected;

      overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                     expected, expected, U_HEX32, "", slot, channel);

  } //channel



  /**************************************************************/
  /* Read board version  to determine the baseline of the board */
  /**************************************************************/

    // Subtest "Fifo Burst Read test" is skipped in FPVI since the QFVI_BST_CNT is no more used in FPVI.
    if (isFPVI == true)
        return overall_result ? CCV_PASSED : CCV_FAILED;

    if (EVt_CONNECTED_TO_TESTER)
      {
        	if (!g_sysPhx)
        	{
              if (qfvi->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK)
                  eeString = eeprom.GetPartNumber();
        	}
        	else
        	{
        		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        		const Core::InstrumentId &instrId(instr->getId());

        		eeprom.SetPartNumber   (instrId.partNum().c_str());
        		eeprom.SetBoardVersion (instrId.variationId().c_str());
        		eeprom.SetBoardRevision(instrId.revisionId().c_str());
        		eeprom.SetSerialNumber (instrId.serialNum().c_str());
        		eeString = eeprom.GetPartNumber();
        	}
      }
    else
          eeString = QFVI_PART_NUMBER_STRING;

	bool	BoardIs1073Bd	= (strcmp(eeString, QFVI_PART_NUMBER_STRING ) == 0) ? true : false;
	bool	BoardIs1603Bd	= (strcmp(eeString, QFVI2_PART_NUMBER_STRING) == 0) ? true : false;
	bool	BoardIs1562Bd	= (strcmp(eeString, QFVIX_PART_NUMBER_STRING) == 0) ? true : false;

	pass_test = BoardIs1073Bd || BoardIs1603Bd || BoardIs1562Bd;

    if (pass_test)
        BOARD_VERSION = atoi(eeprom.GetBoardVersion());
    else 
        BOARD_VERSION = 0;


  if ( BoardIs1603Bd || BoardIs1562Bd || (BOARD_VERSION > 3) || (FactoryTestMode && FactoryBenchTest))
    {

      /*************************************/
      /* Start of FIFO Burst Read testing */
      /*************************************/
      tester->DLogTestSubtitle("qfvi_ck: Fifo Burst Read test");

      for (channel = 1; channel <= maxChannel; channel++)
      {
    
    	  if (channel < 5)
    		  qfvi->WriteRegister (slot, QFVI_CH_CRS, 0x00ff);  // reset FIFO and CPLD
    	  else
    		  qfvi->WriteRegister (slot, QFVI_CH_CRS_H, 0x00ff);  // reset FIFO and CPLD
		qfvi->WaitWithSlotWrite(1000 * 50, slot);
    
          /* check fifo sample count =0 */
          switch (channel) 
          {
            case 1:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after Reset", QFVI_FIFO_SMPL_CNT_1);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                    break;
            case 2:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after Reset", QFVI_FIFO_SMPL_CNT_2);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                    break;
            case 3:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after Reset", QFVI_FIFO_SMPL_CNT_3);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                    break;
            case 4:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after Reset", QFVI_FIFO_SMPL_CNT_4);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                    break;
            case 5:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after Reset", QFVI_FIFO_SMPL_CNT_5);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                    break;
            case 6:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after Reset", QFVI_FIFO_SMPL_CNT_6);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                    break;
            case 7:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after Reset", QFVI_FIFO_SMPL_CNT_7);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                    break;
            case 8:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after Reset", QFVI_FIFO_SMPL_CNT_8);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                    break;
          }
    
          expected = 0x0000;	
    
          if (!EVt_CONNECTED_TO_TESTER)
              rdata = expected;
    
          // Test ID's start over on each channel
          overall_result &= tester->DLog(0, msg, rdata,
                                         expected, expected, U_HEX32, "", slot, channel);
    
    
          /* check fifo status */
          if (channel < 5)
          {
        	  qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after Reset", QFVI_FIFO_STAT);
          }
          else
          {
        	  qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
              snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after Reset", QFVI_FIFO_STAT_85);
          }
    
    
          switch (channel) 
          {
            case 1:
                    expected = 0x000f;	
                    break;
            case 2:
                    expected = 0x000f;	
                    break;
            case 3:
                    expected = 0x000f;	
                    break;
            case 4:
                    expected = 0x000f;	
                    break;
            case 5:
                    expected = 0x000f;
                    break;
            case 6:
                    expected = 0x000f;
                    break;
            case 7:
                    expected = 0x000f;
                    break;
            case 8:
                    expected = 0x000f;
                    break;
          }
    
          if (!EVt_CONNECTED_TO_TESTER)
              rdata = expected;
    
          overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                         expected, expected, U_HEX32, "", slot, channel);
    
    
          for (i = 0, wdata = 0x0 ; i < 8192 ; i++, wdata++)  // address = data 
          {
    
              switch (channel) 
              {
                case 1:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_1, wdata);	
                        break;
                case 2:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_2, wdata);	
                        break;
                case 3:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_3, wdata);	
                        break;
                case 4:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_4, wdata);	
                        break;
                case 5:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_5, wdata);
                        break;
                case 6:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_6, wdata);
                        break;
                case 7:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_7, wdata);
                        break;
                case 8:
                        qfvi->WriteRegister (slot, QFVI_FIFO_CH_8, wdata);
                        break;
              }
    
              StiIDriver::WaitWithSlotWrite (3, slot); // Per Jasmine Yan, must wait 3us for counter to update after each write to FIFO
    
          }
    
	qfvi->WaitWithSlotWrite(1000 * 3, slot); // Per Jasmine Yan, must wait for counter to update after writing to FIFO
    
          /* check fifo sample count = 8191 */
          switch (channel) 
          {
            case 1:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_1 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_1);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_1, &rdata);  // check fifo sample count	
                    break;
            case 2:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_2 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_2);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_2, &rdata);  // check fifo sample count	
                    break;
            case 3:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_3 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_3);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_3, &rdata);  // check fifo sample count	
                    break;
            case 4:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_4 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_4);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_4, &rdata);  // check fifo sample count	
                    break;
            case 5:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_5 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_5);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_5, &rdata);  // check fifo sample count
                    break;
            case 6:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_6 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_6);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_6, &rdata);  // check fifo sample count
                    break;
            case 7:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_7 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_7);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_7, &rdata);  // check fifo sample count
                    break;
            case 8:
                    snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_SMPL_CNT_8 after 8K Write Fifo", QFVI_FIFO_SMPL_CNT_8);
                    qfvi->ReadRegister (slot, QFVI_FIFO_SMPL_CNT_8, &rdata);  // check fifo sample count
                    break;
          }
    
          expected = 0x2000;
    
          if (!EVt_CONNECTED_TO_TESTER)
             rdata = expected;
    
          overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                         expected, expected, U_HEX32, "", slot, channel);
    
          /* check fifo status */
          if (channel < 5)
          {
        	  qfvi->ReadRegister (slot, QFVI_FIFO_STAT, &rdata);  // check fifo status
        	  snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT after 8K Write Fifo", QFVI_FIFO_STAT);
          }
          else
          {
        	  qfvi->ReadRegister (slot, QFVI_FIFO_STAT_85, &rdata);  // check fifo status
        	  snprintf(msg, sizeof(msg), "Addr 0x%x, QFVI_FIFO_STAT_85 after 8K Write Fifo", QFVI_FIFO_STAT_85);
          }
    
          switch (channel) 
          {
            case 1:
                    expected = 0x001e;	
                    break;
            case 2:
                    expected = 0x002d;	
                    break;
            case 3:
                    expected = 0x004b;	
                    break;
            case 4:
                    expected = 0x0087;	
                    break;
            case 5:
                    expected = 0x001e;
                    break;
            case 6:
                    expected = 0x002d;
                    break;
            case 7:
                    expected = 0x004b;
                    break;
            case 8:
                    expected = 0x0087;
                    break;
          }
    
          if (!EVt_CONNECTED_TO_TESTER)
             rdata = expected;
    
          overall_result &= tester->DLog(AUTONUM, msg, rdata,
                                         expected, expected, U_HEX32, "", slot, channel);
    
          snprintf(msg, sizeof(msg), "FIFO Burst Read after 8K Write");
    
          burst_samples = 8192;
    
          switch (channel) 
          {
            case 1:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_1, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_1, burst_samples, burst_results);  
                    break;
            case 2:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_2, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_2, burst_samples, burst_results);  
                    break;
            case 3:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_3, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_3, burst_samples, burst_results);  
                    break;
            case 4:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_4, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_4, burst_samples, burst_results);  
                    break;
            case 5:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_5, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_5, burst_samples, burst_results);
                    break;
            case 6:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_6, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_6, burst_samples, burst_results);
                    break;
            case 7:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_7, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_7, burst_samples, burst_results);
                    break;
            case 8:
                    qfvi->WriteRegister (slot, QFVI_BST_CNT_8, burst_samples);
                    burst_read_status = qfvi->ReadBurst(slot, QFVI_FIFO_8, burst_samples, burst_results);
                    break;
          }
    
          /****************************************************************/
          /*  if burst_read_status = FALSE, the Burst read is ok          */
          /*  if burst_read_status = TRUE , the Burst read has a failure  */
          /****************************************************************/
    
          if (burst_read_status)
            {
    
              /* Datalog burst read data */
    
              for (i = 0, wdata = 0x0 ; i < burst_samples ; i++, wdata++)  // address = data 
              {
                  snprintf(msg, sizeof(msg), "Addr 0x%x, FIFO Burst Read data Error", wdata);
    
                  if (!EVt_CONNECTED_TO_TESTER)
                     burst_results[i] = wdata;
    
                  // SPR 126072:  datalog unconditionally
                  {
                      overall_result &= tester->DLog(AUTONUM, msg, burst_results[i],
                                                     wdata, wdata, U_HEX32, "", slot, channel);
                  }
              }
    
            }
        
          if (!EVt_CONNECTED_TO_TESTER)
             burst_read_status = FALSE;
        
          overall_result &= tester->DLog(AUTONUM, msg, burst_read_status,
                                         FALSE, FALSE, U_INT, "", slot, channel);
    
      } //channel

    } //FactoryTestMode && FactoryBenchTest


    return overall_result ? CCV_PASSED : CCV_FAILED;

} // FifoTest(Slot)*/

