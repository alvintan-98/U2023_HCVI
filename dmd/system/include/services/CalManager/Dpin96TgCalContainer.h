//
//------------------------------------------------------------------------------
// This class is responsible for providing a container for
// the DPIN96 TG calibration values.
// Each channel has four TGs assoicated with it. 
//      TGA, TGB, TGC, TGD 
// Each tg has a number of calibration values associated with it.
//    Each calibration value is used for a specific function eg.
//    1) Drive High
//    2) Drive Low
//    3) Drive Tri State
//    4) Expect Highow
//    5) Expect Low
//    6) Expect Mid Band
//    etc
//
//------------------------------------------------------------------------------
//

#ifndef __DPIM96__ACCAL_CONTAINER_H__
#define __DPIM96__ACCAL_CONTAINER_H__

#include <iostream>
#include <map>
#include <vector>
#include <string>

#include "VenusType.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    typedef std::map<std::string /* the edge type */, double /* the cal value */> AtgCalContainer;

            struct VenusTypesTgCalContainers {
                VenusTypesTgCalContainers() {}
                ~VenusTypesTgCalContainers();
                std::map<CSC::DMD::teVenusType, AtgCalContainer*>  map;
            };

	    //***************************************************************
	    //
	    class OneChnlCalContainer {
	    public:
		OneChnlCalContainer ( int chnlNumberArg );

		~OneChnlCalContainer ( );

		void display ( std::ostream&         oStream,
			       CSC::DMD::teVenusType venusType,
			       double                timeScale,
			       bool                  scaled );

		int chnlNumber ( ) const { return m_chnlNumber; }

		size_t numberOfTgs ( ) const { return m_tgCalCntr.size ( ); }

		AtgCalContainer& tgCalContainer( int tgNumber, CSC::DMD::teVenusType venusType );

	    private:
		OneChnlCalContainer ( );

		AtgCalContainer* aNweDefaultTgCalContainer ( CSC::DMD::teVenusType venusType );

		void getEdgeNames ( std::vector<std::string>&  edgeNames,
				    CSC::DMD::teVenusType      venusType);


		void displayOneEdgeCalValues ( std::ostream&         oStream,
					       CSC::DMD::teVenusType venusType,
					       const std::string&    edgeName );

		static AtgCalContainer& defaultVenusTgCalContainer ( CSC::DMD::teVenusType venusType );
		
		static void init ( );

	    private:
		int                              m_chnlNumber;

		std::vector<AtgCalContainer*>    m_tgCalCntr;

		static VenusTypesTgCalContainers m_defaultVenusTgCalContainers;
	    };

	    //***************************************************************
	    //
	    class Dpin96TgCalContainer {
	    public:
		Dpin96TgCalContainer (  ) { }
		~Dpin96TgCalContainer ( );

		void display ( std::ostream&         oStream,
			       CSC::DMD::teVenusType venusType,
			       bool                  scaled );

		void setCalValueTimeScale ( double timeScale );

		size_t numberOfChnls ( ) const { return m_oneChnlCalContainer.size ( ); }

		OneChnlCalContainer& oneChnlCalContainer( int chnlNumber );

		AtgCalContainer& getOneTgCalContainer( int chnlNumber, int tgNumber,
						       CSC::DMD::teVenusType venusType );
		
	    private:
		void displayTgNumberHeader ( std::ostream& oStream );

	    private:

		// the cal value is stored in the file
		// in milli, nano, peco etc seconds
		// this variable will be used to normalize the cal to seconds
		double                       m_calValueTimeScale;

		int                          m_chnlNumber;

		std::vector<OneChnlCalContainer*> m_oneChnlCalContainer;
	    };
    

	} // CalManager
    } // DMD
} // CSC


#endif // __DPIM96__ACCAL_CONTAINER_H__
