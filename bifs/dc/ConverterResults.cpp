// ****************************** Unison ***************************************
// Adc.cpp
// Source for Analog-to-Digital conversion functions
// ****************************** Unison ***************************************

#include <VarSupport.h> // This picks up Unison.h
#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include "vector"
#include <UTL_TracerExtensions.h>
#include <errno.h>

namespace UTL {

//##############################################################################
//##########  ConverterResultsS methods      ###################################
//##############################################################################
ConverterResultsS::ConverterResultsS()
{

    MaxWorstDNLError = 0.0;
    MaxWorstDNLErrorIndex = 0;
    MinWorstDNLError = 0.0;
    MinWorstDNLErrorIndex = 0;
    MaxWorstINLError = 0.0;
    MaxWorstINLErrorIndex = 0;
    MinWorstINLError = 0.0;
    MinWorstINLErrorIndex = 0;
    SlopeVoltsPerLSB = 0.0;
    FirstCodeVoltage = 0.0;
    LastCodeVoltage = 0.0;
    Offset = 0.0;
    
}

ConverterResultsS::~ConverterResultsS()
{
}

ConverterResultsS::ConverterResultsS( const ConverterResultsS& c)
{
    MaxWorstDNLError =      c.MaxWorstDNLError;
    MaxWorstDNLErrorIndex = c.MaxWorstDNLErrorIndex;
    MinWorstDNLError =      c.MinWorstDNLError;
    MinWorstDNLErrorIndex = c.MinWorstDNLErrorIndex;
    MaxWorstINLError =      c.MaxWorstINLError;
    MaxWorstINLErrorIndex = c.MaxWorstINLErrorIndex;
    MinWorstINLError =      c.MinWorstINLError;
    MinWorstINLErrorIndex = c.MinWorstINLErrorIndex;
    SlopeVoltsPerLSB =      c.SlopeVoltsPerLSB;
    FirstCodeVoltage =      c.FirstCodeVoltage;
    LastCodeVoltage =       c.LastCodeVoltage;
    Offset =                c.Offset;
    INLResults =            c.INLResults;
    DNLResults =            c.DNLResults;
} // Copy Constructor

ConverterResultsS&
ConverterResultsS::operator =( const ConverterResultsS& that )
{
    if (this != &that)
    {
    // What about the parent classes?

        MaxWorstDNLError =      that.MaxWorstDNLError;
        MaxWorstDNLErrorIndex = that.MaxWorstDNLErrorIndex;
        MinWorstDNLError =      that.MinWorstDNLError;
        MinWorstDNLErrorIndex = that.MinWorstDNLErrorIndex;
        MaxWorstINLError =      that.MaxWorstINLError;
        MaxWorstINLErrorIndex = that.MaxWorstINLErrorIndex;
        MinWorstINLError =      that.MinWorstINLError;
        MinWorstINLErrorIndex = that.MinWorstINLErrorIndex;
        SlopeVoltsPerLSB =      that.SlopeVoltsPerLSB;
        FirstCodeVoltage =      that.FirstCodeVoltage;
        LastCodeVoltage =       that.LastCodeVoltage;
        Offset =                that.Offset;
        INLResults =            that.INLResults;
        DNLResults =            that.DNLResults;
    }
    return *this;
    
} // Assignment operator

//##############################################################################
//##########  ConverterResultsM methods      ###################################
//##############################################################################
ConverterResultsM::ConverterResultsM()
{

    MaxWorstDNLError = 0.0;
    MaxWorstDNLErrorIndex = 0;
    MinWorstDNLError = 0.0;
    MinWorstDNLErrorIndex = 0;
    MaxWorstINLError = 0.0;
    MaxWorstINLErrorIndex = 0;
    MinWorstINLError = 0.0;
    MinWorstINLErrorIndex = 0;
    SlopeVoltsPerLSB = 0.0;
    FirstCodeVoltage = 0.0;
    LastCodeVoltage = 0.0;
    Offset = 0.0;
    
}

ConverterResultsM::~ConverterResultsM()
{
}

ConverterResultsM::ConverterResultsM( const ConverterResultsM& c)
{
    MaxWorstDNLError =      c.MaxWorstDNLError;
    MaxWorstDNLErrorIndex = c.MaxWorstDNLErrorIndex;
    MinWorstDNLError =      c.MinWorstDNLError;
    MinWorstDNLErrorIndex = c.MinWorstDNLErrorIndex;
    MaxWorstINLError =      c.MaxWorstINLError;
    MaxWorstINLErrorIndex = c.MaxWorstINLErrorIndex;
    MinWorstINLError =      c.MinWorstINLError;
    MinWorstINLErrorIndex = c.MinWorstINLErrorIndex;
    SlopeVoltsPerLSB =      c.SlopeVoltsPerLSB;
    FirstCodeVoltage =      c.FirstCodeVoltage;
    LastCodeVoltage =       c.LastCodeVoltage;
    Offset =                c.Offset;
    INLResults =            c.INLResults;
    DNLResults =            c.DNLResults;
} // Copy Constructor

ConverterResultsM&
ConverterResultsM::operator =( const ConverterResultsM& that )
{
    if (this != &that)
    {
    // What about the parent classes?

        MaxWorstDNLError =      that.MaxWorstDNLError;
        MaxWorstDNLErrorIndex = that.MaxWorstDNLErrorIndex;
        MinWorstDNLError =      that.MinWorstDNLError;
        MinWorstDNLErrorIndex = that.MinWorstDNLErrorIndex;
        MaxWorstINLError =      that.MaxWorstINLError;
        MaxWorstINLErrorIndex = that.MaxWorstINLErrorIndex;
        MinWorstINLError =      that.MinWorstINLError;
        MinWorstINLErrorIndex = that.MinWorstINLErrorIndex;
        SlopeVoltsPerLSB =      that.SlopeVoltsPerLSB;
        FirstCodeVoltage =      that.FirstCodeVoltage;
        LastCodeVoltage =       that.LastCodeVoltage;
        Offset =                that.Offset;
        INLResults =            that.INLResults;
        DNLResults =            that.DNLResults;
    }
    return *this;
    
} // Assignment operator

} // Namespace UTL
