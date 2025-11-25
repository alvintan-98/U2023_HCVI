/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: ev_wafer_dlog.cxx

        Created: Brijendra Sharma April 28, 1993

        Purpose:
         This file contains enVision datalog member functions.

        History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <ev_datalog.hxx>
#include <WaferDescriptor.hxx>

EV_WaferDlog::
EV_WaferDlog()
  : EV_DlogHeaderBase(EV_DLWafer),
    NumDie (0),
    NumTested (0),
    NumPoints (0),
    Points (NULL),
    Xdimension (0),
    Ydimension (0),
    MinX (0),
    MinY (0),
    MaxX (0),
    MaxY (0),
    DisplayMode (EVW_SWBin),
    NumPass (0),
    NumFail (0),
    NumRetest (0),
    Comment (NULL),
    DeviceName (NULL),
    LotID (NULL),
    WaferID (NULL),
    TestYield (TR_NO_FLOAT),
    NormalizedYield (TR_NO_FLOAT)
{
}
boolean EV_WaferDlog::
ForceUserDlog(unsigned32 filter_bits, boolean)
{
    // If user has selected the "dlog all device info" (e.g., to get wafer coords for
    // devices that aren't being sampled by the datalogger), we need to force the
    // EndOfWafer event to generate the appropriate records...
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
       return (EV_CURTP->GetDlogAllDeviceInfo());
    return FALSE;
}

boolean EV_WaferDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_WaferDlog::
Format(evm_BaseDlogMethod* method, FILE* fp, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    if(site == GetDLogSiteInfo().GetMaxSite()
       || site == ev_AllSites)
    {
        method->Wafer(*this, fp, immediate);
    }
}

void EV_WaferDlog::
DebugDump()
{
    fprintf(stderr,"\n\nWafer:\n");
    EV_DlogHeaderBase::DebugDump();
    fprintf(stderr,"    Comment <%s>, DeviceName %s, LotID %s, WaferID %s\n",
            EV_NS(Comment),
            EV_NS(DeviceName),
            EV_NS(LotID),
            EV_NS(WaferID));
    fprintf(stderr,"    NumDie = %d, NumTested = %d, XDim = %d, YDim = %d, Min = (%d, %d), Max = (%d, %d)\n",
            NumDie, NumTested, Xdimension, Ydimension, MinX, MinY, MaxX, MaxY);
    fprintf(stderr,"    NumPass = %d, NumFail = %d, NumRetest = %d, DisplayMode = %s, NumPoints = %d\n",
            NumPass, NumFail, NumRetest, EV_NS(Name (DisplayMode)), NumPoints);
    for (int ii = 0; ii < NumPoints; ii++) {
        fprintf(stderr, "        %3d, %3d - SWBin %4d, HWBin %2d, SerialNumber %6d, DStatus %d\n",
                Points[ii].Xcoord, Points[ii].Ycoord, Points[ii].SWBin, Points[ii].HWBin,
                Points[ii].SerialN, Points[ii].DStatus);
    }
}

EV_WaferDlog::~EV_WaferDlog()
{
    if (Points != NULL) {
        delete Points;
        Points = NULL;
        NumPoints = 0;
    }
}

void EV_WaferDlog::
SetNumDie (int num)
{
    NumDie = num;
}

void EV_WaferDlog::
SetNumPoints (int num)
{
    if (Points != NULL) {
        delete Points;
        Points = NULL;
    }
    if (num > 0) {
        Points = new EV_WaferDataPoint[num];
        memset (Points, char (0), num * sizeof (EV_WaferDataPoint));
    }
    NumPoints = num;
}

void EV_WaferDlog::
SetNumTested (int num)
{
    NumTested = num;
}

void EV_WaferDlog::
SetInfo (int which, int x, int y, int sw_bin, int hw_bin, unsigned sn,
         ev_wfr_TestState stat, boolean retest, ev_SiteNumber site)
{
    if ((which >= 0) && (which < NumPoints)) {
        Points[which].Xcoord = x;
        Points[which].Ycoord = y;
        Points[which].SWBin = sw_bin;
        Points[which].HWBin = hw_bin;
        Points[which].SerialN = sn;
        Points[which].Site = site;
        Points[which].DStatus = stat;

        switch (stat)
        {
          case EV_WaferPass:
            NumPass++;
            break;
          case EV_WaferFail:
            NumFail++;
            break;
          case EV_WaferNotest:
          default:
            break;
        }

        if (retest)
            NumRetest++;
    }
}

void EV_WaferDlog::
SetDimensions (int Xdim, int Ydim)
{
    Xdimension = Xdim;
    Ydimension = Ydim;
}

void EV_WaferDlog::
SetRefCoords (int Xmin, int Ymin, int Xmax, int Ymax)
{
    MinX = Xmin;
    MinY = Ymin;
    MaxX = Xmax;
    MaxY = Ymax;
}

void EV_WaferDlog::
SetComment (const char *comment)
{
    Comment = comment;
}

void EV_WaferDlog::
SetDeviceName (const char *device_name)
{
    DeviceName = device_name;
}

void EV_WaferDlog::
SetLotID (const char *lot_id)
{
    LotID = lot_id;
}

void EV_WaferDlog::
SetWaferID (const char *wafer_id)
{
    WaferID = wafer_id;
}

///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_WaferDlog::
CheckFileOpenEvent()
{
    // Never open a dlog file on end of wafer.
    return FALSE;
}

boolean EV_WaferDlog::
CheckFileCloseEvent()
{
    // Always return FALSE.  If the file frequency is set to one-per-wafer,
    // the file will be closed by the automatic Sublot Summary event generated
    // immediately after EndOfWafer.
    return FALSE;
}

//
///////////////////////////////////////////////////////////////////////////////

