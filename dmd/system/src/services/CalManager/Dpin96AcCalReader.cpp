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

#include "CSCCalibrationIOFactory.h"
#include <vector>

using namespace CSC::DMD::CalManager;

Dpin96AcCalReader* 
Dpin96AcCalReader::getFileReader(int slot,
				   Dpin96AcCalNvmContainer& dpin96AcCALNvmContainer,
				   CSC::DMD::teVenusType venusType  )
{
    return CSCCalibrationIOFactory::getInterface()->getDpin96AcCalReader(slot, dpin96AcCALNvmContainer, venusType);
}
