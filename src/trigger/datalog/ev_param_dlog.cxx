/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

    Module: ev_param_dlog.cxx

    Created: Ivy Chow    April 27, 1992

    Purpose:
         This file contains enVision parametric datalog  member functions.

    History:
         1-31-97  JFA  Added support for Test Column name.
         4-07-99  vas  Revised to handle capacitance datalog (SPR LTXj21402)

 ***************************************************************************/

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "ev_datalog.hxx"

/*************************************
       Parametric Test
 ************************************/

EV_DlogParamBase::
EV_DlogParamBase(EV_DlogType dt)
  : EV_DlogHeaderBase(dt),
    pin_def(),
    result_size(0),
    pins(NULL),
    attrs(NULL),
    f_value(NULL),
    multi_result(NULL)
{
    SetDlogTestIdFlags();
    for (ev_SiteNumber site = 0; site <= ev_MaxSite; site++)
    {
        min_value[site] = TR_NO_FLOAT;
        max_value[site] = TR_NO_FLOAT;
        force[site] = TR_NO_FLOAT;
    }
}

void EV_DlogParamBase::
SetPinDef(int32 pin)
{
    pin_def.SetPgid(pin);
}

void EV_DlogParamBase::
SetMin(double min_data, ev_SiteNumber site)
{
    site = GetDLogSiteNum(site);

    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(GetDLogSiteInfo());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            min_value[lsite] = min_data;
        }
    }
    else
        min_value[site] = min_data;
}

void EV_DlogParamBase::
SetMax(double max_data, ev_SiteNumber site)
{
    site = GetDLogSiteNum(site);

    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(GetDLogSiteInfo());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            max_value[lsite] = max_data;
        }
    }
    else
        max_value[site] = max_data;
}

void EV_DlogParamBase::
SetForce(double f, ev_SiteNumber site)
{
    site = GetDLogSiteNum(site);

    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(GetDLogSiteInfo());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            force[lsite] = f;
        }
    }
    else
        force[site] = f;
}

void EV_DlogParamBase::
DebugDump()
{
    EV_DlogHeaderBase::DebugDump();
    fprintf(stderr,"pin_def=%d\n", pin_def.GetPgid());
    ev_SiteIterator Iter(EV_CURTP->GetSelectedSites());
    ev_SiteNumber lsite;
    for (lsite = Iter.Start();
         Iter.Done() == FALSE;
         lsite = Iter.Next())
    {
        fprintf(stderr,"site[%d]: min_value=%g,max_value=%g\n", lsite, min_value[lsite], max_value[lsite]);
    }
    fprintf(stderr,"result_size=%d\n",result_size);
    fprintf(stderr,"         site         pins           attrs         f_value\n");
    if (result_size > 0)
        for (int ii = 0; ii < result_size; ii++)
        {
            for (lsite = Iter.Start(); Iter.Done() == FALSE; lsite = Iter.Next())
            {
                //32_to_64 porting
                fprintf(stderr,"%12d,%12d,%15d,  %g\n",
                        lsite,pins[ii],attrs[ii][lsite],f_value[ii][lsite]); //SPR 161389
            }
        }
}
void EV_DlogParamBase::
SetResultSize(int32 size)
{
    if (size <= 0)
        return;

    if (pins)
        delete [] pins;
    if (attrs)
        delete [] attrs;
    if (f_value)
        delete [] f_value;
    if (multi_result)
        delete [] multi_result;

    pins = new int32[size];
    attrs = new int32[size][ev_MaxSite+1];
    f_value = new double[size][ev_MaxSite+1];
    multi_result = new boolean[size][ev_MaxSite+1];

    for (int ii = 0; ii < size; ii++)
    {
        pins[ii] = 0;
        for (ev_SiteNumber site = 0; site <= ev_MaxSite; site++)
        {
            attrs[ii][site] = 0;
            f_value[ii][site] = 0;
        }
    }
    result_size = size;
}

void EV_DlogParamBase::
SetPins(int32 pin, int index)
{
    if ((index >=0)
        && (index < result_size)
        && (pins != NULL))
    {
        pins[index] = pin;
    }
}

void EV_DlogParamBase::
SetAttr(int32 attr, int index, ev_SiteNumber site)
{
    if ((index >= 0)
        && (index < result_size)
        && (attrs != NULL))
    {
        site = GetDLogSiteNum(site);

        if (site == ev_AllSites)
        {
            ev_SiteIterator Iter(GetDLogSiteInfo());
            for (ev_SiteNumber lsite = Iter.Start();
                 Iter.Done() == FALSE;
                 lsite = Iter.Next())
            {
                attrs[index][lsite] = attr;
            }
        }
        else
            attrs[index][site] = attr;
    }
}

void EV_DlogParamBase::
SetValue(double value, int index, ev_SiteNumber site)
{
    if ((index >=0)
        && (index < result_size)
        && (f_value != NULL))
    {
        site = GetDLogSiteNum(site);

        if (site == ev_AllSites)
        {
            ev_SiteIterator Iter(GetDLogSiteInfo());
            for (ev_SiteNumber lsite = Iter.Start();
                 Iter.Done() == FALSE;
                 lsite = Iter.Next())
            {
                f_value[index][lsite] = value;
            }
        }
        else
            f_value[index][site] = value;
    }
}

boolean EV_DlogParamBase::
GetTestResult()
{
    // Setting of per-pin results not yet implemented...
    // boolean result;
    //
    // int size = GetResultSize();
    //
    // if one pin fails the entire test fails...
    // if (size > 1)
    // {
    //     for (int i = 0; i < size; i++)
    //     {
    //         if ((result = GetMultiResult(i)) == FALSE)
    //             break;
    //     }
    // }
    // else
    // result = GetResult();
    //
    // return result;
    return GetResult();
}

// Set each formatter's testid filter bit based on the TestId and the
// formatter's TestId filter setting.  (Performed for each test event);
void EV_DlogParamBase::
SetDlogTestIdFlags()
{
    int index;
    testid_flag = 0;

    int test_id_int = test_id.GetTestIdInt(TRUE);

    for (index = 0; index < EV_MAX_DLOG_FUNC; index++)
    {
        if (TestIdFilter[index])
        {
            if ((TestIdFilter[index])->Match(test_id_int))
                testid_flag |= (1 << index);
        }
        else   // If no filter expression was specified, dlog the event
        {
            testid_flag |= (1 << index);
        }
    }
}

EV_DlogParamBase::
~EV_DlogParamBase()
{
    delete [] f_value;
    delete [] attrs;
    delete [] pins;
    delete [] multi_result;
}


///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_DlogParamBase::
CheckFileOpenEvent()
{
    // For all parametric tests we want to open a new dlog file whenever there
    // is currently no open file...
    return TRUE;
}

boolean EV_DlogParamBase::
CheckFileCloseEvent()
{
    // Never close a dlog file for this event
    return FALSE;
}

//
///////////////////////////////////////////////////////////////////////////////
