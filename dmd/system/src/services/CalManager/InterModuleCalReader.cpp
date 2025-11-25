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


#include <xercesc/dom/DOM.hpp>
#include <map>
#include <xercesc/parsers/XercesDOMParser.hpp>
#include <iostream>
#include "CSCCalibrationIOFactory.h"
#include <vector>

using namespace CSC::DMD::CalManager;

InterModuleCalReader* 
InterModuleCalReader::getFileReader (  )
{
    return CSCCalibrationIOFactory::getInterface()->
	getModuleCalReader (  );

}


