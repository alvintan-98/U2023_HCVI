#ifndef WF_FORMATS_HXX
#define WF_FORMATS_HXX

/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the Format section of PatSetup class
  Created:      01/09/07 Niraj Rangwala
  Source:       /vobs/src/include/WFFormats.hxx

*/

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef PRIMITIVE_ARRAYS_HXX
#include <PrimitiveArrays.hxx>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#ifndef WFDESCRIPTION_HXX
#include <WFDescription.hxx>
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

enum EVW_FMT_USAGE {
    EVW_FMT_VIRGIN       = 0x00000000,
    EVW_FMT_USER_DEFINED = 0x00000001, // Set bit if it is not BUILT IN
    EVW_FMT_FORMAT_USED  = 0x00000002, // Set bit if this is used format in EV_CURRTP
    EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE = 0x00000004 // Set bit if format has changed and its EventType needs to be recomputed
};

enum evWaveformFormatType {  
    evwft_InvalidFormat,
    evwft_DriveFormat,
    evwft_CompareFormat
};

enum EV_FormatFilter { 
    EV_INVALID_FILTER = 0x00000000,   // invalid format filter selection
    EV_USED_FORMATS = 0x00000001,     // Only used format in the current test program
    EV_ALL_FORMATS = 0x00000002       // all formats
};

const char *GetWaveformFormatTypeName (evWaveformFormatType format_type);

// ---------------------------------------------------------------------------

struct evEventUsage {
    int8 NumDriveMarkers;
    int8 NumCompareMarkers;

    evEventUsage () : NumDriveMarkers (0), NumCompareMarkers (0) { }
    evEventUsage (int16 MixedMarkers) : NumDriveMarkers (static_cast<int8>((MixedMarkers >> 8) & 0xFF)), NumCompareMarkers (static_cast<int8>(MixedMarkers & 0xFF)) { }
    operator int () const { return ((NumDriveMarkers << 8) | (NumCompareMarkers)); }
    void DebugDump (FILE *fout, int indent) const;
};

// ---------------------------------------------------------------------------

struct evDrvCmpMarkerUsage {
    evEventUsage DrvMarkers;
    evEventUsage CmpMarkers;

    evDrvCmpMarkerUsage () : DrvMarkers (), CmpMarkers () { }
    evDrvCmpMarkerUsage (int MixedMarkers) : DrvMarkers (static_cast<int16>((MixedMarkers >> 16) & 0xFFFF)), CmpMarkers (static_cast<int16>(MixedMarkers & 0xFFFF)) { }
    operator int () const { return (((int)DrvMarkers) << 16 | ((int)CmpMarkers)); }
    int TotalNumDrvMarkers () const { return (DrvMarkers.NumDriveMarkers + CmpMarkers.NumDriveMarkers); }
    int TotalNumCmpMarkers () const { return (DrvMarkers.NumCompareMarkers + CmpMarkers.NumCompareMarkers); }
    void DebugDump (FILE *fout, int indent) const;
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class EVO_WaveformFormat : public BaseSymbol {
private:
    int                       formatId;
    evWaveformFormatType      formatType;
    sm_chrptr                 formatName;
    int                       numEvents;
    ByteArray                 eventIds;
    Chrptr1dArray             eventNames;
    EVW_FMT_USAGE	      formatFlag;

    EVO_WaveformFormat (const EVO_WaveformFormat &other); // Copy constructor (Not implemented)
    EVO_WaveformFormat &operator= (const EVO_WaveformFormat &other); // Assignment operator (Not implemented)
    ~EVO_WaveformFormat ();

    friend bool ev_WFF_Deallocate (int format_id);

public:
    EVO_WaveformFormat (void);
    EVO_WaveformFormat (const char *fmtName);
    EVO_WaveformFormat (const char *fmtName, evWaveformFormatType fmtType);

    operator int() const;
    evWaveformFormatType GetWaveformFormatType () const;
    bool SetWaveformFormatType (evWaveformFormatType format_type);
    const char *GetFormatName () const;
    int GetNumEvents () const;
    UTL_StateType GetEvent (int index) const;
    bool SetEvent (int index, UTL_StateType event);
    const char *GetEventName (int index) const;
    bool SetEventName (int index, const char *event_name);

    bool IsUserDefined () const;
    bool IsFormatUsed () const;
    EVW_FMT_USAGE   GetFormatFlag () const;
    void SetFormatFlag (EVW_FMT_USAGE   bits);
    void ResetFormatFlag (EVW_FMT_USAGE   bits);
    bool HasFormatFlag (EVW_FMT_USAGE   bits) const;

protected:
    virtual void DebugDump__vtl (FILE *fout = stderr, unsigned int indent = 0, const char *select = NULL) const;
};

inline EVW_FMT_USAGE EVO_WaveformFormat::GetFormatFlag () const      { return formatFlag; }
inline void EVO_WaveformFormat::SetFormatFlag (EVW_FMT_USAGE bits)	{ formatFlag = (EVW_FMT_USAGE) (formatFlag | bits); }
inline void EVO_WaveformFormat::ResetFormatFlag (EVW_FMT_USAGE bits)	{ formatFlag = (EVW_FMT_USAGE) (formatFlag & ~bits); }
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif
