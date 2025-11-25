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

#include <unistd.h>
#include <string>

#include <xercesc/dom/DOM.hpp>
#include <vector>
#include <map>
#include <xercesc/parsers/XercesDOMParser.hpp>
#include <iostream>
#include "CSCCalibrationIOFactory.h"

using namespace CSC::DMD::CalManager;

InterSlotCalReader* 
InterSlotCalReader::getFileReader (  )
{
    return CSCCalibrationIOFactory::getInterface()->
	getSlotCalReader (  );

}


