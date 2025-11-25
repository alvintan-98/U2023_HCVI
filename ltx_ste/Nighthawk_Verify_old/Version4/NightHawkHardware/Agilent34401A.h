#ifndef _AGILENT_DMM_H_
#define _AGILENT_DMM_H_

#include "Unison.h"

#define DMM_GPIB_ADDRESS 22



class CalDmm
{

    public:
        CalDmm();
        CalDmm(bool init);
        ~CalDmm();

        int InitMeter();
        bool IsMeterInitialized();
        
        std::string GetMeterIdString();
        
        double MeasureV( unsigned avgs);
    
    
    
    private:
        std::string m_MeterIdString;  
        bool m_initOk;
        
        double  StringToDouble( const char *string_val);
    


};


 










#endif
