
//
// HsioLevelsCal.cxx
// Kurt R. Bunce
// January 28, 2010
// 
// We need a little bit of stuff in the Calibrain Directory.  Most Levels code
// is in hsoiCommon because it is shared between the Checker, Verifier and
// Calibrator.
// 
// This is the code that needs to know about the cal structures.
// 
#include "HsioLevelsCal.hxx"
#include "HsioDCVcalData.hxx"

void HsioTrueLevelCalSaver::save(EV_Pgid pin, HsioBoardCalData::levelBase &adj)
{
    HsioDCVcalData cal;

    cal.SetXML(pin, adj);
}
void HsioTrueLevelCalSaver::get(EV_Pgid pin, HsioBoardCalData::levelBase &adj)
{
    HsioDCVcalData cal;

    cal.GetXML(pin, adj);
}
