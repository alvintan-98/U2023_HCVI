#include "TC_calInterface.h"

using namespace std;

//##ModelId=40212DD5012F
TC_calInterface::TC_calInterface()
{
}

//##ModelId=40212DD50157
TC_calInterface::~TC_calInterface()
{
}

//##ModelId=471707370708
double 
TC_calInterface::cal()
{
	return( m_controller.cal_c());
}

//##ModelId=503F71700708
double 
TC_calInterface::getRate()
{
	return( m_controller.getRate_c());
}

//##ModelId=77B309070708
double 
TC_calInterface::getOffset()
{
	return( m_controller.getOffset_c());
}

//##ModelId=375060740708
double 
TC_calInterface::getVariance()
{
	return( m_controller.getOffsetVariance_c());
}

//##ModelId=4023F2FA03C5
double 
TC_calInterface::getStdDev()
{
	return( m_controller.getOffsetStdDev_c());
}

//##ModelId=4023F2FA03B1
double 
TC_calInterface::getFirstOff()
{
	return( m_controller.getOff1_c());
}

