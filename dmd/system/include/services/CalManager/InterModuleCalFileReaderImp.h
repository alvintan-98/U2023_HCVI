
#ifndef __INTER_MODULE_CAL_FILE_READER_IMP_H__
#define __INTER_MODULE_CAL_FILE_READER_IMP_H__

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
#include "InterModuleCalReader.h"
#include <xercesc/util/XercesDefs.hpp>

#include "InterModuleCalContainer.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class InterModuleCalFileReaderImp : public InterModuleCalReader {
	    public:
		InterModuleCalFileReaderImp ( const std::string& calFileName );

		~InterModuleCalFileReaderImp ( );

		void runTest ( );

		virtual void display( std::ostream& oStream,
				      bool          scaled );

		virtual void readCalFile ( );

		virtual double getCalValue ( int moduleNumber ) const;

		virtual void getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const;

	    private:

		void validateFileType ( DOMElement*  rootElement );

		double extractTimeScale ( DOMElement* rootElement,
					  double      defaultTimeScale);

		void extractModulesCal ( DOMElement* ModulesCalElements );

		void extractOneModuleCal ( DOMElement*  oneModulelElement,
					   double&      calVCalue);

		void throwNoCalValue ( );

		void throwNoneNumericValue ( const std::string& strCalValue );

		void throwMultipleCalValueDefinition ( );


		void throwNotValidFileType ( const std::string& calFileName );

	    private:
		
		const std::string         m_calFileName;

		CSCXmlFileReader         m_xmlReader;

		InterModuleCalContainer   m_moduleCalContainer;

		DOMTreeErrorReporter     *m_errReporter;

		int                       m_currentModule;
	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __INTER_MODULE_CAL_FILE_READER_IMP_H__
