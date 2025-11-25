
#ifndef __FIXTURE_CAL_FILE_READER_IMP_H__
#define __FIXTURE_CAL_FILE_READER_IMP_H__

#include <xercesc/dom/DOM.hpp>
#include <xercesc/parsers/XercesDOMParser.hpp>

#include <iostream>
#include <map>
#include <vector>

#include "CSCXmlFileReader.h"
#include "FixtureCalReader.h"
#include "DOMTreeErrorReporter.h"

#include "FixtureCalContainer.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class FixtureCalSignalBasedFileReader {
	    public:
		FixtureCalSignalBasedFileReader ( );

		~FixtureCalSignalBasedFileReader ( );

		void runTest ( );
		
		virtual eFixtureFileType getCalFileType (  );

		virtual void display( std::ostream& oStream,
				      bool          scaled );

		virtual void readCalFile ( );

		virtual double getCalValue ( const std::string& signalName, int siteNumber );

		virtual void getAllCalSignalNames ( std::vector<std::string>& signalNames );

		virtual double getResistanceValue (const std::string& signalName, int siteNumber );

		virtual void getAllResistanceSignalNames ( std::vector<std::string>& signalNames );
		

	    private:

		void parseCalFile ( );

		void validateFileType ( DOMElement*  rootElement,
					const char*& tagName );

		double extractRev ( DOMElement* rootElement,
				    double      defaultRev);

		double extractTimeScale ( DOMElement* rootElement,
					  double      defaultTimeScale);

		double extractResistanceScale ( DOMElement* rootElement,
						double      defaultTimeScale);

		void extractOneSignalResistanceCal ( DOMElement*  oneSignalCalElement,
						     AsiagnalsPerSiteDataValues& aSigPerSiteValue ) ;

		void extractResistanceCal ( DOMElement* signalsCalElements );

		void extractFixtureCal ( DOMElement* signalsCalElements );

		void extractOneSignalData ( DOMElement*                oneSignalElement,
					    AsiagnalsPerSiteDataValues& aSigPerSiteValue);

		void extractOneSignalNoSiteData ( DOMElement*                oneSignalCalElement,
						  AsiagnalsPerSiteDataValues& aSigPerSiteValue);

		void extractOneSignalMultiSiteData ( DOMElement*                oneSignalCalElement,
						    AsiagnalsPerSiteDataValues& aSigPerSiteValue);

		void extractOneSiteDataValue ( DOMElement* oneSiteCalElement,
					       double&     calValue) ;


		void throwNoCalValue ( );

		void throwNoneNumericValue ( const std::string& strCalValue );

		void throwMultipleCalValueDefinition ( );

		void throwFileNotAccessable ( const std::string& calFileName );

		void throwNotValidFileType ( const std::string& calFileName );

	    private:
		
		CSCXmlFileReader      m_xmlReader;

		const std::string     m_calFileName;

		DOMDocument          *m_domDoc;

		int                   m_revLevel;

		FixtureDataContainer  m_fixtureDataContainer;

		DOMTreeErrorReporter *m_errReporter;

		std::string           m_currentSignalName;

		int                   m_currentSite;
		
	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __FIXTURE_CAL_FILE_READER_IMP_H__
