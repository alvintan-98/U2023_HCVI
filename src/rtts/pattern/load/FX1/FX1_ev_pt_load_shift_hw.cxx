/*   *****************************************************************************

    Coding and Maintenance Information:

    History:
       10-06-08  glt  created to support loading fx2 shift hardware.

   ***************************************************************************** */
#include "tr_typedefs.h"
#include "reg_arrays.h"
#include "tester_config.h"
#include "primitives.h"
#include "rtls_bit_codes.h"
#include "tr_magic.h"
#include "tr_reg_bit_values.h"
#include "tpa.h"
#include "packet.h"
#include "rtts_macros.h"
#include "rtts_stubs.h"
#include "reg_exceptions.h"
#include "pin_group.h"
#include "pattern_load.h"
#include "hwp.h"




// This method writes the contents of the scan load data into the tpa context object.
int32 ev_PT_load_shift_hw (tr_tpa_number, int32 scanloadid, int32* data, int32 size)
{
  VIntArray& scan_data = cxt->GetScanLoadData(scanloadid);
  int scan_data_size = scan_data.LargestDefined() +1;
  if (scan_data_size > 0) scan_data.Zap();

  scan_data.PreSize(size+1);
  int32* scan_datac = scan_data.GetArray();
  memcpy(scan_datac, data, size*sizeof(int32));

  // determine whether the pattern can be loaded using hw compresison or not
  int num_pecs = size / 18;
  int data_index = 0;
  int32 hw_decomp = FALSE;
  for (int pec_index = 0; pec_index < num_pecs && hw_decomp == FALSE; pec_index++)
    {
      int tester_channel = data[data_index];
      int perev = evReg.Read(PEREV, tester_channel);
      if ((perev & 0xFF) >= 35)
	hw_decomp = TRUE;
      data_index += 18;
    }

  return hw_decomp;
}














