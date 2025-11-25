#pragma once
#ifndef __FIXTURE_DEFAULT_CAL_H__
#define __FIXTURE_DEFAULT_CAL_H__

#include "xercesc/dom/DOM.hpp"
#include "xercesc/parsers/XercesDOMParser.hpp"

#include <vector>
#include <iterator>
#include <xercesc/dom/DOM.hpp>
#include <iomanip>
#include <algorithm>
#include <string>
#include <sstream>
#include "FixtureCalReader.h"
#include <xercesc/util/XercesDefs.hpp>


namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class  FixtureCalDefaultImp : public FixtureCalReader  {
	    public:
		FixtureCalDefaultImp ( );
		~FixtureCalDefaultImp ( );

		void runTest ( ) { }

		virtual eFixtureFileType getCalFileType (  ) { return eSignalBasedFixtureCal; }

		virtual void display( std::ostream& oStream, bool scaled ) { }

		virtual void readCalFile ( ) { }

		virtual double getCalValue ( const std::string& signalName, int siteNumber );

		virtual double getCalValue(unsigned int slot, unsigned int channelNumber);

		virtual void getAllCalSignalNames ( std::vector<std::string>& signalNames );

		virtual double getResistanceValue (const std::string& signalName, int siteNumber );

		virtual double getResistanceValue(unsigned int slot, unsigned int channelNumber);

		virtual void getAllResistanceSignalNames ( std::vector<std::string>& signalNames );

		virtual void getAllCalChannels ( std::vector<ChannelID>& channelIds );

		virtual void getAllResistanceChannels ( std::vector<ChannelID>& channelIds );

		virtual void getSerialNumber ( std::string& serialNumber );

	    private:

	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __FIXTURE_DEFAULT_CAL_H__
