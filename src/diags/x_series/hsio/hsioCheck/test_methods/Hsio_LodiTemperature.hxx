
//
// Hsio_LodiTemperature.hxx
// Oct 12, 2010
// Kurt R. Bunce
// 
// Moving The Lodi Temperature portion of Adel's Temperature test to the Common Directory
// so that we can run it from the verifier as well
// 
#ifndef       HSIO_LODI_TEMPERATURE_H
#define       HSIO_LODI_TEMPERATURE_H

#include "dcvTask.hxx"
extern DcvStatus LodiTemperature (EV_Pgid pinId, double max_temp_value, int tid);

#endif //     HSIO_LODI_TEMPERATURE_H
