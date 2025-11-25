#pragma once
#ifndef __INTERCONNECT_CAL_FILE_READER_H__
#define __INTERCONNECT_CAL_FILE_READER_H__


#include <memory>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class InterconnectCalReader  {
	    public:
		virtual ~InterconnectCalReader ( ) { }
		
		static InterconnectCalReader* getFileReader ( );

		virtual void runTest ( ) = 0;

		virtual void readCalFile (  ) = 0;

		virtual double getCalValue(unsigned int slot, unsigned int channelNumber) = 0;

		virtual void display ( std::ostream& oStream, bool scaled ) = 0;

	    };

	    typedef const std::unique_ptr<CSC::DMD::CalManager::InterconnectCalReader> 
		AutoInterconnectCalReader;

	} // CalManager
    } // DMD
} // CSC


#endif // __INTERCONNECT_CAL_FILE_READER_H__
