#pragma once
#ifndef __DPIM96_ACCAL_FILE_READER__
#define __DPIM96_ACCAL_FILE_READER__

#include <xercesc/parsers/XercesDOMParser.hpp>

#include <iostream>
#include <map>


#include "CSCSFWVersion.h"

#include "Dpin96AcCalNvmContainer.h"

#include <memory>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    const static std::string acCalVersion ( "AcCalVersion" );

	    class Dpin96AcCalReader  {
	    public:

		virtual ~Dpin96AcCalReader ( ) { }

		virtual void runTest ( ) = 0;

		virtual void display ( std::ostream& oStream, 
				       bool          scaled ) = 0;

		virtual void readCalFile ( ) = 0 ;

		virtual double getTgCalValue ( int                chnlNum,
					       int                tgNumber, 
					       const std::string& edgeType ) = 0;

		virtual  const CSCSFWVersion& getAcCalVersion ( ) const = 0;

		static Dpin96AcCalReader *getFileReader(int slot,
							  Dpin96AcCalNvmContainer& dpin96AcCalNvmContainer,
							  CSC::DMD::teVenusType venusType = CSC::DMD::keVenus2R3 );

	    };

	    typedef const std::unique_ptr<CSC::DMD::CalManager::Dpin96AcCalReader> 
		AutoDpin96AcCalReader;

	} // CalManager
    } // DMD
} // CSC


#endif // __DPIM96_ACCAL_FILE_READER__
