#ifndef _GPIBSA_SIMPLE_H_
#define _GPIBSA_SIMPLE_H_

#include "Unison.h"
//#include "peekPoke.h"
//#include "ppCmds.h"
//#include "AWGSimple.h"

#define     GPIB_Addr_SpecAn        18
#define	    GPIB_MAX_STRING_LEN	    256
#define     GPIB_wait_time          0.300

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
        FloatS      SetMeasSpecAn   ( FloatS center_freq , FloatS ref_level );
        void        InventorySpecAn ();
    private:




};

extern GpibSpecAn GPIBSPECAN;

#endif
