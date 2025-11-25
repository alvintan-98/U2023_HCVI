// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckRFGenerators.h
// Description: RF32 DCV source file
//


#ifndef RF32CheckRFGenerators_H
#define RF32CheckRFGenerators_H

#include "RF32Base.h"
#include <set>
#include <utility>

static const unsigned short CHECK_MAX_GENS = (unsigned short)RF_GENERATOR_5;

typedef std::set< RFGeneratorM1D > TestedGenerators;
typedef std::set< RFGeneratorM1D >::iterator TestedGeneratorsIter;


struct CHECK_GENERATOR_INFO
{
    RF_GENERATOR    genEnum;
    StringS         nameString;
    BoolS           IsPresent;
    StringS         responseString;
    StringS         resultString;
    StringS         errorString;
};



class RF32CheckRFGenerators : public RF32Base
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters
    void RunGeneratorsSelfTest(CHECK_GENERATOR_INFO GeneratorInfo[]);

    void GetCharParameters();

private:
  TestedGenerators      TestedGeneratorSet;
  BoolS                 EnableSelfTest;

};

#endif

