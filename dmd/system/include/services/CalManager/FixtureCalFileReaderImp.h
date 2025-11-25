#pragma once
#ifndef __FIXTURE_CAL_FILE_READER_IMP_H__
#define __FIXTURE_CAL_FILE_READER_IMP_H__

#include "xercesc/dom/DOM.hpp"
#include "xercesc/parsers/XercesDOMParser.hpp"

#include "CSCXmlFileReader.h"
#include <vector>
#include <iterator>
#include <xercesc/dom/DOM.hpp>
#include <iomanip>
#include <algorithm>
#include <string>
#include <sstream>
#include "FixtureCalReader.h"
#include <xercesc/util/XercesDefs.hpp>


/*namespace LTXC {
  namespace Core {
    namespace TesterBus {
      class UserSystemTranslator;
    }
  }
}*/

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class FixtureCalFileReaderImp : public FixtureCalReader {
	    public:
		FixtureCalFileReaderImp ( const std::string& fixtureCalFile );

		~FixtureCalFileReaderImp ( );

		void runTest ( );
		
		virtual eFixtureFileType getCalFileType (  );

		virtual void display( std::ostream& oStream,
				      bool          scaled );

		virtual void readCalFile ( );

		virtual double getCalValue ( const std::string& signalName, int siteNumber );

		virtual double getCalValue(unsigned int slot, unsigned int channelNumber );

		virtual void getAllCalSignalNames ( std::vector<std::string>& signalNames );

		virtual double getResistanceValue (const std::string& signalName, int siteNumber );
		
		virtual double getResistanceValue (unsigned int slot, unsigned int channelNumber );

		virtual void getAllResistanceSignalNames ( std::vector<std::string>& signalNames );
		
		virtual void getAllCalChannels ( std::vector<ChannelID>& channels );

		virtual void getAllResistanceChannels ( std::vector<ChannelID>& channels );

		virtual void getSerialNumber ( std::string& serialNumber );

	    private:
		
		void createCalContainer ( );

		void readSignalBasedCalFile (  const char* tagName );

		void readChannelBasedCalFile (  const char* tagName );

		void parseCalFile ( );

		void validateFileType ( DOMElement*  rootElement,
					const char*& tagName );

		void extractSerialNumber ( DOMElement*        rootElement );

		double extractRev ( DOMElement* rootElement,
				    double      defaultRev);

		double extractTimeScale ( DOMElement* rootElement,
					  double      defaultTimeScale);

		double extractResistanceScale ( DOMElement* rootElement,
						double      defaultTimeScale);

		void extractOneSignalResistanceCal ( DOMElement*  oneSignalCalElement,
						     AsiagnalsPerSiteDataValues& aSigPerSiteValue ) ;

		void extractSignalBasedResistanceCal ( DOMElement* signalsCalElements );

		void extractChannelBasedFixtureCal ( DOMElement* signalsCalElements );

		void extractChannelBasedResistanceCal ( DOMElement* signalsCalElements );

		void extractChannelBasedData (  DOMElement*   oneChannelDataElement,
						unsigned int& slot,
						unsigned int& pin,
						double&       dataValue);

		void extractSignalBasedFixtureCal ( DOMElement* signalsCalElements );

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

		void throwIlligalChannelNumber(unsigned int slot, unsigned int pin);

		void throwMultipleCalValueDefinition(unsigned int slot, unsigned int pin);

		void throwMultipleCalValueDefinition ( );


		void warningFileNotAccessable ( const std::string& calFileName );

		void throwNotValidFileType ( const std::string& calFileName );

	    private:
		
		CSCXmlFileReader      m_xmlReader;

		const std::string     m_calFileName;

		DOMDocument          *m_domDoc;

		eFixtureFileType      m_fixtureFileType;

		double                m_revLevel;

		FixtureDataContainer*  m_fixtureDataContainer;

		DOMTreeErrorReporter *m_errReporter;

		std::string           m_currentSignalName;

		std::string           m_serialNumber;

		int                   m_currentSite;
	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __FIXTURE_CAL_FILE_READER_IMP_H__
