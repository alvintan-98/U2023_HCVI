// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCheckRFGenerators.h
// Description: RAVEN DCV source file
//


#pragma once

#include "RAVENBase.h"
#include <set>
#include <utility>

static const unsigned short CHECK_MAX_GENS = (unsigned short)RF_GENERATOR_5;

typedef set<RFGeneratorM1D> TestedGenerators;
typedef set<RFGeneratorM1D>::iterator TestedGeneratorsIter;


struct CHECK_GENERATOR_INFO
{
    RF_GENERATOR    genEnum;
    StringS         nameString;
    BoolS           IsPresent;
    StringS         responseString;
    StringS         resultString;
    StringS         errorString;
};



class RAVENCheckRFGenerators : public RAVENBase
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    BoolS IsGeneratorTested(RFGeneratorM1D generatorID);  // checks that the Generator is tested, returns true if tested, otherwise returns false

    void AddGeneratorIsTested(RFGeneratorM1D generatorID);  //  adds the Generator to the set of tested Generators

    void RunGeneratorsSelfTest(CHECK_GENERATOR_INFO GeneratorInfo[]);

    void GetCharParameters();

private:
    TestedGenerators      TestedGeneratorSet;
    BoolS                 EnableSelfTest;

};


