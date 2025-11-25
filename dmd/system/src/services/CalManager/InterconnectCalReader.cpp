//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2003
//
//  Version:        1.0
//
//  Date:           Oct
//
//_____________________________________________________________________________
//


#include "xercesc/parsers/XercesDOMParser.hpp"
#include "xercesc/dom/DOM.hpp"
#include <iostream>
#include "CSCCalibrationIOFactory.h"
#include <vector>

using namespace CSC::DMD::CalManager;

InterconnectCalReader* 
InterconnectCalReader::getFileReader ( )
{
    return CSCCalibrationIOFactory::getInterface()->
	getInterconnectCalReader ( );
}


