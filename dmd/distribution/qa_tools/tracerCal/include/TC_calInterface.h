#ifndef TC_CALINTERFACE_H_HEADER_INCLUDED_BFDEFF25
#define TC_CALINTERFACE_H_HEADER_INCLUDED_BFDEFF25

#include "TC_calController.h"

//##ModelId=726475640708
class TC_calInterface
{
  public:
    //##ModelId=40212DD5012F
    TC_calInterface();
    //##ModelId=40212DD50157
    ~TC_calInterface();
    
    //##ModelId=471707370708
    double cal();
    //##ModelId=503F71700708
    double getRate();
    //##ModelId=77B309070708
    double getOffset();
    //##ModelId=4023F2FA03B1
    double getFirstOff();
    //##ModelId=375060740708
    double getVariance();
    //##ModelId=4023F2FA03C5
    double getStdDev();

  private:
    //##ModelId=4021290F01AB
    TC_calController m_controller;
};



#endif /* TC_CALINTERFACE_H_HEADER_INCLUDED_BFDEFF25 */
