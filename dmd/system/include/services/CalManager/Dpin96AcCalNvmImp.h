#pragma once
//
//------------------------------------------------------------------------------
//
// 
// 
//
//------------------------------------------------------------------------------
//

#ifndef __DPIM96_ACCAL_NVM_IMP_H__
#define __DPIM96_ACCAL_NVM_IMP_H__

#include <sstream>
#include <vector>
#include <map>
#include <time.h>



#include "Dpin96AcCalReader.h"
#include "system/include/services/CalManager/Dpin96TgCalContainer.h"
    
namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class Dpin96AcCalNvmImp : public Dpin96AcCalReader {

	    public:
		Dpin96AcCalNvmImp(int slot, const Dpin96AcCalNvmContainer &dpin96AcCalNvmContainer);

		void runTest ( );
		
		void display ( std::ostream& oStream, 
			       bool          scaled );

		void readCalFile ( );

		double getTgCalValue ( int                chnlNum,
				       int                tgNumber, 
				       const std::string& edgeType );

		const CSCSFWVersion& getAcCalVersion ( ) const;

	    private:
		Dpin96AcCalNvmImp ( );

		void extractCalValues ( const AllTgEdgeTypesCalValues& allCalValues,
					double                         timeScale);

		void extractOneEdgeCalValues ( const std::string&                              edgeName, 
					       const std::vector< std::vector<unsigned int> >& oneEdgeTypeCalValues,
					       double                                          timeScale);


	    private:
		int                   m_slot;

		CSC::DMD::teVenusType m_venusType;

		CSCSFWVersion         m_acCalVersion;

		time_t                m_calDate;

		Dpin96TgCalContainer  m_tgCalContainer;
	    };
	

	} // CalManager
    } // DMD
} // CSC


#endif // __DPIM96_ACCAL_NVM_IMP_H__
