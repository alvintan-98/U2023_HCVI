#include "reg_exceptions.h"


#include <math.h>


/* ***************************************************************************** */
int32 wr_cal_PEPPMUFI(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
   evR_PEPPMUFI_enum force_range = (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFI (pin, force_range);
    
   int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

   if (int_data < 0)
      int_data = 0;
  
   return CLIP_MAX_VALUE(int_data);
}

tr_float_t rd_cal_PEPPMUFI(reg_names reg, int32 pin, int32  value, int32 /*range*/)
{
   evR_PEPPMUFI_enum force_range = (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFI(pin, force_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
   return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg+reg_start].half_lsb_mul / ct->cal_data2));
}

int32 ld_cal_PEPPMUFI(struct ev_cal_table_t * cal_table, int32 pin, int32 range)
{
   ev_scal.GetLevels()->LoadCell(PEPPMUFI, pin, cal_table, range);
   return(0);
}
/* ***************************************************************************** */
