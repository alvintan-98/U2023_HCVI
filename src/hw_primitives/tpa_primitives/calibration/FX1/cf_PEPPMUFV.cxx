#include "reg_exceptions.h"


#include <math.h>


/* ***************************************************************************** */
int32 wr_cal_PEPPMUFV(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
   ev_conf.SetPPmuVForce(pin, value);  //SPR 126251 - Cache forced value

   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFV(pin);

   int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

   if (int_data < 0)
      int_data = 0;
  
   return CLIP_MAX_VALUE(int_data);
}

tr_float_t rd_cal_PEPPMUFV(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFV(pin);

   return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin)/ ct->cal_data2));
}

int32 ld_cal_PEPPMUFV(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
   ev_scal.GetLevels()->LoadCell(PEPPMUFV, pin, cal_table, range);
   return(0);
}
/* ***************************************************************************** */
