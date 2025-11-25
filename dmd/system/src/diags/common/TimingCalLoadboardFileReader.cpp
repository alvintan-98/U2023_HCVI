//_____________________________________________________________________________
//
//  Copyright(c) LTX-Credence  2008
//
//  Version:        1.0
//
//  Date:           Nov 2008
//
//_____________________________________________________________________________
//

#include <sstream>
#include "xercesc/dom/DOMImplementation.hpp"
#include "xercesc/dom/DOMImplementationLS.hpp"
#include "xercesc/framework/MemBufInputSource.hpp"
#include "xercesc/framework/LocalFileFormatTarget.hpp"
#include "xercesc/framework/MemBufFormatTarget.hpp"
#include "CmdDataModel/XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CException.h"
#include "fstream"
#include <vector>
#include <iterator>
#include <iomanip>
#include <algorithm>
#include <xercesc/util/XercesDefs.hpp>
#include <string>
#include "TimingCalLoadboardFileReader.h"
#include <iostream>

using namespace CSC::DMD::CalManager;

TimingCalLoadboardFileReader::TimingCalLoadboardFileReader(std::string const &calFileName) :
  m_calFileName(calFileName), m_errReporter(0)
{
  m_errReporter = new DOMTreeErrorReporter();
}

TimingCalLoadboardFileReader::~TimingCalLoadboardFileReader()
{
  delete m_errReporter;
}

