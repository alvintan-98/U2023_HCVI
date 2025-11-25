#pragma once
#include "xercesc/dom/DOM.hpp"
#include "xercesc/parsers/XercesDOMParser.hpp"
#include <iostream>
#include <string>
#include "CSCXmlFileReader.h"
#include <vector>
#include <iterator>
#include <xercesc/dom/DOM.hpp>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <xercesc/util/XercesDefs.hpp>
#include "TimingCalLoadboardContainer.h"

namespace CSC {
  namespace DMD {
    namespace CalManager {

	    class TimingCalLoadboardFileReader {
	    public:
        TimingCalLoadboardFileReader(std::string const &calFileName);
        ~TimingCalLoadboardFileReader();

	    private:

        std::string const           m_calFileName;
        std::string                 m_partNumber;
        std::string                 m_boardRevision;
        CSCXmlFileReader            m_xmlReader;
        SlotDeltaContainer          m_slotDeltaContainer;
        DOMTreeErrorReporter*       m_errReporter;
        int                         m_currentSlot;
	    };
    } // CalManager
  } // DMD
} // CSC
