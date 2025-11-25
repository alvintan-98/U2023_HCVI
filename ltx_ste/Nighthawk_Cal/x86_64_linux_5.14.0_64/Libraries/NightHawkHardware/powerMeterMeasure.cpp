#include <stdio.h>
#include <stdlib.h>
#include "PowerMeter.h"



int main()
{

    NhPowerMeter meter;
    
    while(1)
    {
    double pwr = meter.MeasurePowerDbm(5.445e9); 
    printf("power = %f\n", pwr);
    }

    return(0); 


}
