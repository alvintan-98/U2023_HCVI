////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//      Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                     San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The USA.       //
//                     All Rights Reserved.                                   //
//                                                                            //
//    LTX reserves all rights, title and interest with respect to copying,    //
//    modification or the distribution of such software programs and          //
//    associated  documentation.                                              //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
//
// Author: Ben White
// Module: TMU_CalValues.cxx
// Created: Apr 23, 2007
// Description:
//         TMU calibration objects implementation.
//
// History:
//   2007-APR-23 bjw Created
//
///////////////////////////////////////////////////////////////////////////////

#include "TMU_CalValues.hxx"


// Implementation for DC Cal member functions

void  TMU_CalValues::SetTrimpot25VCal(unsigned int pin, int value)
{
   // Per agreement with Ben, Katie, & Ken on 2007-JUN-06, all of the accessor
   // functions in this class will accept input arg 0 <= pin <= 11.
   // Okay to remove the commented-out lines AFTER updating all client code
   // that calls this function.
   //pin -= FXTMU1_A;

   MYASSERT(pin < FXTMU_TOTAL_INPUTS_PER_TESTER);
   Trimpot_25V[pin] = value;
}

void  TMU_CalValues::SetTrimpot100VCal(unsigned int pin, int value)
{
   //pin -= FXTMU1_A;
   MYASSERT(pin < FXTMU_TOTAL_INPUTS_PER_TESTER);
   Trimpot_100V[pin] = value;
}

int  TMU_CalValues::GetTrimpot25VCal(unsigned int pin)
{
   //pin -= FXTMU1_A;
   MYASSERT(pin < FXTMU_TOTAL_INPUTS_PER_TESTER);
   return(Trimpot_25V[pin]);
}

int  TMU_CalValues::GetTrimpot100VCal(unsigned int pin)
{
   //pin -= FXTMU1_A;
   MYASSERT(pin < FXTMU_TOTAL_INPUTS_PER_TESTER);
   return(Trimpot_100V[pin]);
}

double TMU_CalValues::GetLevelGain(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC)
{
   // We need this to make the first FXTMU enum value = 0, so it can act as an
   // array index.
   //input -= FXTMU1_A;

   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   return(Level_gain[input][DAC][path][filter]);
}

double TMU_CalValues::GetLevelOffset(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   return(Level_offset[input][DAC][path][filter]);
}

void  TMU_CalValues::SetLevelGain(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double gain)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   Level_gain[input][DAC][path][filter] = gain;
}

void  TMU_CalValues::SetLevelOffset(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double offset)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   Level_offset[input][DAC][path][filter] = offset;
}

double TMU_CalValues::GetHystGain(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   return(Hysteresis_gain[input][DAC][path][filter]);
}

double TMU_CalValues::GetHystOffset(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   return(Hysteresis_offset[input][DAC][path][filter]);
}

void  TMU_CalValues::SetHystGain(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double gain)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   Hysteresis_gain[input][DAC][path][filter] = gain;
}

void  TMU_CalValues::SetHystOffset(unsigned int input, MSD_TMU_PATH path,
      MSD_TMU_FILTER filter, MSD_TMU_LEVEL_DAC DAC, double offset)
{
   //input -= FXTMU1_A;
   MYASSERT(input   < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT(DAC    < MSD_TMU_INVALID_DAC);
   MYASSERT(path   < MSD_TMU_DISCONNECTED_PATH);
   MYASSERT(filter < MSD_TMU_FILTER_NOT_SPECIFIED);

   Hysteresis_offset[input][DAC][path][filter] = offset;
}

