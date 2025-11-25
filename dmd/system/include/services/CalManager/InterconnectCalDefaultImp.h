#pragma once
#ifndef __INTERCONNECT_DEFAULT_CAL_IMP_H__
#define __INTERCONNECT_DEFAULT_CAL_IMP_H__

#include <xercesc/dom/DOM.hpp>
#include <xercesc/parsers/XercesDOMParser.hpp>

#include <iostream>
#include <map>
#include <vector>

#include <iterator>
#include <iomanip>
#include <algorithm>
#include <string>
#include <sstream>
#include "InterconnectCalReader.h"
#include <xercesc/util/XercesDefs.hpp>


namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class  InterconnectCalDefaultImp : public InterconnectCalReader  {
	    public:
		InterconnectCalDefaultImp ( );
		~InterconnectCalDefaultImp ( );

		void runTest ( ) { }

		virtual void readCalFile ( ) { }

		virtual double getCalValue(unsigned int slot, unsigned int channelNumber);

		virtual void display ( std::ostream& oStream, bool scaled ) { };

	    private:

	    };

	} // CalManager
    } // DMD
} // CSC


#endif // __INTERCONNECT_DEFAULT_CAL_IMP_H__
