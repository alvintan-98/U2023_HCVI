//******************************************************************************
//
//  Module : FpgaIdTest.cxx
//  Purpose: Source file for FpgaIdTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110419 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "diags/x_series/qfvi/test_methods/QfviDefines.h"

extern bool g_sysPhx;

//------------------------------------------------------------------------------
CCV_STATE FpgaIdTest( UINT slot )
{
  int channel = 0;
  int fpgaRev;
  STEPREG cpldRev;
  bool overall_result = true;


  tester->DLogTestTitle("qfvi_ck: FPGA_ID_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  //--- Check FPGA Revision ----

    if (EVt_CONNECTED_TO_TESTER)
      fpgaRev = qfvi->ReadInterfaceFpgaRev(slot);
    else
      fpgaRev = QFVI_FPGA_TARGET;

    overall_result &= tester->DLog(0, "QFVI FPGA revision", fpgaRev,
                                   QFVI_FPGA_MIN_REVISION,
                                   QFVI_FPGA_MAX_REVISION,
                                   U_INT, "", slot, channel);

  //--- Check CPLD Revision on channels ----

    int maxChannels = g_sysPhx ? 8 : 4;
    for (channel = 1 ; channel <= maxChannels ; channel++)
        {

            if (EVt_CONNECTED_TO_TESTER)
            {
                switch (channel) {
                   case 1:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_1, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_1, &cpldRev);
                        break;
                    }
                   case 2:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_2, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_2, &cpldRev);
                        break;
                    }
                   case 3:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_3, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_3, &cpldRev);
                        break;
                    }
                   case 4:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_4, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_4, &cpldRev);
                        break;
                    }
                   case 5:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_5, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_5, &cpldRev);
                        break;
                    }
                   case 6:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_6, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_6, &cpldRev);
                        break;
                    }
                   case 7:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_7, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_7, &cpldRev);
                        break;
                    }
                   case 8:
                    {
                        /* Need to do 2 reads for CPLD */
                        qfvi->ReadRegister (slot, QFVI_REV_8, &cpldRev);
                        qfvi->ReadRegister (slot, QFVI_REV_8, &cpldRev);
                        break;
                    }
                }

            }

            else
                cpldRev = QFVI_CPLD_TARGET;

            overall_result &= tester->DLog(1000, "QFVI CPLD revision", cpldRev,
                                           QFVI_CPLD_MIN_REVISION,
                                           QFVI_CPLD_MAX_REVISION,
                                           U_INT, "", slot, channel);

        }

        return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // FpgaIdTest(Slot)*/

