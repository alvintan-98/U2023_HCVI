//******************************************************************************
//
//  Module : DiagnosticRegisterTest.cxx
//  Purpose: Source file for DiagnosticRegisterTest
//
// Revision history:
//
// 2011-06-22 vkurkchi   Spr 135749 test_method to testscape refactor
// 2011-04-19 armkhach   Spr 134812 Converted from DiagCriteria to tester->DLog()
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

extern bool g_sysPhx;

bool WalkingOneRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset, bool firstTestID = false);
bool WalkingZeroRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset);
bool ReadRegTest (UINT slot, const char* reg_name, WORD addr, WORD expected, bool firstTestID = false);
bool InitializeRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results);
bool BoardResetRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results);
bool CpldWalkingOneRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset);
bool CpldWalkingZeroRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset);
bool CpldInitializeRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results);
bool CpldBoardResetRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results);

//------------------------------------------------------------------------------
CCV_STATE DiagnosticRegisterTest( UINT slot )
{
  char msg[512];
  STEPREG wdata, rdata, fpga_rev;
  bool overall_result = true;

  /* Get the OP variables */
  Get_OptoolModVars();

  tester->DLogTestTitle("qfvi_ck: Diagnostic_Register_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
  qfvi->BoardInit (slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  if (FactoryTestMode && FactoryBenchTest)
  {
      /**********************************************/
      /* Initialize board and check Registers values */
      /**********************************************/

      tester->DLogTestSubtitle("qfvi_ck: Initialize board and check Registers values");

      qfvi->BoardInit (slot);
    qfvi-> UseCalibrationBus(slot);
      qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0001 ); /*  TEMPORARY BOARD SET UNTIL DRIVER IS WORKING*/
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

      // Read FPGA REV and use it to test registers that changed per firmware changes
      qfvi->ReadRegister (slot, QFVI_BDEEPROM, &fpga_rev);
      fpga_rev = (fpga_rev >> 8) & 0x00ff;

      if (g_sysPhx)
    	  rdata = 0x61a;
      else
    	  rdata = 0x0431;

      /* QFVI_BDID Register, Address 0x0000 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BDID", QFVI_BDID);
      overall_result &= ReadRegTest (slot, msg, QFVI_BDID, rdata, true);

      if (fpga_rev == 7)
          rdata = 0x0700;  //Rev 07
      else if (fpga_rev == 8)
          rdata = 0x0800;  //Rev 08
      else if (fpga_rev == 10)
          rdata = 0x0a00; //Rev 0a (10)
      else if (fpga_rev == 11)
          rdata = 0x0b00; //Rev 0b (11)
      else
          rdata = 0xff00;

      qfvi->ReadRegister (slot, QFVI_BDEEPROM, &rdata); // added just until Firmware not 100%

      /* QFVI_BDEEPROM Register, Address 0x0001 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BDEEPROM", QFVI_BDEEPROM);
      overall_result &= ReadRegTest (slot, msg, QFVI_BDEEPROM, rdata);

      rdata = 0x0054;

      /* QFVI_BRD_CRS Register, Address 0x0009 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BRD_CRS", QFVI_BRD_CRS);
      overall_result &= ReadRegTest (slot, msg, QFVI_BRD_CRS, rdata);
      if (g_sysPhx)
      {
          /* QFVI_BRD_CRS_A Register, Address 0x0109 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BRD_CRS_A", QFVI_BRD_CRS_A);
          overall_result &= ReadRegTest (slot, msg, QFVI_BRD_CRS_A, rdata);
      }
      if (fpga_rev == 7) 
          rdata = 0xdead; //Rev 07
      else if (fpga_rev == 8)
          rdata = 0x0000; //Rev 08
      else
          rdata = 0x0000;

      /* QFVI_CH_CRS Register, Address 0x000A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CH_CRS", QFVI_CH_CRS);
      overall_result &= ReadRegTest (slot, msg, QFVI_CH_CRS, rdata);
      if (g_sysPhx)
      {
          /* QFVI_CH_CRS_H Register, Address 0x010A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CH_CRS_H", QFVI_CH_CRS_H);
          overall_result &= ReadRegTest (slot, msg, QFVI_CH_CRS_H, rdata);
      }

      rdata = 0x0000;

      /* QFVI_GATE_ON Register, Address 0x000B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_ON", QFVI_GATE_ON);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_ON, rdata);
      if (g_sysPhx)
      {
          /* QFVI_GATE_ON_A Register, Address 0x010B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_ON_A", QFVI_GATE_ON_A);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_ON_A, rdata);
      }

      rdata = 0x0000;

      /* QFVI_SYNC_DRV Register, Address 0x000C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_SYNC_DRV", QFVI_SYNC_DRV);
      overall_result &= ReadRegTest (slot, msg, QFVI_SYNC_DRV, rdata);

      rdata = 0x0000;

      /* QFVI_SYNC_RCV Register, Address 0x000D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_SYNC_RCV", QFVI_SYNC_RCV);
      overall_result &= ReadRegTest (slot, msg, QFVI_SYNC_RCV, rdata);

      rdata = 0x0000;

      /* QFVI_SYNC_TEST Register, Address 0x000E */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_SYNC_TEST", QFVI_SYNC_TEST);
      overall_result &= ReadRegTest (slot, msg, QFVI_SYNC_TEST, rdata);

      rdata = 0xffff;

      /* QFVI_SYNC_READ Register, Address 0x000F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_SYNC_READ", QFVI_SYNC_READ);
      overall_result &= ReadRegTest (slot, msg, QFVI_SYNC_READ, rdata);

      rdata = 0x0000;

      /* QFVI_RAIL_MISC_1 Register, Address 0x0050 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RAIL_MISC_1", QFVI_RAIL_MISC_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_RAIL_MISC_1, rdata);

      rdata = 0x0000;

      /* QFVI_RAIL_MISC_2 Register, Address 0x0051 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RAIL_MISC_2", QFVI_RAIL_MISC_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_RAIL_MISC_2, rdata);

      rdata = 0x0000;

      /* QFVI_RAIL_MISC_3 Register, Address 0x0052 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RAIL_MISC_3", QFVI_RAIL_MISC_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_RAIL_MISC_3, rdata);

      rdata = 0x0000;

      /* QFVI_RAIL_MISC_4 Register, Address 0x0053 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RAIL_MISC_4", QFVI_RAIL_MISC_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_RAIL_MISC_4, rdata);

      rdata = 0x0f00;

      /* QFVI_RDAC_DATA_1 Register, Address 0x0054 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RDAC_DATA_1", QFVI_RDAC_DATA_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_RDAC_DATA_1, rdata);

      rdata = 0x0f00;

      /* QFVI_RDAC_DATA_2 Register, Address 0x0055 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RDAC_DATA_2", QFVI_RDAC_DATA_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_RDAC_DATA_2, rdata);

      rdata = 0x0f00;

      /* QFVI_RDAC_DATA_3 Register, Address 0x0056 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RDAC_DATA_3", QFVI_RDAC_DATA_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_RDAC_DATA_3, rdata);

      rdata = 0x0f00;

      /* QFVI_RDAC_DATA_4 Register, Address 0x0057 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RDAC_DATA_4", QFVI_RDAC_DATA_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_RDAC_DATA_4, rdata);

      rdata = 0x0500;

      /* QFVI_RLY_1 Register, Address 0x005A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_1", QFVI_RLY_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_RLY_1, rdata);

      rdata = 0x0500;

      /* QFVI_RLY_2 Register, Address 0x005B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_2", QFVI_RLY_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_RLY_2, rdata);

      rdata = 0x0500;

      /* QFVI_RLY_3 Register, Address 0x005C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_3", QFVI_RLY_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_RLY_3, rdata);

      rdata = 0x0500;

      /* QFVI_RLY_4 Register, Address 0x005D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_4", QFVI_RLY_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_RLY_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0100;

          /* QFVI_RLY_4 Register, Address 0x015A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_5", QFVI_RLY_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_RLY_5, rdata);

          rdata = 0x0100;

          /* QFVI_RLY_6 Register, Address 0x015B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_6", QFVI_RLY_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_RLY_6, rdata);

          rdata = 0x0100;

          /* QFVI_RLY_7 Register, Address 0x015C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_7", QFVI_RLY_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_RLY_7, rdata);

          rdata = 0x0100;

          /* QFVI_RLY_8 Register, Address 0x015D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_8", QFVI_RLY_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_RLY_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_RLY_CAL_I Register, Address 0x005E */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_CAL_I", QFVI_RLY_CAL_I);
      overall_result &= ReadRegTest (slot, msg, QFVI_RLY_CAL_I, rdata);

      if (g_sysPhx)
      {
          /* QFVI_RLY_CAL_I_H Register, Address 0x015E */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_RLY_CAL_I_H", QFVI_RLY_CAL_I_H);
          overall_result &= ReadRegTest (slot, msg, QFVI_RLY_CAL_I_H, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MSMPL_SHADOW_1 Register, Address 0x0060 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_1", QFVI_MSMPL_SHADOW_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_1, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_SHADOW_2 Register, Address 0x0061 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_2", QFVI_MSMPL_SHADOW_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_2, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_SHADOW_3 Register, Address 0x0062 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_3", QFVI_MSMPL_SHADOW_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_3, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_SHADOW_4 Register, Address 0x0063 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_4", QFVI_MSMPL_SHADOW_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MSMPL_SHADOW_5 Register, Address 0x0160 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_5", QFVI_MSMPL_SHADOW_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_5, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_SHADOW_6 Register, Address 0x0161 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_6", QFVI_MSMPL_SHADOW_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_6, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_SHADOW_7 Register, Address 0x0162 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_7", QFVI_MSMPL_SHADOW_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_7, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_SHADOW_8 Register, Address 0x0163 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_SHADOW_8", QFVI_MSMPL_SHADOW_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_MSMPL_SHADOW_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_FIFO_SMPL_CNT_1 Register, Address 0x0064 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_1", QFVI_FIFO_SMPL_CNT_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_1, rdata);

      rdata = 0x0000;

      /* QFVI_FIFO_SMPL_CNT_2 Register, Address 0x0065 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_2", QFVI_FIFO_SMPL_CNT_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_2, rdata);

      rdata = 0x0000;

      /* QFVI_FIFO_SMPL_CNT_3 Register, Address 0x0066 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_3", QFVI_FIFO_SMPL_CNT_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_3, rdata);

      rdata = 0x0000;

      /* QFVI_FIFO_SMPL_CNT_4 Register, Address 0x0067 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_4", QFVI_FIFO_SMPL_CNT_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_FIFO_SMPL_CNT_5 Register, Address 0x0164 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_5", QFVI_FIFO_SMPL_CNT_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_5, rdata);

          rdata = 0x0000;

          /* QFVI_FIFO_SMPL_CNT_6 Register, Address 0x0165 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_6", QFVI_FIFO_SMPL_CNT_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_6, rdata);

          rdata = 0x0000;

          /* QFVI_FIFO_SMPL_CNT_7 Register, Address 0x0166 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_7", QFVI_FIFO_SMPL_CNT_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_7, rdata);

          rdata = 0x0000;

          /* QFVI_FIFO_SMPL_CNT_8 Register, Address 0x0167 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_SMPL_CNT_8", QFVI_FIFO_SMPL_CNT_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_SMPL_CNT_8, rdata);
      }

      rdata = 0xdeaf;

      /* QFVI_FIFO_1 Register, Address 0x0068 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_1", QFVI_FIFO_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_1, rdata);

      rdata = 0xdeaf;

      /* QFVI_FIFO_2 Register, Address 0x0069 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_2", QFVI_FIFO_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_2, rdata);

      rdata = 0xdeaf;

      /* QFVI_FIFO_3 Register, Address 0x006A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_3", QFVI_FIFO_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_3, rdata);

      rdata = 0xdeaf;

      /* QFVI_FIFO_4 Register, Address 0x006B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_4", QFVI_FIFO_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0xdeaf;

          /* QFVI_FIFO_5 Register, Address 0x0168 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_5", QFVI_FIFO_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_5, rdata);

          rdata = 0xdeaf;

          /* QFVI_FIFO_6 Register, Address 0x0169 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_6", QFVI_FIFO_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_6, rdata);

          rdata = 0xdeaf;

          /* QFVI_FIFO_7 Register, Address 0x016A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_7", QFVI_FIFO_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_7, rdata);

          rdata = 0xdeaf;

          /* QFVI_FIFO_8 Register, Address 0x016B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_8", QFVI_FIFO_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_BST_CNT_1 Register, Address 0x006C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_1", QFVI_BST_CNT_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_1, rdata);

      rdata = 0x0000;

      /* QFVI_BST_CNT_2 Register, Address 0x006D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_2", QFVI_BST_CNT_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_2, rdata);

      rdata = 0x0000;

      /* QFVI_BST_CNT_3 Register, Address 0x006E */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_3", QFVI_BST_CNT_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_3, rdata);

      rdata = 0x0000;

      /* QFVI_BST_CNT_4 Register, Address 0x006F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_4", QFVI_BST_CNT_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_BST_CNT_5 Register, Address 0x016C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_5", QFVI_BST_CNT_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_5, rdata);

          rdata = 0x0000;

          /* QFVI_BST_CNT_6 Register, Address 0x016D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_6", QFVI_BST_CNT_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_6, rdata);

          rdata = 0x0000;

          /* QFVI_BST_CNT_7 Register, Address 0x016E */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_7", QFVI_BST_CNT_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_7, rdata);

          rdata = 0x0000;

          /* QFVI_BST_CNT_8 Register, Address 0x016F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_BST_CNT_8", QFVI_BST_CNT_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_BST_CNT_8, rdata);
      }

      rdata = 0x0f0f;

      /* QFVI_FIFO_STAT Register, Address 0x0070 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_STAT", QFVI_FIFO_STAT);
      overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_STAT, rdata);

      if (g_sysPhx)
      {
          /* QFVI_FIFO_STAT_85 Register, Address 0x0170 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_STAT_85", QFVI_FIFO_STAT_85);
          overall_result &= ReadRegTest (slot, msg, QFVI_FIFO_STAT_85, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MEAS_GATE_1 Register, Address 0x0074 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_1", QFVI_MEAS_GATE_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_1, rdata);

      rdata = 0x0000;

      /* QFVI_MEAS_GATE_2 Register, Address 0x0075 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_2", QFVI_MEAS_GATE_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_2, rdata);

      rdata = 0x0000;

      /* QFVI_MEAS_GATE_3 Register, Address 0x0076 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_3", QFVI_MEAS_GATE_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_3, rdata);

      rdata = 0x0000;

      /* QFVI_MEAS_GATE_4 Register, Address 0x0077 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_4", QFVI_MEAS_GATE_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MEAS_GATE_5 Register, Address 0x0174 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_5", QFVI_MEAS_GATE_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_5, rdata);

          rdata = 0x0000;

          /* QFVI_MEAS_GATE_6 Register, Address 0x0175 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_6", QFVI_MEAS_GATE_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_6, rdata);

          rdata = 0x0000;

          /* QFVI_MEAS_GATE_7 Register, Address 0x0176 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_7", QFVI_MEAS_GATE_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_7, rdata);

          rdata = 0x0000;

          /* QFVI_MEAS_GATE_8 Register, Address 0x0177 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MEAS_GATE_8", QFVI_MEAS_GATE_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_MEAS_GATE_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_GATE_TIME_LO_1 Register, Address 0x0078 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_1", QFVI_GATE_TIME_LO_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_1, rdata);

      rdata = 0x0000;

      /* QFVI_GATE_TIME_LO_2 Register, Address 0x0079 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_2", QFVI_GATE_TIME_LO_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_2, rdata);

      rdata = 0x0000;

      /* QFVI_GATE_TIME_LO_3 Register, Address 0x007A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_3", QFVI_GATE_TIME_LO_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_3, rdata);

      rdata = 0x0000;

      /* QFVI_GATE_TIME_LO_4 Register, Address 0x007B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_4", QFVI_GATE_TIME_LO_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_GATE_TIME_LO_5 Register, Address 0x0178 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_5", QFVI_GATE_TIME_LO_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_5, rdata);

          rdata = 0x0000;

          /* QFVI_GATE_TIME_LO_6 Register, Address 0x0179 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_6", QFVI_GATE_TIME_LO_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_6, rdata);

          rdata = 0x0000;

          /* QFVI_GATE_TIME_LO_7 Register, Address 0x017A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_7", QFVI_GATE_TIME_LO_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_3, rdata);

          rdata = 0x0000;

          /* QFVI_GATE_TIME_LO_8 Register, Address 0x017B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_LO_8", QFVI_GATE_TIME_LO_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_LO_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_GATE_TIME_HI_1 Register, Address 0x007C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_1", QFVI_GATE_TIME_HI_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_1, rdata);

      rdata = 0x0000;

      /* QFVI_GATE_TIME_HI_2 Register, Address 0x007D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_2", QFVI_GATE_TIME_HI_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_2, rdata);

      rdata = 0x0000;

      /* QFVI_GATE_TIME_HI_3 Register, Address 0x007E */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_3", QFVI_GATE_TIME_HI_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_3, rdata);

      rdata = 0x0000;

      /* QFVI_GATE_TIME_HI_4 Register, Address 0x007F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_4", QFVI_GATE_TIME_HI_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_GATE_TIME_HI_5 Register, Address 0x017C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_5", QFVI_GATE_TIME_HI_5);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_5, rdata);

          rdata = 0x0000;

          /* QFVI_GATE_TIME_HI_6 Register, Address 0x017D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_6", QFVI_GATE_TIME_HI_6);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_6, rdata);

          rdata = 0x0000;

          /* QFVI_GATE_TIME_HI_7 Register, Address 0x017E */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_7", QFVI_GATE_TIME_HI_7);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_7, rdata);

          rdata = 0x0000;

          /* QFVI_GATE_TIME_HI_8 Register, Address 0x017F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_TIME_HI_8", QFVI_GATE_TIME_HI_8);
          overall_result &= ReadRegTest (slot, msg, QFVI_GATE_TIME_HI_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_TEST_REG Register, Address 0x008E */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG", QFVI_TEST_REG);
      overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, rdata);

      rdata = 0x0deb;

      /* QFVI_ANY_REG Register, Address 0x008F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_ANY_REG", QFVI_ANY_REG);
      overall_result &= ReadRegTest (slot, msg, QFVI_ANY_REG, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_0 Register, Address 0x0090 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_0", QFVI_DEBUG_REG_0);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_0, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_1 Register, Address 0x0091 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_1", QFVI_DEBUG_REG_1);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_1, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_2 Register, Address 0x0092 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_2", QFVI_DEBUG_REG_2);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_2, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_3 Register, Address 0x0093 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_3", QFVI_DEBUG_REG_3);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_3, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_4 Register, Address 0x0094 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_4", QFVI_DEBUG_REG_4);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_4, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_5 Register, Address 0x0095 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_5", QFVI_DEBUG_REG_5);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_5, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_6 Register, Address 0x0096 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_6", QFVI_DEBUG_REG_6);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_6, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_7 Register, Address 0x0097 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_7", QFVI_DEBUG_REG_7);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_7, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_8 Register, Address 0x0098 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_8", QFVI_DEBUG_REG_8);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_8, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_9 Register, Address 0x0099 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_9", QFVI_DEBUG_REG_9);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_9, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_A Register, Address 0x009A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_A", QFVI_DEBUG_REG_A);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_A, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_B Register, Address 0x009B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_B", QFVI_DEBUG_REG_B);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_B, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_C Register, Address 0x009C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_C", QFVI_DEBUG_REG_C);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_C, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_D Register, Address 0x009D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_D", QFVI_DEBUG_REG_D);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_D, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_E Register, Address 0x009E */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_E", QFVI_DEBUG_REG_E);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_E, rdata);

      rdata = 0x0000;

      /* QFVI_DEBUG_REG_F Register, Address 0x009F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_F", QFVI_DEBUG_REG_F);
      overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_F, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_DEBUG_REG_40 Register, Address 0x0190 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_40", QFVI_DEBUG_REG_40);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_40, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_41 Register, Address 0x0191 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_41", QFVI_DEBUG_REG_41);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_41, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_42 Register, Address 0x0192 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_42", QFVI_DEBUG_REG_42);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_42, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_43 Register, Address 0x0193 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_43", QFVI_DEBUG_REG_43);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_43, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_50 Register, Address 0x0194 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_50", QFVI_DEBUG_REG_50);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_5, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_51 Register, Address 0x0195 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_51", QFVI_DEBUG_REG_51);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_51, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_52 Register, Address 0x0196 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_52", QFVI_DEBUG_REG_52);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_52, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_53 Register, Address 0x0197 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_53", QFVI_DEBUG_REG_53);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_53, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_60 Register, Address 0x0198 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_60", QFVI_DEBUG_REG_60);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_60, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_61 Register, Address 0x0199 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_61", QFVI_DEBUG_REG_61);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_61, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_62 Register, Address 0x019A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_62", QFVI_DEBUG_REG_62);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_62, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_63 Register, Address 0x019B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_63", QFVI_DEBUG_REG_63);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_63, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_70 Register, Address 0x019C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_70", QFVI_DEBUG_REG_70);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_70, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_71 Register, Address 0x019D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_71", QFVI_DEBUG_REG_71);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_71, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_72 Register, Address 0x019E */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_72", QFVI_DEBUG_REG_72);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_72, rdata);

          rdata = 0x0000;

          /* QFVI_DEBUG_REG_F73 Register, Address 0x019F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_DEBUG_REG_73", QFVI_DEBUG_REG_73);
          overall_result &= ReadRegTest (slot, msg, QFVI_DEBUG_REG_73, rdata);
      }

      if (fpga_rev == 7) 
          rdata = 0x0006; // CPLD Rev 06
      else if (fpga_rev == 8)
          rdata = 0x0007; // CPLD Rev 07
      else if (fpga_rev == 10)
          rdata = 0x0000a; // CPLD Rev 10
      else if (fpga_rev == 11)
          rdata = 0x0000b; // CPLD Rev 11
      else
          rdata = 0x00ff;

      qfvi->ReadRegister (slot, QFVI_REV_1, &rdata); // added just until Firmware not 100%
      qfvi->ReadRegister (slot, QFVI_REV_1, &rdata); // added just until Firmware not 100%

      /* QFVI_REV_1 Register, Address 0x0010 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_1", QFVI_REV_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_1, rdata);

      qfvi->ReadRegister (slot, QFVI_REV_2, &rdata); // added just until Firmware not 100%
      qfvi->ReadRegister (slot, QFVI_REV_2, &rdata); // added just until Firmware not 100%

      /* QFVI_REV_2 Register, Address 0x0020 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_2", QFVI_REV_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_2, rdata);

      qfvi->ReadRegister (slot, QFVI_REV_3, &rdata); // added just until Firmware not 100%
      qfvi->ReadRegister (slot, QFVI_REV_3, &rdata); // added just until Firmware not 100%

      /* QFVI_REV_3 Register, Address 0x0030 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_3", QFVI_REV_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_3, rdata);

      qfvi->ReadRegister (slot, QFVI_REV_4, &rdata); // added just until Firmware not 100%
      qfvi->ReadRegister (slot, QFVI_REV_4, &rdata); // added just until Firmware not 100%

      /* QFVI_REV_4 Register, Address 0x0040 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_4", QFVI_REV_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_4, rdata);

      if (g_sysPhx)
      {
          qfvi->ReadRegister (slot, QFVI_REV_5, &rdata); // added just until Firmware not 100%
          qfvi->ReadRegister (slot, QFVI_REV_5, &rdata); // added just until Firmware not 100%

          /* QFVI_REV_5 Register, Address 0x0110 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_5", QFVI_REV_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_5, rdata);

          qfvi->ReadRegister (slot, QFVI_REV_6, &rdata); // added just until Firmware not 100%
          qfvi->ReadRegister (slot, QFVI_REV_6, &rdata); // added just until Firmware not 100%

          /* QFVI_REV_6 Register, Address 0x0120 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_6", QFVI_REV_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_6, rdata);

          qfvi->ReadRegister (slot, QFVI_REV_7, &rdata); // added just until Firmware not 100%
          qfvi->ReadRegister (slot, QFVI_REV_7, &rdata); // added just until Firmware not 100%

          /* QFVI_REV_7 Register, Address 0x0130 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_7", QFVI_REV_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_7, rdata);

          qfvi->ReadRegister (slot, QFVI_REV_8, &rdata); // added just until Firmware not 100%
          qfvi->ReadRegister (slot, QFVI_REV_8, &rdata); // added just until Firmware not 100%

          /* QFVI_REV_8 Register, Address 0x0140 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_REV_8", QFVI_REV_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_REV_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_CSR1_1 Register, Address 0x0011 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_1", QFVI_CSR1_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_1, rdata);

      rdata = 0x0000;

      /* QFVI_CSR1_2 Register, Address 0x0021 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_2", QFVI_CSR1_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_2, rdata);

      rdata = 0x0000;

      /* QFVI_CSR1_3 Register, Address 0x0031 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_3", QFVI_CSR1_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_3, rdata);

      rdata = 0x0000;

      /* QFVI_CSR1_4 Register, Address 0x0041 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_4", QFVI_CSR1_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_CSR1_5 Register, Address 0x0111 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_5", QFVI_CSR1_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_5, rdata);

          rdata = 0x0000;

          /* QFVI_CSR1_6 Register, Address 0x0121 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_6", QFVI_CSR1_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_6, rdata);

          rdata = 0x0000;

          /* QFVI_CSR1_7 Register, Address 0x0131 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_7", QFVI_CSR1_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_7, rdata);

          rdata = 0x0000;

          /* QFVI_CSR1_8 Register, Address 0x0141 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR1_8", QFVI_CSR1_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR1_8, rdata);
      }

      rdata = 0x1001;

      /* QFVI_CSR2_1 Register, Address 0x0012 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_1", QFVI_CSR2_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_1, rdata);

      rdata = 0x1001;

      /* QFVI_CSR2_2 Register, Address 0x0022 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_2", QFVI_CSR2_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_2, rdata);

      rdata = 0x1001;

      /* QFVI_CSR2_3 Register, Address 0x0032 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_3", QFVI_CSR2_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_3, rdata);

      rdata = 0x1001;

      /* QFVI_CSR2_4 Register, Address 0x0042 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_4", QFVI_CSR2_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x1001;

          /* QFVI_CSR2_5 Register, Address 0x0112 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_5", QFVI_CSR2_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_5, rdata);

          rdata = 0x1001;

          /* QFVI_CSR2_6 Register, Address 0x0122 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_6", QFVI_CSR2_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_6, rdata);

          rdata = 0x1001;

          /* QFVI_CSR2_7 Register, Address 0x0132 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_7", QFVI_CSR2_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_7, rdata);

          rdata = 0x1001;

          /* QFVI_CSR2_8 Register, Address 0x0142 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CSR2_8", QFVI_CSR2_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CSR2_8, rdata);
      }

      rdata = 0x0300;

      /* QFVI_FMODE_1 Register, Address 0x0013 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_1", QFVI_FMODE_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_1, rdata);

      rdata = 0x0300;

      /* QFVI_FMODE_2 Register, Address 0x0023 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_2", QFVI_FMODE_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_2, rdata);

      rdata = 0x0300;

      /* QFVI_FMODE_3 Register, Address 0x0033 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_3", QFVI_FMODE_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_3, rdata);

      rdata = 0x0300;

      /* QFVI_FMODE_4 Register, Address 0x0043 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_4", QFVI_FMODE_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0300;

          /* QFVI_FMODE_5 Register, Address 0x0113 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_5", QFVI_FMODE_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_5, rdata);

          rdata = 0x0300;

          /* QFVI_FMODE_6 Register, Address 0x0123 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_6", QFVI_FMODE_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_6, rdata);

          rdata = 0x0300;

          /* QFVI_FMODE_7 Register, Address 0x0133 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_7", QFVI_FMODE_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_7, rdata);

          rdata = 0x0300;

          /* QFVI_FMODE_8 Register, Address 0x0143 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FMODE_8", QFVI_FMODE_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FMODE_8, rdata);
      }

      rdata = 0x8000;

      /* QFVI_FDAC_1 Register, Address 0x0014 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_1", QFVI_FDAC_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_1, rdata);

      rdata = 0x8000;

      /* QFVI_FDAC_2 Register, Address 0x0024 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_2", QFVI_FDAC_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_2, rdata);

      rdata = 0x8000;

      /* QFVI_FDAC_3 Register, Address 0x0034 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_3", QFVI_FDAC_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_3, rdata);

      rdata = 0x8000;

      /* QFVI_FDAC_4 Register, Address 0x0044 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_4", QFVI_FDAC_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x8000;

          /* QFVI_FDAC_5 Register, Address 0x0114 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_5", QFVI_FDAC_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_5, rdata);

          rdata = 0x8000;

          /* QFVI_FDAC_6 Register, Address 0x0124 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_6", QFVI_FDAC_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_6, rdata);

          rdata = 0x8000;

          /* QFVI_FDAC_7 Register, Address 0x0134 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_7", QFVI_FDAC_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_7, rdata);

          rdata = 0x8000;

          /* QFVI_FDAC_8 Register, Address 0x0144 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FDAC_8", QFVI_FDAC_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FDAC_8, rdata);
      }

      rdata = 0x8000;

      /* QFVI_GDAC_1 Register, Address 0x0015 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_1", QFVI_GDAC_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_1, rdata);

      rdata = 0x8000;

      /* QFVI_GDAC_2 Register, Address 0x0025 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_2", QFVI_GDAC_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_2, rdata);

      rdata = 0x8000;

      /* QFVI_GDAC_3 Register, Address 0x0035 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_3", QFVI_GDAC_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_3, rdata);

      rdata = 0x8000;

      /* QFVI_GDAC_4 Register, Address 0x0045 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_4", QFVI_GDAC_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x8000;

          /* QFVI_GDAC_5 Register, Address 0x0115 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_5", QFVI_GDAC_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_5, rdata);

          rdata = 0x8000;

          /* QFVI_GDAC_6 Register, Address 0x0125 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_6", QFVI_GDAC_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_6, rdata);

          rdata = 0x8000;

          /* QFVI_GDAC_7 Register, Address 0x0135 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_7", QFVI_GDAC_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_7, rdata);

          rdata = 0x8000;

          /* QFVI_GDAC_8 Register, Address 0x0145 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GDAC_8", QFVI_GDAC_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GDAC_8, rdata);
      }

      rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

      /* QFVI_CDAC_1 Register, Address 0x0016 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_1", QFVI_CDAC_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_1, rdata);

      rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

      /* QFVI_CDAC_2 Register, Address 0x0026 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_2", QFVI_CDAC_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_2, rdata);

      rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

      /* QFVI_CDAC_3 Register, Address 0x0036 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_3", QFVI_CDAC_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_3, rdata);

      rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

      /* QFVI_CDAC_4 Register, Address 0x0046 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_4", QFVI_CDAC_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

          /* QFVI_CDAC_5 Register, Address 0x0116 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_5", QFVI_CDAC_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_5, rdata);

          rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

          /* QFVI_CDAC_6 Register, Address 0x0126 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_6", QFVI_CDAC_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_6, rdata);

          rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

          /* QFVI_CDAC_7 Register, Address 0x0136 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_7", QFVI_CDAC_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_7, rdata);

          rdata = 0x0000; //Was 0x0f00 on CPLD Rev5 and below

          /* QFVI_CDAC_8 Register, Address 0x0146 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_CDAC_8", QFVI_CDAC_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_CDAC_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MMODE_1 Register, Address 0x0017 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_1", QFVI_MMODE_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_1, rdata);

      rdata = 0x0000;

      /* QFVI_MMODE_2 Register, Address 0x0027 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_2", QFVI_MMODE_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_2, rdata);

      rdata = 0x0000;

      /* QFVI_MMODE_3 Register, Address 0x0037 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_3", QFVI_MMODE_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_3, rdata);

      rdata = 0x0000;

      /* QFVI_MMODE_4 Register, Address 0x0047 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_4", QFVI_MMODE_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MMODE_5 Register, Address 0x0117 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_5", QFVI_MMODE_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_5, rdata);

          rdata = 0x0000;

          /* QFVI_MMODE_6 Register, Address 0x0127 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_6", QFVI_MMODE_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_6, rdata);

          rdata = 0x0000;

          /* QFVI_MMODE_7 Register, Address 0x0137 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_7", QFVI_MMODE_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_7, rdata);

          rdata = 0x0000;

          /* QFVI_MMODE_8 Register, Address 0x0147 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MMODE_8", QFVI_MMODE_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MMODE_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MSMPL_1 Register, Address 0x0018 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_1", QFVI_MSMPL_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_1, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_2 Register, Address 0x0028 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_2", QFVI_MSMPL_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_2, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_3 Register, Address 0x0038 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_3", QFVI_MSMPL_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_3, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_4 Register, Address 0x0048 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_4", QFVI_MSMPL_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MSMPL_5 Register, Address 0x0118 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_5", QFVI_MSMPL_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_5, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_6 Register, Address 0x0128 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_6", QFVI_MSMPL_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_6, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_7 Register, Address 0x0138 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_7", QFVI_MSMPL_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_7, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_8 Register, Address 0x0148 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_8", QFVI_MSMPL_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MDLY_1 Register, Address 0x0019 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_1", QFVI_MDLY_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_1, rdata);

      rdata = 0x0000;

      /* QFVI_MDLY_2 Register, Address 0x0029 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_2", QFVI_MDLY_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_2, rdata);

      rdata = 0x0000;

      /* QFVI_MDLY_3 Register, Address 0x0039 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_3", QFVI_MDLY_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_3, rdata);

      rdata = 0x0000;

      /* QFVI_MDLY_4 Register, Address 0x0049 */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_4", QFVI_MDLY_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MDLY_5 Register, Address 0x0119 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_5", QFVI_MDLY_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_5, rdata);

          rdata = 0x0000;

          /* QFVI_MDLY_6 Register, Address 0x0129 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_6", QFVI_MDLY_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_6, rdata);

          rdata = 0x0000;

          /* QFVI_MDLY_7 Register, Address 0x0139 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_7", QFVI_MDLY_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_7, rdata);

          rdata = 0x0000;

          /* QFVI_MDLY_8 Register, Address 0x0149 */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MDLY_8", QFVI_MDLY_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MDLY_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MSMPL_CNT_1 Register, Address 0x001A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_1", QFVI_MSMPL_CNT_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_1, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_CNT_2 Register, Address 0x002A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_2", QFVI_MSMPL_CNT_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_2, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_CNT_3 Register, Address 0x003A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_3", QFVI_MSMPL_CNT_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_3, rdata);

      rdata = 0x0000;

      /* QFVI_MSMPL_CNT_4 Register, Address 0x004A */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_4", QFVI_MSMPL_CNT_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MSMPL_CNT_5 Register, Address 0x011A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_5", QFVI_MSMPL_CNT_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_5, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_CNT_6 Register, Address 0x012A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_6", QFVI_MSMPL_CNT_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_6, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_CNT_7 Register, Address 0x013A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_7", QFVI_MSMPL_CNT_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_7, rdata);

          rdata = 0x0000;

          /* QFVI_MSMPL_CNT_8 Register, Address 0x014A */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MSMPL_CNT_8", QFVI_MSMPL_CNT_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_MSMPL_CNT_8, rdata);
      }

      rdata = 0x0300;
    
      /* QFVI_GATE_OFF_1 Register, Address 0x001B*/
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_1", QFVI_GATE_OFF_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_1, rdata);

      rdata = 0x0300;

      /* QFVI_GATE_OFF_2 Register, Address 0x002B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_2", QFVI_GATE_OFF_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_2, rdata);

      rdata = 0x0300;

      /* QFVI_GATE_OFF_3 Register, Address 0x003B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_3", QFVI_GATE_OFF_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_3, rdata);

      rdata = 0x0300;

      /* QFVI_GATE_OFF_4 Register, Address 0x004B */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_4", QFVI_GATE_OFF_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0300;

          /* QFVI_GATE_OFF_5 Register, Address 0x011B*/
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_5", QFVI_GATE_OFF_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_5, rdata);

          rdata = 0x0300;

          /* QFVI_GATE_OFF_6 Register, Address 0x012B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_6", QFVI_GATE_OFF_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_6, rdata);

          rdata = 0x0300;

          /* QFVI_GATE_OFF_7 Register, Address 0x013B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_7", QFVI_GATE_OFF_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_7, rdata);

          rdata = 0x0300;

          /* QFVI_GATE_OFF_8 Register, Address 0x014B */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_GATE_OFF_8", QFVI_GATE_OFF_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_GATE_OFF_8, rdata);
      }

      rdata = 0xdead;

      /* QFVI_FIFO_CH_1 Register, Address 0x001C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_1", QFVI_FIFO_CH_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_1, rdata);

      rdata = 0xdead;

      /* QFVI_FIFO_CH_2 Register, Address 0x002C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_2", QFVI_FIFO_CH_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_2, rdata);

      rdata = 0xdead;

      /* QFVI_FIFO_CH_3 Register, Address 0x003C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_3", QFVI_FIFO_CH_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_3, rdata);

      rdata = 0xdead;

      /* QFVI_FIFO_CH_4 Register, Address 0x004C */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_4", QFVI_FIFO_CH_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0xdead;

          /* QFVI_FIFO_CH_5 Register, Address 0x011C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_5", QFVI_FIFO_CH_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_5, rdata);

          rdata = 0xdead;

          /* QFVI_FIFO_CH_6 Register, Address 0x012C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_6", QFVI_FIFO_CH_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_6, rdata);

          rdata = 0xdead;

          /* QFVI_FIFO_CH_7 Register, Address 0x013C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_7", QFVI_FIFO_CH_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_7, rdata);

          rdata = 0xdead;

          /* QFVI_FIFO_CH_8 Register, Address 0x014C */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_FIFO_CH_8", QFVI_FIFO_CH_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_FIFO_CH_8, rdata);
      }

      rdata = 0x0000;

      /* QFVI_MONITOR_1 Register, Address 0x001D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_1", QFVI_MONITOR_1);
      overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_1);

      rdata = 0x0020;

      /* QFVI_MONITOR_2 Register, Address 0x002D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_2", QFVI_MONITOR_2);
      overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_2);

      rdata = 0x0020;

      /* QFVI_MONITOR_3 Register, Address 0x003D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_3", QFVI_MONITOR_3);
      overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_3);

      rdata = 0x0000;

      /* QFVI_MONITOR_4 Register, Address 0x004D */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_4", QFVI_MONITOR_4);
      overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_4);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_MONITOR_5 Register, Address 0x001D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_5", QFVI_MONITOR_5);
          overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_5);

          rdata = 0x0020;

          /* QFVI_MONITOR_6 Register, Address 0x002D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_6", QFVI_MONITOR_6);
          overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_6);

          rdata = 0x0020;

          /* QFVI_MONITOR_7 Register, Address 0x003D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_7", QFVI_MONITOR_7);
          overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_7);

          rdata = 0x0000;

          /* QFVI_MONITOR_8 Register, Address 0x004D */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_MONITOR_8", QFVI_MONITOR_8);
          overall_result &= CpldReadReg (slot, 0 /*channel*/, msg, QFVI_MONITOR_8);
      }

      rdata = 0x0000;

      /* QFVI_TEST_REG_1 Register, Address 0x001F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_1", QFVI_TEST_REG_1);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, rdata);

      rdata = 0x0000;

      /* QFVI_TEST_REG_2 Register, Address 0x002F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_2", QFVI_TEST_REG_2);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, rdata);

      rdata = 0x0000;

      /* QFVI_TEST_REG_3 Register, Address 0x003F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_3", QFVI_TEST_REG_3);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, rdata);

      rdata = 0x0000;

      /* QFVI_TEST_REG_4 Register, Address 0x004F */
      snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_4", QFVI_TEST_REG_4);
      overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, rdata);

      if (g_sysPhx)
      {
          rdata = 0x0000;

          /* QFVI_TEST_REG_5 Register, Address 0x011F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_5", QFVI_TEST_REG_5);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, rdata);

          rdata = 0x0000;

          /* QFVI_TEST_REG_6 Register, Address 0x012F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_6", QFVI_TEST_REG_6);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, rdata);

          rdata = 0x0000;

          /* QFVI_TEST_REG_7 Register, Address 0x013F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_7", QFVI_TEST_REG_7);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, rdata);

          rdata = 0x0000;

          /* QFVI_TEST_REG_8 Register, Address 0x014F */
          snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize QFVI_TEST_REG_8", QFVI_TEST_REG_8);
          overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, rdata);
      }
  } //end of FactoryTest

  /*******************************************************/
  /* QFVI BRD CSR Reset board and check Registers values */
  /*******************************************************/

  tester->DLogTestSubtitle("qfvi_ck: BRD CSR Reset board and check Registers values");

  /* QFVI_TEST_REG Register, Address 0x008E */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG", QFVI_TEST_REG);
  wdata = 0xF0a5;
  qfvi->WriteRegister (slot, QFVI_TEST_REG, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, wdata, true);

  /* QFVI_TEST_REG_1 Register, Address 0x001F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_1", QFVI_TEST_REG_1);
  wdata = 0x5555;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_1, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, wdata);

  /* QFVI_TEST_REG_2 Register, Address 0x002F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_2", QFVI_TEST_REG_2);
  wdata = 0xaaaa;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_2, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, wdata);

  /* QFVI_TEST_REG_3 Register, Address 0x003F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_3", QFVI_TEST_REG_3);
  wdata = 0xffff;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_3, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, wdata);

  /* QFVI_TEST_REG_4 Register, Address 0x004F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_4", QFVI_TEST_REG_4);
  wdata = 0x5af0;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_4, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, wdata);

  if (g_sysPhx)
  {
	  /* QFVI_TEST_REG_5 Register, Address 0x011F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_5", QFVI_TEST_REG_5);
	  wdata = 0x5555;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_5, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, wdata);

	  /* QFVI_TEST_REG_6 Register, Address 0x012F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_6", QFVI_TEST_REG_6);
	  wdata = 0xaaaa;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_6, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, wdata);

	  /* QFVI_TEST_REG_7 Register, Address 0x013F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_7", QFVI_TEST_REG_7);
	  wdata = 0xffff;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_7, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, wdata);

	  /* QFVI_TEST_REG_8 Register, Address 0x014F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_8", QFVI_TEST_REG_8);
	  wdata = 0x5af0;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_8, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, wdata);
  }

  /* Reset Board FPGA and all 4 CPLDs */
  qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0001);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
  qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0000);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

  wdata = 0x0000;

  /* QFVI_TEST_REG Register, Address 0x008E */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG", QFVI_TEST_REG);
  overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, wdata);

  /* QFVI_TEST_REG_1 Register, Address 0x001F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_1", QFVI_TEST_REG_1);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, wdata);

  /* QFVI_TEST_REG_2 Register, Address 0x002F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_2", QFVI_TEST_REG_2);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, wdata);

  /* QFVI_TEST_REG_3 Register, Address 0x003F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_3", QFVI_TEST_REG_3);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, wdata);

  /* QFVI_TEST_REG_4 Register, Address 0x004F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_4", QFVI_TEST_REG_4);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, wdata);

  if (g_sysPhx)
  {
	  /* QFVI_TEST_REG_5 Register, Address 0x011F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_5", QFVI_TEST_REG_5);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, wdata);

	  /* QFVI_TEST_REG_6 Register, Address 0x012F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_6", QFVI_TEST_REG_6);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, wdata);

	  /* QFVI_TEST_REG_7 Register, Address 0x013F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_7", QFVI_TEST_REG_7);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, wdata);

	  /* QFVI_TEST_REG_8 Register, Address 0x014F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI BRD CSR Reset/Read QFVI_TEST_REG_8", QFVI_TEST_REG_8);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, wdata);
  }



  /*******************************************************/
  /* QFVI CH CSR Reset board and check Registers values */
  /*******************************************************/

  tester->DLogTestSubtitle("qfvi_ck: CH CSR Reset board and check Registers values");

  /* QFVI_TEST_REG Register, Address 0x008E */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG", QFVI_TEST_REG);
  wdata = 0xF0a5;
  qfvi->WriteRegister (slot, QFVI_TEST_REG, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, wdata, true);

  /* QFVI_TEST_REG_1 Register, Address 0x001F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_1", QFVI_TEST_REG_1);
  wdata = 0x5555;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_1, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, wdata);

  /* QFVI_TEST_REG_2 Register, Address 0x002F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_2", QFVI_TEST_REG_2);
  wdata = 0xaaaa;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_2, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, wdata);

  /* QFVI_TEST_REG_3 Register, Address 0x003F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_3", QFVI_TEST_REG_3);
  wdata = 0xffff;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_3, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, wdata);

  /* QFVI_TEST_REG_4 Register, Address 0x004F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_4", QFVI_TEST_REG_4);
  wdata = 0x5af0;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_4, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, wdata);

  if (g_sysPhx)
  {
	  /* QFVI_TEST_REG_5 Register, Address 0x011F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_5", QFVI_TEST_REG_5);
	  wdata = 0x5555;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_5, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, wdata);

	  /* QFVI_TEST_REG_6 Register, Address 0x012F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_6", QFVI_TEST_REG_6);
	  wdata = 0xaaaa;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_6, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, wdata);

	  /* QFVI_TEST_REG_7 Register, Address 0x013F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_7", QFVI_TEST_REG_7);
	  wdata = 0xffff;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_7, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, wdata);

	  /* QFVI_TEST_REG_8 Register, Address 0x014F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_8", QFVI_TEST_REG_8);
	  wdata = 0x5af0;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_8, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, wdata);
  }

  /* Reset CPLDs  on channel 1 and 3*/
  qfvi->WriteRegister (slot, QFVI_CH_CRS, 0x0005);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
  qfvi->WriteRegister (slot, QFVI_CH_CRS, 0x0000);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

  if (g_sysPhx)
  {
	  /* Reset CPLDs  on channel 5 and 7*/
	  qfvi->WriteRegister (slot, QFVI_CH_CRS_H, 0x0005);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
	  qfvi->WriteRegister (slot, QFVI_CH_CRS_H, 0x0000);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
  }

  /* QFVI_TEST_REG Register, Address 0x008E */
  wdata = 0xF0a5;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG", QFVI_TEST_REG);
  overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, wdata);

  /* QFVI_TEST_REG_1 Register, Address 0x001F */
  wdata = 0x0000;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_1", QFVI_TEST_REG_1);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, wdata);

  /* QFVI_TEST_REG_2 Register, Address 0x002F */
  wdata = 0xaaaa;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_2", QFVI_TEST_REG_2);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, wdata);

  /* QFVI_TEST_REG_3 Register, Address 0x003F */
  wdata = 0x0000;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_3", QFVI_TEST_REG_3);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, wdata);

  /* QFVI_TEST_REG_4 Register, Address 0x004F */
  wdata = 0x5af0;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_4", QFVI_TEST_REG_4);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, wdata);

  if (g_sysPhx)
  {
	  /* QFVI_TEST_REG_5 Register, Address 0x011F */
	  wdata = 0x0000;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_5", QFVI_TEST_REG_5);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, wdata);

	  /* QFVI_TEST_REG_6 Register, Address 0x012F */
	  wdata = 0xaaaa;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_6", QFVI_TEST_REG_6);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, wdata);

	  /* QFVI_TEST_REG_7 Register, Address 0x013F */
	  wdata = 0x0000;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_7", QFVI_TEST_REG_7);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, wdata);

	  /* QFVI_TEST_REG_8 Register, Address 0x014F */
	  wdata = 0x5af0;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CH CSR Reset/Read QFVI_TEST_REG_8", QFVI_TEST_REG_8);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, wdata);
  }

  /*******************************************************/
  /* QFVI CSR1 Reset board and check Registers values */
  /*******************************************************/

  tester->DLogTestSubtitle("qfvi_ck: CSR1 Reset board and check Registers values");

  /* QFVI_TEST_REG Register, Address 0x008E */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG", QFVI_TEST_REG);
  wdata = 0xF0a5;
  qfvi->WriteRegister (slot, QFVI_TEST_REG, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, wdata, true);

  /* QFVI_TEST_REG_1 Register, Address 0x001F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_1", QFVI_TEST_REG_1);
  wdata = 0x5555;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_1, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, wdata);

  /* QFVI_TEST_REG_2 Register, Address 0x002F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_2", QFVI_TEST_REG_2);
  wdata = 0xaaaa;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_2, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, wdata);

  /* QFVI_TEST_REG_3 Register, Address 0x003F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_3", QFVI_TEST_REG_3);
  wdata = 0xffff;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_3, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, wdata);

  /* QFVI_TEST_REG_4 Register, Address 0x004F */
  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_4", QFVI_TEST_REG_4);
  wdata = 0x5af0;
  qfvi->WriteRegister (slot, QFVI_TEST_REG_4, wdata);
  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, wdata);

  if (g_sysPhx)
  {
	  /* QFVI_TEST_REG_5 Register, Address 0x011F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_5", QFVI_TEST_REG_5);
	  wdata = 0x5555;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_5, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, wdata);

	  /* QFVI_TEST_REG_6 Register, Address 0x012F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_6", QFVI_TEST_REG_6);
	  wdata = 0xaaaa;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_6, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, wdata);

	  /* QFVI_TEST_REG_7 Register, Address 0x013F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_7", QFVI_TEST_REG_7);
	  wdata = 0xffff;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_7, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, wdata);

	  /* QFVI_TEST_REG_8 Register, Address 0x014F */
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, Write/Read QFVI_TEST_REG_8", QFVI_TEST_REG_8);
	  wdata = 0x5af0;
	  qfvi->WriteRegister (slot, QFVI_TEST_REG_8, wdata);
	  qfvi->ReadRegister (slot, QFVI_BDID, &rdata);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, wdata);
  }

  /* Reset CPLDs  on channel 2, and 4 */
  qfvi->WriteRegister (slot, QFVI_CSR1_2, 0x0001);
  qfvi->WriteRegister (slot, QFVI_CSR1_4, 0x0001);
  if (g_sysPhx)
  {
	  /* Reset CPLDs  on channel 6, and 8 */
	  qfvi->WriteRegister (slot, QFVI_CSR1_6, 0x0001);
	  qfvi->WriteRegister (slot, QFVI_CSR1_8, 0x0001);
  }
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
  qfvi->WriteRegister (slot, QFVI_CSR1_2, 0x0000);
  qfvi->WriteRegister (slot, QFVI_CSR1_4, 0x0000);
  if (g_sysPhx)
  {
	  qfvi->WriteRegister (slot, QFVI_CSR1_6, 0x0000);
	  qfvi->WriteRegister (slot, QFVI_CSR1_8, 0x0000);
  }
	qfvi->WaitWithSlotWrite(1000 * 10, slot);


  /* QFVI_TEST_REG Register, Address 0x008E */
  wdata = 0xF0a5;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG", QFVI_TEST_REG);
  overall_result &= ReadRegTest (slot, msg, QFVI_TEST_REG, wdata);

  /* QFVI_TEST_REG_1 Register, Address 0x001F */
  wdata = 0x5555;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_1", QFVI_TEST_REG_1);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_1, wdata);

  /* QFVI_TEST_REG_2 Register, Address 0x002F */
  wdata = 0x0000;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_2", QFVI_TEST_REG_2);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_2, wdata);

  /* QFVI_TEST_REG_3 Register, Address 0x003F */
  wdata = 0xffff;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_3", QFVI_TEST_REG_3);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_3, wdata);

  /* QFVI_TEST_REG_4 Register, Address 0x004F */
  wdata = 0x0000;
  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_4", QFVI_TEST_REG_4);
  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_4, wdata);

  if (g_sysPhx)
  {
	  /* QFVI_TEST_REG_5 Register, Address 0x011F */
	  wdata = 0x5555;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_5", QFVI_TEST_REG_5);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_5, wdata);

	  /* QFVI_TEST_REG_6 Register, Address 0x012F */
	  wdata = 0x0000;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_6", QFVI_TEST_REG_6);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_6, wdata);

	  /* QFVI_TEST_REG_7 Register, Address 0x013F */
	  wdata = 0xffff;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_7", QFVI_TEST_REG_7);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_7, wdata);

	  /* QFVI_TEST_REG_8 Register, Address 0x014F */
	  wdata = 0x0000;
	  snprintf(msg, sizeof(msg), "Addr 0x%02x, QFVI CSR1 Reset/Read QFVI_TEST_REG_8", QFVI_TEST_REG_8);
	  overall_result &= CpldReadRegTest (slot, 0 /*channel*/, msg, QFVI_TEST_REG_8, wdata);
  }


  tester->DLogTestSubtitle("qfvi_ck: Test Register Tests");

  /*********************************/
  /* QFVI_TEST_REG Register Test   */
  /*********************************/
   overall_result &= WalkingOneRegTest (slot, "QFVI_TEST_REG", QFVI_TEST_REG, 0xffff, 0x0000, true);
   overall_result &= WalkingZeroRegTest (slot, "QFVI_TEST_REG", QFVI_TEST_REG, 0xffff, 0x0000);
   overall_result &= InitializeRegTest (slot, "QFVI_TEST_REG", QFVI_TEST_REG, 0xffff, 0x0000);
   overall_result &= BoardResetRegTest (slot, "QFVI_TEST_REG", QFVI_TEST_REG, 0xffff, 0x0000);

  /*********************************/
  /* QFVI_TEST_REG_1 Register Test */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_1", QFVI_TEST_REG_1, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_1", QFVI_TEST_REG_1, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_1", QFVI_TEST_REG_1, 0xffff, 0x0000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_1", QFVI_TEST_REG_1, 0xffff, 0x0000);

  /*********************************/
  /* QFVI_TEST_REG_2 Register Test */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_2", QFVI_TEST_REG_2, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_2", QFVI_TEST_REG_2, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_2", QFVI_TEST_REG_2, 0xffff, 0x0000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_2", QFVI_TEST_REG_2, 0xffff, 0x0000);

  /*********************************/
  /* QFVI_TEST_REG_3 Register Test */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_3", QFVI_TEST_REG_3, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_3", QFVI_TEST_REG_3, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_3", QFVI_TEST_REG_3, 0xffff, 0x0000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_3", QFVI_TEST_REG_3, 0xffff, 0x0000);

  /*********************************/
  /* QFVI_TEST_REG_4 Register Test */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_4", QFVI_TEST_REG_4, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_4", QFVI_TEST_REG_4, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_4", QFVI_TEST_REG_4, 0xffff, 0x00000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_4", QFVI_TEST_REG_4, 0xffff, 0x0000);

   if (g_sysPhx)
   {
	   /*********************************/
	   /* QFVI_TEST_REG_5 Register Test */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_5", QFVI_TEST_REG_5, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_5", QFVI_TEST_REG_5, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_5", QFVI_TEST_REG_5, 0xffff, 0x00000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_5", QFVI_TEST_REG_5, 0xffff, 0x0000);

	   /*********************************/
	   /* QFVI_TEST_REG_6 Register Test */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_6", QFVI_TEST_REG_6, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_6", QFVI_TEST_REG_6, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_6", QFVI_TEST_REG_6, 0xffff, 0x00000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_6", QFVI_TEST_REG_6, 0xffff, 0x0000);

	   /*********************************/
	   /* QFVI_TEST_REG_7 Register Test */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_7", QFVI_TEST_REG_7, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_7", QFVI_TEST_REG_7, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_7", QFVI_TEST_REG_7, 0xffff, 0x00000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_7", QFVI_TEST_REG_7, 0xffff, 0x0000);

	   /*********************************/
	   /* QFVI_TEST_REG_8 Register Test */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_TEST_REG_8", QFVI_TEST_REG_8, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_TEST_REG_8", QFVI_TEST_REG_8, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_TEST_REG_8", QFVI_TEST_REG_8, 0xffff, 0x00000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_TEST_REG_8", QFVI_TEST_REG_8, 0xffff, 0x0000);
   }

  /*********************************/
  /* QFVI_FDAC_1 Register Test     */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_1", QFVI_FDAC_1, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_1", QFVI_FDAC_1, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_1", QFVI_FDAC_1, 0xffff, 0x8000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_1", QFVI_FDAC_1, 0xffff, 0x8000);

  /*********************************/
  /* QFVI_FDAC_2 Register Test     */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_2", QFVI_FDAC_2, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_2", QFVI_FDAC_2, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_2", QFVI_FDAC_2, 0xffff, 0x8000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_2", QFVI_FDAC_2, 0xffff, 0x8000);

  /*********************************/
  /* QFVI_FDAC_3 Register Test     */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_3", QFVI_FDAC_3, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_3", QFVI_FDAC_3, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_3", QFVI_FDAC_3, 0xffff, 0x8000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_3", QFVI_FDAC_3, 0xffff, 0x8000);

  /*********************************/
  /* QFVI_FDAC_4 Register Test     */
  /*********************************/
   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_4", QFVI_FDAC_4, 0xffff, 0x0000);
   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_4", QFVI_FDAC_4, 0xffff, 0x0000);
   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_4", QFVI_FDAC_4, 0xffff, 0x8000);
   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_4", QFVI_FDAC_4, 0xffff, 0x8000);

   if (g_sysPhx)
   {
	   /*********************************/
	   /* QFVI_FDAC_5 Register Test     */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_5", QFVI_FDAC_5, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_5", QFVI_FDAC_5, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_5", QFVI_FDAC_5, 0xffff, 0x8000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_5", QFVI_FDAC_5, 0xffff, 0x8000);

	   /*********************************/
	   /* QFVI_FDAC_6 Register Test     */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_6", QFVI_FDAC_6, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_6", QFVI_FDAC_6, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_6", QFVI_FDAC_6, 0xffff, 0x8000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_6", QFVI_FDAC_6, 0xffff, 0x8000);

	   /*********************************/
	   /* QFVI_FDAC_7 Register Test     */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_7", QFVI_FDAC_7, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_7", QFVI_FDAC_7, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_7", QFVI_FDAC_7, 0xffff, 0x8000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_7", QFVI_FDAC_7, 0xffff, 0x8000);

	   /*********************************/
	   /* QFVI_FDAC_8 Register Test     */
	   /*********************************/
	   overall_result &= CpldWalkingOneRegTest (slot, "QFVI_FDAC_8", QFVI_FDAC_8, 0xffff, 0x0000);
	   overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_FDAC_8", QFVI_FDAC_8, 0xffff, 0x0000);
	   overall_result &= CpldInitializeRegTest (slot, "QFVI_FDAC_8", QFVI_FDAC_8, 0xffff, 0x8000);
	   overall_result &= CpldBoardResetRegTest (slot, "QFVI_FDAC_8", QFVI_FDAC_8, 0xffff, 0x8000);
   }

   /*********************************/
   /* QFVI_GDAC_1 Register Test     */
   /*********************************/
    overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_1", QFVI_GDAC_1, 0xffff, 0x0000);
    overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_1", QFVI_GDAC_1, 0xffff, 0x0000);
    overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_1", QFVI_GDAC_1, 0xffff, 0x8000);
    overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_1", QFVI_GDAC_1, 0xffff, 0x8000);

   /*********************************/
   /* QFVI_GDAC_2 Register Test     */
   /*********************************/
    overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_2", QFVI_GDAC_2, 0xffff, 0x0000);
    overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_2", QFVI_GDAC_2, 0xffff, 0x0000);
    overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_2", QFVI_GDAC_2, 0xffff, 0x8000);
    overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_2", QFVI_GDAC_2, 0xffff, 0x8000);

   /*********************************/
   /* QFVI_GDAC_3 Register Test     */
   /*********************************/
    overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_3", QFVI_GDAC_3, 0xffff, 0x0000);
    overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_3", QFVI_GDAC_3, 0xffff, 0x0000);
    overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_3", QFVI_GDAC_3, 0xffff, 0x8000);
    overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_3", QFVI_GDAC_3, 0xffff, 0x8000);

   /*********************************/
   /* QFVI_GDAC_4 Register Test     */
   /*********************************/
    overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_4", QFVI_GDAC_4, 0xffff, 0x0000);
    overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_4", QFVI_GDAC_4, 0xffff, 0x0000);
    overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_4", QFVI_GDAC_4, 0xffff, 0x8000);
    overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_4", QFVI_GDAC_4, 0xffff, 0x8000);

    if (g_sysPhx)
    {
    	/*********************************/
    	/* QFVI_GDAC_5 Register Test     */
    	/*********************************/
    	overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_5", QFVI_GDAC_5, 0xffff, 0x0000);
    	overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_5", QFVI_GDAC_5, 0xffff, 0x0000);
    	overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_5", QFVI_GDAC_5, 0xffff, 0x8000);
    	overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_5", QFVI_GDAC_5, 0xffff, 0x8000);

    	/*********************************/
    	/* QFVI_GDAC_6 Register Test     */
    	/*********************************/
    	overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_6", QFVI_GDAC_6, 0xffff, 0x0000);
    	overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_6", QFVI_GDAC_6, 0xffff, 0x0000);
    	overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_6", QFVI_GDAC_6, 0xffff, 0x8000);
    	overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_6", QFVI_GDAC_6, 0xffff, 0x8000);

    	/*********************************/
    	/* QFVI_GDAC_7 Register Test     */
    	/*********************************/
    	overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_7", QFVI_GDAC_7, 0xffff, 0x0000);
    	overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_7", QFVI_GDAC_7, 0xffff, 0x0000);
    	overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_7", QFVI_GDAC_7, 0xffff, 0x8000);
    	overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_7", QFVI_GDAC_7, 0xffff, 0x8000);

    	/*********************************/
    	/* QFVI_GDAC_8 Register Test     */
    	/*********************************/
    	overall_result &= CpldWalkingOneRegTest (slot, "QFVI_GDAC_8", QFVI_GDAC_8, 0xffff, 0x0000);
    	overall_result &= CpldWalkingZeroRegTest (slot, "QFVI_GDAC_8", QFVI_GDAC_8, 0xffff, 0x0000);
    	overall_result &= CpldInitializeRegTest (slot, "QFVI_GDAC_8", QFVI_GDAC_8, 0xffff, 0x8000);
    	overall_result &= CpldBoardResetRegTest (slot, "QFVI_GDAC_8", QFVI_GDAC_8, 0xffff, 0x8000);
    }


    return overall_result ? CCV_PASSED : CCV_FAILED;

} // DiagnosticRegisterTest(Slot)*/


bool WalkingOneRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset, bool firstTestID)
{
	char msg[512];
	STEPREG wdata, rdata;
	int j;
	WORD bit_present;
	bool result = true;
	bool first_log = true;

	snprintf(msg, sizeof(msg), "Addr 0x%02x, Walk 1 %s", addr, reg_name);

	for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for each bit
	{
		bit_present = wdata & mask;
		if ( bit_present == wdata)
		{
			qfvi->WriteRegister (slot, addr, wdata);
			// SPR 126072:  changed unintentional octal const to decimal
			qfvi->WriteRegister (slot, 0, 0xffff); //write bad data to bus
			qfvi->ReadRegister (slot, addr, &rdata);

            if (!EVt_CONNECTED_TO_TESTER)
                rdata = (wdata | exp_offset);

            result &= tester->DLog(firstTestID && first_log ? 0 : AUTONUM, msg, rdata,
                                 wdata | exp_offset,
                                 wdata | exp_offset,
                                 U_HEX32, "", slot,  0 /*channel*/);
            first_log = false;
		}

	}

	return result;
}
bool CpldWalkingOneRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset)
{
	char msg[512];
	STEPREG wdata, rdata;
	int j;
	WORD bit_present;
	bool result = true;

	snprintf(msg, sizeof(msg), "Addr 0x%02x, Walk 1 %s", addr, reg_name);

	for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for each bit
	{
		bit_present = wdata & mask;
		if ( bit_present == wdata)
		{
			qfvi->WriteRegister (slot, addr, wdata);
			// SPR 126072:  changed unintentional octal const to decimal
			qfvi->WriteRegister (slot, 0, 0xffff); //write bad data to bus
            /* Need to do 2 reads to CPLD Registers */
            qfvi->ReadRegister (slot, addr, &rdata);
            qfvi->ReadRegister (slot, addr, &rdata);

            if (!EVt_CONNECTED_TO_TESTER)
                rdata = (wdata | exp_offset);

            result &= tester->DLog(AUTONUM, msg, rdata,
                                   wdata | exp_offset,
                                   wdata | exp_offset,
                                   U_HEX32, "", slot, 0 /*channel*/);
		}

	}

	return result;
}

bool WalkingZeroRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset)
{
	char msg[512];
	STEPREG wdata, rdata;
	int j;
	WORD bit_present;
	bool result = true;

    snprintf(msg, sizeof(msg), "Addr 0x%02x, Walk 0 %s", addr, reg_name);

    for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for each bit
	{
        bit_present = wdata & mask;
		if ( bit_present == wdata)
		{
            qfvi->WriteRegister (slot, addr, ~wdata);
			// SPR 126072:  changed unintentional octal const to decimal
			qfvi->WriteRegister (slot, 0, 0xa0f5); //write bad data to bus
			qfvi->ReadRegister (slot, addr, &rdata);

            if (!EVt_CONNECTED_TO_TESTER)
                rdata = ~(wdata | exp_offset);

            result &= tester->DLog(AUTONUM, msg, rdata,
                                   ~(wdata | exp_offset) & 0xffff,
                                   ~(wdata | exp_offset) & 0xffff,
                                   U_HEX32, "", slot, 0 /*channel*/);
		}

	}

	return result;
}

bool CpldWalkingZeroRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset)
{
	char msg[512];
	STEPREG wdata, rdata;
	int j;
	WORD bit_present;
	bool result = true;

    snprintf(msg, sizeof(msg), "Addr 0x%02x, Walk 0 %s", addr, reg_name);

    for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for each bit
	{
        bit_present = wdata & mask;
		if ( bit_present == wdata)
		{
            qfvi->WriteRegister (slot, addr, ~wdata);
			// SPR 126072:  changed unintentional octal const to decimal
			qfvi->WriteRegister (slot, 0, 0xa0f5); //write bad data to bus
            /* Need to do 2 reads to CPLD Registers */
            qfvi->ReadRegister (slot, addr, &rdata);
			qfvi->ReadRegister (slot, addr, &rdata);

            if (!EVt_CONNECTED_TO_TESTER)
                rdata = ~(wdata | exp_offset);

            result &= tester->DLog(AUTONUM, msg, rdata,
                                   ~(wdata | exp_offset) & 0xffff,
                                   ~(wdata | exp_offset) & 0xffff,
                                   U_HEX32, "", slot, 0 /*channel*/);
		}

	}

	return result;
}

bool ReadRegTest (UINT slot, const char* reg_name, WORD addr, WORD expected, bool firstTestID)
{
    STEPREG rdata;

    qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = expected;

    bool result = tester->DLog(firstTestID ? 0 : AUTONUM, reg_name, rdata,
                               expected, expected, U_HEX32, "", slot,  0 /*channel*/);

	return result;
}

bool CpldReadRegTest (int slot, int channel, const char* reg_name, WORD addr, WORD expected, int testID)
{
    STEPREG rdata;

    /* Need to do 2 reads to CPLD Registers */
    qfvi->ReadRegister (slot, addr, &rdata);
    qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = expected;

    bool result = tester->DLog(testID, reg_name, rdata,
                               expected, expected, U_HEX32, "", slot, channel);

	return result;
}


bool CpldReadReg (int slot, int channel, const char* reg_name, WORD addr)
{
    STEPREG rdata;
    WORD expected = 0x0000;

    /* Need to do 2 reads to CPLD Registers */
    qfvi->ReadRegister (slot, addr, &rdata);
    qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = expected;

    bool result = tester->DLog(AUTONUM, reg_name, rdata,
                               rdata, rdata, U_HEX32, "", slot, channel);

	return result;
}


bool InitializeRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char msg[512];
    STEPREG rdata;

    StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

    snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize, %s", addr, reg_name);
	qfvi->WriteRegister (slot, addr, (0xfa05 & mask) );

	qfvi->BoardInit (slot);
    qfvi-> UseCalibrationBus(slot);
    //qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0001 ); /*  TEMPORARY BOARD SET UNTIL DRIVER IS WORKING*/
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

	qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = results;

    bool res = tester->DLog(AUTONUM, msg, rdata,
                               results, results, U_HEX32, "", slot, 0 /*channel*/);

	return res;
}

bool CpldInitializeRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char msg[512];
    STEPREG rdata;

    StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

    snprintf(msg, sizeof(msg), "Addr 0x%02x, Initialize, %s", addr, reg_name);
	qfvi->WriteRegister (slot, addr, (0xa05f & mask) );

	qfvi->BoardInit (slot);
    qfvi-> UseCalibrationBus(slot);
    //qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0001 ); /*  TEMPORARY BOARD SET UNTIL DRIVER IS WORKING*/
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

    /* Need to do 2 reads to CPLD Registers */
    qfvi->ReadRegister (slot, addr, &rdata);
	qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = results;

    bool res = tester->DLog(AUTONUM, msg, rdata,
                            results, results, U_HEX32, "", slot, 0 /*channel*/);

	return res;
}

bool BoardResetRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char msg[512];
    STEPREG rdata;

    snprintf(msg, sizeof(msg), "Addr 0x%02x, Board Reset, %s", addr, reg_name);
	qfvi->WriteRegister (slot, addr, (0x5f0a & mask));

	qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0001);  // 0x9, turn on Board Reset bit
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

	qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = results;

    bool res = tester->DLog(AUTONUM, msg, rdata,
                            results, results, U_HEX32, "", slot, 0 /*channel*/);

	return res;
}

bool CpldBoardResetRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char msg[512];
    STEPREG rdata;

    snprintf(msg, sizeof(msg), "Addr 0x%02x, Board Reset, %s", addr, reg_name);
	qfvi->WriteRegister (slot, addr, (0xa50f & mask));

	qfvi->WriteRegister (slot, QFVI_BRD_CRS, 0x0001);  // 0x9, turn on Board Reset bit
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

    /* Need to do 2 reads to CPLD Registers */
    qfvi->ReadRegister (slot, addr, &rdata);
	qfvi->ReadRegister (slot, addr, &rdata);

    if (!EVt_CONNECTED_TO_TESTER)
        rdata = results;

    bool res = tester->DLog(AUTONUM, msg, rdata,
                            results, results, U_HEX32, "", slot, 0 /*channel*/);

	return res;
}

