#include <Unison.h>

    void        runCal();
    void        Calibrate_IQ_Static         (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata);
    void        Calibrate_IQ_Static_inc     (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata);
    void        Calibrate_IQ_Static_inc_MK  (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata);
    void        Calibrate_IQ_Skew_inc       (FloatS rf_freq, FloatS swg_lpf, FloatM1D &caldata);
    
    void        dlogResults     (const FloatM3D &caldata, FloatS freqStart, FloatS freqStep);
    void        dlogHeader      ();
    
    IntSL       getRfSwgSlotNumbers (PinM RFpin);  
    void        disableSites        ();
    
    StringS     GetSwgInfo      ();
    StringS     GetGenInfo      ();
    StringS     GetConnectionMap();

