#ifndef TC_CALCONTROLLER_H_HEADER_INCLUDED_BFDEC6D3
#define TC_CALCONTROLLER_H_HEADER_INCLUDED_BFDEC6D3

#include "TC_calData.h"

//
// must be at least 2
//
#define TRACER_CAL_NUM_LOOPS 	20
#define CPUINFO_BUFFER_SIZE	100

//##ModelId=457372760708
class TC_calController
{
  public:
    //##ModelId=40212DAD0109
    TC_calController();
    //##ModelId=40212DAD0131
    ~TC_calController();
    
    //##ModelId=367775760708
    double cal_c();
    //##ModelId=707263750708
    double getRate_c();
    //##ModelId=047171720708
    double getOffset_c();
    //##ModelId=4023F2FA0220
    double getOff1_c();
    //##ModelId=574730570708
    double getOffsetVariance_c();
    //##ModelId=4023F2FA0234
    double getOffsetStdDev_c();

  private:
    //##ModelId=147171720708
    void runTracer();
    //##ModelId=455770720708
    double calculateOffset();
    //##ModelId=4023F2FA0248
    double calculateOffsetStdDev();
    //##ModelId=075074730708
    double calculateOffsetVariance();
    //##ModelId=7C7202770708
    double getFrequency();
    
    //##ModelId=4021294200E6
    TC_calData m_data;
    //##ModelId=4023F2FA01DA
    double m_ticks[ TRACER_CAL_NUM_LOOPS ];
};



#endif /* TC_CALCONTROLLER_H_HEADER_INCLUDED_BFDEC6D3 */
