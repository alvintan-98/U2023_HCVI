//
//------------------------------------------------------------------------------
//
// This class is responsible for reading the tg calibration
// values for the DPIN96.
//
//------------------------------------------------------------------------------
//

#include <unistd.h>
#include <sstream>
#include <iomanip>

#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <iterator>

#include <cstdio>

#include <xercesc/dom/DOM.hpp>
#include <xercesc/dom/DOMImplementation.hpp>
#include <xercesc/dom/DOMImplementationLS.hpp>

#include <xercesc/parsers/XercesDOMParser.hpp>
#include <xercesc/framework/MemBufInputSource.hpp>
#include <xercesc/framework/LocalFileFormatTarget.hpp>
#include <xercesc/framework/MemBufFormatTarget.hpp>


#include "CmdDataModel/XStrUtil.h"
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>

#include <fstream>
#include <iostream>

#include "OutputImpl.h"

#include <xercesc/util/XercesDefs.hpp>
#include "system/include/services/CalManager/Dpin96AcCalReader.h"

//------------------------------------------------------------------------------
//

using namespace std;
using namespace CSC::DMD::CalManager;

