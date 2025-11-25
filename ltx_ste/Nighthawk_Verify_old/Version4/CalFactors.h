#ifndef _CALFACTOR_SIMPLE_H_
#define _CALFACTOR_SIMPLE_H_

#include <Unison.h>

extern  GlobalFloatM    SourceCF;
extern  GlobalFloatM    MeasureCF;

class   CalFactorNH
{
public:
    CalFactorNH();
    ~CalFactorNH();

    static  void        Load_Calibrationfactors    (  );
    static  void        GetCalFactor_LB_SRC        ( PinM nh_port, FloatS nh_frequency,  FloatM &nh_port_calfactor);
    static  void        GetCalFactor_LB_MSR        ( PinM nh_port, FloatS nh_frequency,  FloatM &nh_port_calfactor);
    static  void        GetCalFactor_LB_LJC        ( PinM nh_port, FloatS nh_frequency,  FloatM &nh_port_calfactor);
	 static  void        SetCalFactor_LB_SRC        ( PinM nh_port, FloatS nh_frequency,  FloatM nh_port_calfactor);
	 static  void        SetCalFactor_LB_MSR        ( PinM nh_port, FloatS nh_frequency,  FloatM nh_port_calfactor);
	 static  void        SetCalFactor_LB_LJC        ( PinM nh_port, FloatS nh_frequency,  FloatM nh_port_calfactor);

};
extern CalFactorNH CALFACTORNH;


#endif
