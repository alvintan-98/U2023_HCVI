#pragma once
#ifndef __INTER_SLOT_CAL_READER_H__
#define __INTER_SLOT_CAL_READER_H__


#include <memory>

#include "InterSlotCalContainer.h"
#include <string>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class InterSlotCalReader  {
	    public:
		virtual ~InterSlotCalReader ( ) { }
		
		static InterSlotCalReader* getFileReader ( );

		virtual void runTest ( ) = 0;

		virtual void display( std::ostream& oStream, bool scaled ) = 0 ;

		virtual void readCalFile (  ) = 0;

		virtual void getAllModuleNumbers (std::vector<int>& moduleNumbers ) const = 0;

		virtual void getAllSlotNumbers(std::vector<int> &slotNumbers) const = 0;

		virtual double getCalValue(int slotNumber) const = 0;

		virtual void getAllInterSlotCalValues ( AllModuleInterSlotCalMap&
							modulesInterSlotCal ) const = 0;
	    };

	    typedef const std::unique_ptr<CSC::DMD::CalManager::InterSlotCalReader> AutoInterSlotCalReader;

	} // CalManager
    } // DMD
} // CSC


#endif // __INTER_SLOT_CAL_READER_H__
