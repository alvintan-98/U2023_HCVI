/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1995. All rights reserved.

    Module: ev_linearity_dlog.cxx

    Created: Jose' Avila,  Sep 22, 1995

    Purpose: Contains member functions for EV_:inearityDlog class

    History:
       2-10-96  JFA  Modified test_linearity to include Gain and Offset.
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <dlog/EV_LinearityDlog.hxx>

/*************************************************
       Test_Linearity_ADC Datalog Event
 ************************************************/
EV_LinearityDlog::
EV_LinearityDlog()
  : EV_DlogParamBase(EV_DLTestLinearity)
{
}

EV_LinearityDlog::
~EV_LinearityDlog()
{
    delete [] integ_value;
    delete [] integ_attrs;
    delete [] off_value;
    delete [] off_attrs;
    delete [] gain_value;
    delete [] gain_attrs;
}

void EV_LinearityDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestLinearity(*this, file, immediate);
}


void EV_LinearityDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_LINEARITY:\n");
    EV_DlogParamBase::DebugDump();
}

void EV_LinearityDlog::
SetResultSize(int32 size)
{
    EV_DlogParamBase::SetResultSize(size);
    integ_value = new double[size][ev_MaxSite+1];
    integ_attrs = new int[size][ev_MaxSite+1];
    off_value   = new double[size][ev_MaxSite+1];
    off_attrs   = new int[size][ev_MaxSite+1];
    gain_value  = new double[size][ev_MaxSite+1];
    gain_attrs  = new int[size][ev_MaxSite+1];
    for (int ii = 0; ii < size; ii++)
    {
        for (ev_SiteNumber site = 0; site <= ev_MaxSite; site++)
        {
            integ_value[ii][site] = 0;
            integ_attrs[ii][site] = TRUE;
            off_value[ii][site]   = 0;
            off_attrs[ii][site]   = TRUE;
            gain_value[ii][site]  = 0;
            gain_attrs[ii][site]  = TRUE;
        }
    }

}
