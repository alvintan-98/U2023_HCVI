#ifndef _GPIBSA_SIMPLE_H_
#define _GPIBSA_SIMPLE_H_

#include    "Unison.h"
//#include    "NhSource.h"

#include    "profileTT.h"
#include    "TimerP.h"

#define     GPIB_Addr_Gen           10
#define     GPIB_Src_Side           1
#define     GPIB_Src_Side_B         2
#define     GPIB_Addr_SpecAn        18
#define	    GPIB_MAX_STRING_LEN	    256
#define     GPIB_wait_time          0.0500  // 0.300

class GpibSpecAn  // : public GPIBSPECAN
{

    public:
        GpibSpecAn();
       ~GpibSpecAn();

        void        ClearSpecAn     ();
        void        SetCenterFreq   ( FloatS center_freq);
        void        SetFreqSpan     ( FloatS freq_span);
        void        SetFreqBW       ( FloatS freq_bw );
        void        SetFreqRange    ( FloatS start_freq , FloatS stop_freq);
        void        SetRefLevel     ( FloatS SetRefLevel);
        void        SetupSpecAn     ( FloatS center_freq , FloatS freq_span , FloatS ref_level );
        FloatS      SetMeasSpecAn   ( FloatS center_freq , FloatS ref_level , IntS extra_wait );
        FloatS      SetMeasSpecAn   ( FloatS center_freq , FloatS ref_level );
        FloatS      SetMeasSpecAn2  ( FloatS center_freq , FloatS ref_level );
        FloatS      SetMeasSpecAn3  ( FloatS center_freq , FloatS ref_level , IntS extra_wait , FloatS &meas_freq );
        void        InventorySpecAn ();
    private:




};

extern GpibSpecAn GPIBSPECAN;

#endif
