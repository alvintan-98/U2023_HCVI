#ifndef MSDPINTS_H
#define MSDPINTS_H

#include <register_names.h>
#include "EVm_Include.h"

// Why marker events, marker times, user times, user formats?
// The user specifies MSD formats (driver and compare) and MSD event times 
// (drive: on, start, stop, off; compare: start, stop). Then the formats get
// converted to events for specific markers (TGs). The MSD times also get 
// mapped to the times for those markers. The hardware is programmed via writing
// the marker times in software registers that represent marker events.
 
class EVm_MsdPinTS 		    // Shadow area for per-pin MSD timing sets
{
    MSD_DRVFMT DriveFormat;         // Drive format
    MSD_CMPFMT CompareFormat;       // Compare format
    MSD_CMP_TYPE CompareType;       // Strobe or window
    
    // The following array keeps the times as defined by the user, before 
    // figuring out the marker assignments:
    float EventTime[MSD_MARKER_EVENT_NUM];
    
    // The following arrays hold the register names designating the events for 
    // each marker and pattern data 0 and 1:
    reg_names TGDEvent0[MSD_DRV_MARKER_NUM]; // Alias 0
    reg_names TGDEvent1[MSD_DRV_MARKER_NUM]; // Alias 1   
    reg_names TGCEvent0[MSD_CMP_MARKER_NUM]; // Alias L and M
    reg_names TGCEvent1[MSD_CMP_MARKER_NUM]; // Alias H and V   
    
    // The following arrays store the marker timing:
    float TGDTime[MSD_DRV_MARKER_NUM];       // Driver markers
    float TGCTime[MSD_CMP_MARKER_NUM];       // Compare markers

    
    MSD_UPDATE_STATUS T0PeriodStatus;  // Indicates if the timeset period 
    				       // needs to be reprogrammed.  
    MSD_UPDATE_STATUS C0PeriodStatus;  // Indicates if the sync clock period 
    				       // needs to be reprogrammed.				  
    MSD_UPDATE_STATUS DriveStatus;     // Indicates if the drive format and
    				       // markers need to be reprogrammed.  
    MSD_UPDATE_STATUS CompareStatus;   // Indicates if the compare format and
                                       // markers need to be reprogrammed.  
public:

    EVm_MsdPinTS ();
    void Init ();

    // MSD formats:
    void SetDriveFormat (MSD_DRVFMT format);
    MSD_DRVFMT GetDriveFormat () 
        {return DriveFormat; }

    void SetCompareFormat (MSD_CMPFMT format, MSD_CMP_TYPE type);
    MSD_CMPFMT GetCompareFormat () 
        {return CompareFormat; }
    MSD_CMP_TYPE GetCompareType () 
        {return CompareType; }

    // Event times:
    void SetEventTime (MSD_MARKER_EVENT event, float time);

    // Drive marker event registers:
    void SetDriveEvent0 (MSD_DRV_MARKER marker, reg_names event) 
        {TGDEvent0[marker] = event;}
    void SetDriveEvent1 (MSD_DRV_MARKER marker, reg_names event) 
        {TGDEvent1[marker] = event;}
    reg_names GetDriveEvent0 (MSD_DRV_MARKER marker) 
        {return TGDEvent0[marker];}
    reg_names GetDriveEvent1 (MSD_DRV_MARKER marker)
        {return TGDEvent1[marker];}

    // Compare marker event registers:
    void SetCompareEvent0 (MSD_CMP_MARKER marker, reg_names event) 
        {TGCEvent0[marker] = event;}
    void SetCompareEvent1 (MSD_CMP_MARKER marker, reg_names event) 
        {TGCEvent1[marker] = event;}
    reg_names GetCompareEvent0 (MSD_CMP_MARKER marker) 
        {return TGCEvent0[marker];}
    reg_names GetCompareEvent1 (MSD_CMP_MARKER marker) 
        {return TGCEvent1[marker];}

    // Drive marker times:
    void SetDriveTime (MSD_DRV_MARKER marker, float time) 
        {TGDTime[marker] = time;}
    float GetDriveTime (MSD_DRV_MARKER marker)	      
        {return TGDTime[marker];}

    // Compare marker times:
    void SetCompareTime (MSD_CMP_MARKER marker, float time) 
        {TGCTime[marker] = time;}
    float GetCompareTime (MSD_CMP_MARKER marker) 
        {return TGCTime[marker];}

    // Status flags:
    void SetT0PeriodStatus(const MSD_UPDATE_STATUS sts)
    	{T0PeriodStatus = sts;}
    bool IsT0PeriodDirty()
    	{return T0PeriodStatus == MSD_UPDATE_NEEDED;}
    bool IsT0PeriodValid()
    	{return T0PeriodStatus != (MSD_UPDATE_STATUS)TR_NO_INT;}

    void SetC0PeriodStatus(const MSD_UPDATE_STATUS sts)
    	{C0PeriodStatus = sts;}
    bool IsC0PeriodDirty()
    	{return C0PeriodStatus == MSD_UPDATE_NEEDED;}
    bool IsC0PeriodValid()
    	{return C0PeriodStatus != (MSD_UPDATE_STATUS)TR_NO_INT;}

    void SetDriveStatus(const MSD_UPDATE_STATUS sts)
    	{DriveStatus = sts;}
    bool IsDriveDirty()
    	{return DriveStatus == MSD_UPDATE_NEEDED;}
    bool IsDriveValid()
    	{return DriveStatus != (MSD_UPDATE_STATUS)TR_NO_INT;}

    void SetCompareStatus(const MSD_UPDATE_STATUS sts)
    	{CompareStatus = sts;}
    bool IsCompareDirty()
    	{return CompareStatus == MSD_UPDATE_NEEDED;}
    bool IsCompareValid()
    	{return CompareStatus != (MSD_UPDATE_STATUS)TR_NO_INT;}
};
#endif // MSDPINTS_H
