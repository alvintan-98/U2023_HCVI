//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_TestProg.cxx
// Created: Jan 18, 2000
// Description:
//
//   This file contains the functions that are called from enVison to access the
//   physical driver during pattern compile.
#include <map>
#include <vector>
#include <string>
#include <iostream> 
#include <unistd.h>
#include <SACDigital.h>
#include <dev/UTLCommonPatTypes.h>
#include <Xm/Xm.h>


using namespace std;

bool UTL_PatternTask(int task, unsigned int id, int /*not used */)
{
    bool status(false);
    switch(task) {
    case(UTL_SetupPatternTranslation) :
        {
            vector<SACDigital*>::iterator dig_iter;
            for(dig_iter = SACDigitals.begin(); dig_iter != SACDigitals.end(); dig_iter++){
                (*dig_iter)->SAC_SetupTranslation(id); 
            }
        }
        status = true;
        break;
    case(UTL_TranslatePattern) :
        {
            vector<SACDigital*>::iterator dig_iter;
            for(dig_iter = SACDigitals.begin(); dig_iter != SACDigitals.end(); dig_iter++){
                (*dig_iter)->SAC_Translate(id); 
            }
        }
        status = true;
        break;

    case UTL_DestructPattern:
        {
            vector<SACDigital*>::iterator dig_iter;
            for(dig_iter = SACDigitals.begin(); dig_iter != SACDigitals.end(); dig_iter++){
                (*dig_iter)->SAC_DestructPattern(id); 
            }
        }
        status = true;
        break;
    default:
        status = false;
        break;
    }

    return status;
}
