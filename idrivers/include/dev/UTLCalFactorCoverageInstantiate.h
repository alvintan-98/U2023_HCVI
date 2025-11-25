#pragma once
/*************************************************************************\
* (c) Copyright 2023 Cohu Inc.                                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This class is defined in UTLCalFactorCoverage.h
// Want to instantiate the template functions exactly once --> #include
// this file into foo_cal_object.cpp and define the following macro:
// #define CALFACTORCOVERAGE_INSTANTIATE_TEMPLATES FOO::FOO_CAL_OBJECT

#define TTT UTL::CFCoverage::CalFactorCoverage<CALFACTORCOVERAGE_INSTANTIATE_TEMPLATES>
template void TTT::markCurrentState(UTL::PinML pins, UTL::RFSetupModeS1D instr);
template void TTT::dumpStates(UTL::PinML pins, UTL::RFSetupModeS1D instr, const char* fileNamePrefix);
template void TTT::dumpStates(int factorType, const char* header, int chan, std::ostream &stm);
template void TTT::markState(
    const UTL::RFFactorTypeS FactorType,
    const int Key1, const int Key2, const int Key3, const int Key4,
    const int Key5, const int Key6, const int Key7, const int Key8,
    const double Frequency, const LTXC::Cosmos::BitMask& mask);
template void TTT::markState(const UTL::CAL_KEY& key, const LTXC::Cosmos::BitMask& mask);
template void TTT::clearOverallCoverage(void);
template void TTT::dumpOverallCoverage(std::ostream& stm);
#undef TTT
