#pragma once
#ifndef __INTER_SLOT_CAL_FILE_READER_IMP_H__
#define __INTER_SLOT_CAL_FILE_READER_IMP_H__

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
#include "InterSlotCalReader.h"
#include <xercesc/util/XercesDefs.hpp>


namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class InterSlotCalFileReaderImp : public InterSlotCalReader {
	    public:
		InterSlotCalFileReaderImp ( const std::string& calFileName );

		~InterSlotCalFileReaderImp ( );

		void runTest ( );

		virtual void display( std::ostream& oStream,
				      bool          scaled );

		virtual void readCalFile ( );

		virtual void getAllModuleNumbers ( std::vector<int>& slotNumbers ) const;

		virtual void getAllSlotNumbers(std::vector<int> &slotNumbers) const;

		virtual double getCalValue(int slotNumber) const;

		void getAllInterSlotCalValues ( AllModuleInterSlotCalMap& 
						modulesInterSlotCal ) const;

	    private:

		void validateFileType ( DOMElement*  rootElement );

		void setDefaultCalValue ( DOMElement* rootElement );

		double extractTimeScale ( DOMElement* rootElement,
					  double      defaultTimeScale);

		void extractModulesSlotsCal ( DOMElement* moduleSlotCalElements );

		void extractSlotsCal ( DOMElement* SlotsCalElements );

		void extractOneSlotCal ( DOMElement*  oneSlotlElement,
					   double&      calVCalue);

		void throwNoCalValue ( );

		void throwNoneNumericValue ( const std::string& strCalValue );

		void throwMultipleCalValueDefinition ( );


		void throwNotValidFileType ( const std::string& calFileName );

	    private:
		
		const std::string        m_calFileName;

		CSCXmlFileReader         m_xmlReader;

		InterSlotCalContainer    m_slotCalContainer;

		DOMTreeErrorReporter*    m_errReporter;

		int                      m_currentSlot;
	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __INTER_SLOT_CAL_FILE_READER_IMP_H__
