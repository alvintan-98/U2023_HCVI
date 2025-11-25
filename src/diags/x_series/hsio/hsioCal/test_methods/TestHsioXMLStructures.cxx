//
// TestHsioXMLStructures.cxx
// Kurt R. Bunce
// February 2, 2010
// 
// The first version of this file was deleted during a build
// With this one, we are simply generating example code showing how to use
// the Cal Structure system
// 
#include "HsioDCVcalData.hxx"
#include "HsioDcvLibrary.hxx"
#include <time.h>
#include <sstream>
#include <fstream>

// 
// This is how initialization can get data from the XML files and write it to hardware.
// 

void TryWrHardware (EV_Pgid pgrp)
{
    HsioPinGroupFilter filt(pgrp, 5);
    EV_Pgid pin;
    evPinIterator pinInfo(filt.ForceWire(0));

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
    {
        HsioBoardCalData cal;

        cal.setRegisters(pin.GetTCNum());
    }
}
void set_pair (HsioBoardCalData::ppmuBase::gainOff &goff, double mult, double x)
{
    goff.m_gain = mult*exp(x);
    goff.m_offset = mult*exp(x + 0.5);
}
//
// This is how a calibration task stores its resulting values in the XML system
// 
void TryStoreXML   (EV_Pgid pgrp)
{
    HsioBoardCalData::ppmuFV      FV ;
    HsioBoardCalData::ppmuMV      MV ;
    HsioBoardCalData::ppmuFI      FI ;
    HsioBoardCalData::ppmuMI      MI ;
    HsioBoardCalData::ppmuVclamp  Vcl;
    HsioBoardCalData::ppmuIclamp  Icl;
    double 
        x = 0, 
        step = 0.5 / pgrp.NumPins();
    EV_Pgid pin;
    evPinIterator pinInfo(pgrp);

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
    {
        int m = 0;

        set_pair (FV.m_go         , ++m, x);
        set_pair (MV.m_go         , ++m, x);
        set_pair (FI.m_32ma.m_neg , ++m, x);
        set_pair (FI.m_32ma.m_pos , ++m, x);
        set_pair (FI.m_8ma.m_neg  , ++m, x);
        set_pair (FI.m_8ma.m_pos  , ++m, x);
        set_pair (MI.m_32ma.m_cmrr, ++m, x);
        set_pair (MI.m_32ma.m_neg , ++m, x);
        set_pair (MI.m_32ma.m_pos , ++m, x);
        set_pair (MI.m_8ma.m_cmrr , ++m, x);
        set_pair (MI.m_8ma.m_neg  , ++m, x);
        set_pair (MI.m_8ma.m_pos  , ++m, x);
        set_pair (Vcl.m_hi        , ++m, x);
        set_pair (Vcl.m_lo        , ++m, x);
        set_pair (Icl.m_32ma.m_hi , ++m, x);
        set_pair (Icl.m_32ma.m_lo , ++m, x);
        set_pair (Icl.m_8ma.m_hi  , ++m, x);
        set_pair (Icl.m_8ma.m_lo  , ++m, x);
        x += step;

        HsioDCVcalData cal;

        cal.SetXML(pin, FV );
        cal.SetXML(pin, MV );
        cal.SetXML(pin, FI );
        cal.SetXML(pin, MI );
        cal.SetXML(pin, Vcl);
        cal.SetXML(pin, Icl);
    }
}

//
// This exports the data to a Microsoft Excel Spread Sheet
// 
void TryDumpXML    (EV_Pgid pgrp)
{
    time_t rawtime;

    time (&rawtime);

    struct tm  timeBuf;
    struct tm  *stime= localtime_r(&rawtime,&timeBuf);
    std::ostringstream ost;

    ost << "/u/kbunce/Envision/Hsio/DumpXml-" 
        << stime->tm_mon << '-' << stime->tm_mday << '-' << stime->tm_year + 1900 << '-'
        << stime->tm_hour << '-' << stime->tm_min << '-' << stime->tm_sec << ".txt";

    std::ofstream of(ost.str().c_str());

    of << "Pin\tClass\tRange\tMember\tItem\tValue" << std::endl;
}

