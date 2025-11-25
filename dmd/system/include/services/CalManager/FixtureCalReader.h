#pragma once
#ifndef __FIXTURE_CAL_READER_H__
#define __FIXTURE_CAL_READER_H__

#include "xercesc/dom/DOM.hpp"
#include "xercesc/parsers/XercesDOMParser.hpp"

#include <iostream>
#include <vector>
#include <memory>

#include "iostream"
#include "map"
#include "vector"
#include "string"
#include "CFatalException.h"
#include "CWarningException.h"
#include "FixtureCalContainer.h"
#include <string>


namespace CSC {
    namespace DMD {
	namespace CalManager {

	    enum eFixtureFileType {
		eUnKnownFixtureCalType,
		eSignalBasedFixtureCal,
		eChannelBasedFixtureCal,
	    };



	    ///-------------------------------------------------------------------
	    //
	    class FixtureCalReader  {
	    public:
		virtual ~FixtureCalReader ( ) { }
	

		virtual eFixtureFileType getCalFileType (  ) = 0;

		virtual void runTest ( ) = 0;

		virtual void display( std::ostream& oStream, bool scaled ) = 0 ;

		virtual void readCalFile (  ) = 0;

		virtual double getCalValue ( const std::string& signalName, int siteNumber ) = 0;

		virtual double getCalValue(unsigned int slot, unsigned int channelNumber) = 0;

		virtual void getAllCalSignalNames ( std::vector<std::string>& signalNames ) = 0;

		virtual double getResistanceValue (const std::string& signalName, int siteNumber ) = 0;

		virtual double getResistanceValue(unsigned int slot, unsigned int channelNumber) = 0;

		virtual void getAllResistanceSignalNames ( std::vector<std::string>& signalNames ) = 0;

		virtual void getAllCalChannels ( std::vector<ChannelID>& channelIds ) = 0;

		virtual void getAllResistanceChannels ( std::vector<ChannelID>& channelIds ) = 0;

		virtual void getSerialNumber ( std::string& serialNumber ) = 0;
	    };

	    typedef const std::unique_ptr<CSC::DMD::CalManager::FixtureCalReader> AutoFixtureCalReader;

	} // CalManager
    } // DMD
} // CSC


#endif // __FIXTURE_CAL_READER_H__
