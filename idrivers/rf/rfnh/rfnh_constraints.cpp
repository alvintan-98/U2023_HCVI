/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"

/*********************************************************************************
 * UTL_RFNH_PR_LO_FREQUENCY::GetConstraints
 ******************************************************************************/
void UTL_RFNH_PR_LO_FREQUENCY::GetConstraints(double& mini, double& maxi) const
{
  mini = 35.0e6;
  maxi = 8.0e9;
}
