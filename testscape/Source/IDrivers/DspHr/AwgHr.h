//---------------------------------------------------------------------------------------------------------------------
// AwgHr.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - change status display handling
// 2003-01-08 jvf   SPR LTXun24890 - add connect marker syntax
//---------------------------------------------------------------------------------------------------------------------

#ifndef AwgHr_H
#define AwgHr_H



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DspHr.h"
#include "DspHrBoard.h"


//---------------------------------------------------------------------------------------------------------------------
// AwgHR Class
//---------------------------------------------------------------------------------------------------------------------
class StiTestHeadBoard;
class StiMessageList;

class IDRIVERS_API AwgHR: public DspHR
{
  public:

  // driver calls
  #ifndef NO_STRAIGHT_IAPI
  STISTATUS BoardInit       (UINT slot);
  static  STISTATUS BoardInit       (UINT slot, BOOL memory /*= FALSE*/);
  static  STISTATUS Connect         (UINT slot, UINT pin, AWGHR_CONNECTIONTYPE connection);
  static  STISTATUS ConnectMarker   (UINT slot, UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line);
  static  STISTATUS Disconnect      (UINT slot, UINT pin);
  static  STISTATUS EnableMarker    (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
  static  STISTATUS LoadMarker      (UINT slot, UINT pin, DSPHR_MARKERTYPE marker, char *pattern, ULONG points,
                                      USHORT *data);
  static  STISTATUS LoadWaveform    (UINT slot, UINT pin, const char *waveform, ULONG points, double *data,
                                      float maxvolt = 0.0f);
  static  STISTATUS SelectClock     (UINT slot, UINT pin, DSPHR_CLOCKSELECT clock);
  static  STISTATUS SetClock        (UINT slot, DSPHR_DDSTYPE dds, double frequency);
  static  STISTATUS SetDCOutput     (UINT slot, UINT pin, double value);
  static  STISTATUS SetFilter       (UINT slot, UINT pin, AWGHR_FILTERTYPE filter);
  static  STISTATUS SetOffset       (UINT slot, UINT pin, float offset);
  static  STISTATUS SetPClock       (UINT slot, DSPHR_PCLOCKMODE mode, double frequency);
  static  STISTATUS Start           (UINT slot, UINT pin, const char *waveform, DSPHR_TRIGGERSRC trigger = DSPHR_TRIGGER_CPU,
                                      USHORT loop = 0);
  static  STISTATUS Stop            (UINT slot, UINT pin);
  #endif                            
                                    
  #ifdef PINMAP_IAPI                
          STISTATUS Connect         (const char* name, AWGHR_CONNECTIONTYPE connection);
          STISTATUS ConnectMarker   (const char* name, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line);
          STISTATUS DisableMarker   (const char* name, DSPHR_MARKERTYPE marker);
          STISTATUS Disconnect      (const char* name);
          STISTATUS EnableMarker    (const char* name, DSPHR_MARKERTYPE marker);
          STISTATUS LoadData        (const char* name, char *waveform, ULONG points, MultiSiteArray<ULONG>& data);
          STISTATUS LoadData        (const char* name, char *waveform, ULONG points, ULONG *data);
          STISTATUS LoadMarker      (const char* name, DSPHR_MARKERTYPE marker, char *pattern, ULONG points,
                                      USHORT *data);
          STISTATUS LoadMarker      (const char* name, DSPHR_MARKERTYPE marker, char *pattern, ULONG points,
                                      MultiSiteArray<unsigned short>& data);
          STISTATUS LoadWaveform    (const char* name, char *waveform, ULONG points, MultiSiteArray<double>& data,
                                      float maxvolt = 0.0f);
          STISTATUS LoadWaveform    (const char* name, char *waveform, ULONG points, double *data,
                                      float maxvolt = 0.0f);
          STISTATUS SelectClock     (const char* name, DSPHR_CLOCKSELECT clock);
          STISTATUS SetDCOutput     (const char* name, double value);
          STISTATUS SetDCOutput     (const char* name, MultiSiteDouble value);
          STISTATUS SetFilter       (const char* name, AWGHR_FILTERTYPE filter);
          STISTATUS SetOffset       (const char* name, float offset);
          STISTATUS SetOffset       (const char* name, MultiSiteFloat offset);
          STISTATUS Start           (const char* name, char *waveform, DSPHR_TRIGGERSRC trigger = DSPHR_TRIGGER_CPU,
                                      USHORT loop = 0);
          STISTATUS Stop            (const char* name);
          STISTATUS Trigger         (const char* name);
  #endif

  STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line); 

  // calibration calls
  static  STISTATUS SetOffsetOffset (UINT slot, UINT pin, UINT connection, double offset);
  static  STISTATUS SetOffsetGain   (UINT slot, UINT pin, UINT connection, double gain);
  static  STISTATUS SetSourceOffset (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double offset);
  static  STISTATUS SetSourceGain   (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double gain);
                                    
  // generic calls                  
  StiAwgHRBoard*    GetBoard        (UINT slot);
  const char*       GetTraceId      (void) {return "AwgHR Driver";}
  const char*       GetTraceModule  (void) {return "AwgHR Driver API";}
  static BOOL       IsAwgHR         (UINT slot);
  BOOL              IsThis          (UINT slot);
};

#endif
