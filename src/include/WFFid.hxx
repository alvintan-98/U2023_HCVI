#ifndef WFFID_HXX
#define WFFID_HXX
/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the Format section of PatSetup class
  Created:      01/09/07 Niraj Rangwala
  Source:       /vobs/src/include/WFFid.hxx

*/

#ifndef WF_FORMATS_HXX
#include <WFFormats.hxx>
#endif

#ifndef WFDESCRIPTION_HXX
#include <WFDescription.hxx>  // needed for enum UTL_StateType
#endif 

#include <UNO_FormatSet.h>

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Global constant variables
const int EV_INVALID_WFFID = -1;

// Global function declarations
bool ev_WFF_Deallocate (int format_id);
bool ev_WFF_Deallocate (UNO_WaveformFormat *WFFPtr);

class EV_WFFid;
extern EV_WFFid EV_NullWFFid;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class EV_WFFid
{
public:
    EV_WFFid ();
    EV_WFFid (int format_id);
    EV_WFFid (const char *format_set_name, const char *format_name);
    constexpr EV_WFFid (const EV_WFFid &obj) { waveformformat_index = obj.waveformformat_index; }

    operator int() const;
    EV_WFFid & operator = (const EV_WFFid &wffid);
    int operator == (const EV_WFFid &wffid) const;
    int operator != (const EV_WFFid &wffid) const;
    void Zap ();

    UNO_WaveformFormat *GetData () const;
    evWaveformFormatType GetWaveformFormatType () const;
    const char *GetFormatName () const;

    bool IsUserDefined () const;

private:
    int waveformformat_index;
};

inline void EV_WFFid::Zap () { waveformformat_index = EV_INVALID_WFFID; }
inline EV_WFFid::operator int() const { return waveformformat_index; }
inline EV_WFFid & EV_WFFid::operator = (const EV_WFFid &wffid) { waveformformat_index = wffid; return *this; };
inline int EV_WFFid::operator == (const EV_WFFid &wffid) const { return boolean(waveformformat_index == wffid.waveformformat_index); }
inline int EV_WFFid::operator != (const EV_WFFid &wffid) const { return boolean(waveformformat_index != wffid.waveformformat_index); }

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif
