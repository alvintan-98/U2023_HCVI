#pragma once
#ifndef __INTERCONNECT_CAL_FILE_READER_IMP_H__
#define __INTERCONNECT_CAL_FILE_READER_IMP_H__

#include <xercesc/dom/DOM.hpp>
#include <xercesc/parsers/XercesDOMParser.hpp>

#include <iostream>
#include <map>
#include <vector>

#include "CSCXmlFileReader.h"
#include <iterator>
#include <iomanip>
#include <algorithm>
#include "CalUtility.h"
#include <string>
#include <sstream>
#include "InterconnectCalReader.h"
#include "xercesc/parsers/XercesDOMParser.hpp"
#include "xercesc/dom/DOM.hpp"
#include <xercesc/util/XercesDefs.hpp>

#include "InterconnectCalContainer.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class InterconnectCalFileReaderImp : public InterconnectCalReader {
	    public:
		InterconnectCalFileReaderImp ( const std::string& interconnectCalFile );

		~InterconnectCalFileReaderImp ( );

		virtual void runTest ( );

		virtual void display ( std::ostream& oStream,
				       bool scaled );

		virtual void readCalFile ( );

		virtual double getCalValue(unsigned int slot, unsigned int channelNumber);

	    private:

		void checkForValidFileType ( DOMElement* rootElement );

		double extractTimeScale ( DOMElement* rootElement,
					  double      defaultTimeScale);

		void extractInterconnectCal ( DOMElement* channelsCalElements );

		void extractOneChannelCal ( DOMElement* oneChannelElement,
					    double&     calValue);

		void extractOneInstrumentCal ( DOMElement*  oneChannelElement,
					       unsigned int slot);


		void throwNoCalValue ( );

		void throwNoneNumericValue ( const std::string& strCalValue );

		void throwMultipleCalValueDefinition ( );

		void throwFileNotAccessable ( const std::string& calFileName );

		void throwNotValidFileType ( const std::string& calFileName );

	    private:
		
		const std::string        m_calFileName;

		CSCXmlFileReader         m_xmlReader;

		InterconnectCalContainer m_interconnectCalContainer;

		DOMTreeErrorReporter*    m_errReporter;
		int                      m_currentSlot;

		int                      m_currentChannelNumber;
	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __INTERCONNECT_CAL_FILE_READER_IMP_H__
