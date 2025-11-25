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

//------------------------------------------------------------------------------
//
#include <iostream>
#include <string>
#include <vector>

#include "CSCFormatNumber.h"
#include <sstream>

#include <iterator>
#include <iomanip>
#include "Dpin96TgCalContainer.h"
#include "OmniTgEventTypesImp.h"

using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 */
VenusTypesTgCalContainers  OneChnlCalContainer::m_defaultVenusTgCalContainers;



/**************************************************************
 *
 *
 */
VenusTypesTgCalContainers::~VenusTypesTgCalContainers()
{
    std::map<CSC::DMD::teVenusType, AtgCalContainer*>::iterator mapIter;
    for (mapIter = map.begin(); mapIter != map.end(); mapIter++) {
        delete mapIter->second;
    }
}

/**************************************************************
 *
 *
 */
OneChnlCalContainer::OneChnlCalContainer ( int chnlNumberArg )
    : m_chnlNumber ( chnlNumberArg )
{
    init ( );
}

/**************************************************************
 *
 *
 */
OneChnlCalContainer::~OneChnlCalContainer ( )
{
    std::vector<AtgCalContainer*>::iterator itor =
	m_tgCalCntr.begin ( );

    for ( ; itor != m_tgCalCntr.end( ); ++itor ) {
	delete *itor;
    }
}

AtgCalContainer& 
OneChnlCalContainer::defaultVenusTgCalContainer ( CSC::DMD::teVenusType venusType )
{
    if ( m_defaultVenusTgCalContainers.map.find ( venusType ) == 
	 m_defaultVenusTgCalContainers.map.end ( )) {
	m_defaultVenusTgCalContainers.map[ venusType ] = new  AtgCalContainer ( );
    }

    return (*m_defaultVenusTgCalContainers.map[ venusType ] );
}

AtgCalContainer*
OneChnlCalContainer::aNweDefaultTgCalContainer ( CSC::DMD::teVenusType venusType )
{
    AtgCalContainer& defaultTgCalContainer = defaultVenusTgCalContainer ( venusType );

    return new AtgCalContainer ( defaultTgCalContainer.begin ( ),
				 defaultTgCalContainer.end ( ) );
}

/**************************************************************
 *
 *
 */
void OneChnlCalContainer::init ( )
{
    OmniTgEventTypesImp* omniTgEventTypesImp = 
	OmniTgEventTypesImp::OmniTgEventTypesImpInstance( );

    if ( m_defaultVenusTgCalContainers.map.size ( ) == 0 ) {

	std::vector<CSC::DMD::teVenusType> venusTypes;
	omniTgEventTypesImp->getTheVenusTypes ( venusTypes );
	
	std::vector<CSC::DMD::teVenusType>::iterator vnsTypItor = venusTypes.begin ( );
	for ( ; vnsTypItor != venusTypes.end ( ); ++vnsTypItor ) {

	    AtgCalContainer& defaultTgCalContainer = defaultVenusTgCalContainer ( *vnsTypItor );

	    std::vector<std::string> tgEvtTypeNames;
	    omniTgEventTypesImp->getAllTgEventTypeNames ( *vnsTypItor, tgEvtTypeNames );

	    std::vector<std::string>::iterator nameItor = tgEvtTypeNames.begin ( );
	    for ( ; nameItor != tgEvtTypeNames.end ( ); ++nameItor ) {
		defaultTgCalContainer[ *nameItor ] = 
		    omniTgEventTypesImp->defaultCalValue ( *vnsTypItor, *nameItor );
	    }
	}
    }

}

/**************************************************************
 *
 *
 */
void 
OneChnlCalContainer::getEdgeNames ( vector<string>&       edgeNames,
				    CSC::DMD::teVenusType venusType)
{
    AtgCalContainer& tgCalCtr = tgCalContainer ( 0, venusType );
    AtgCalContainer::iterator itor = tgCalCtr.begin ( );
    for ( ; itor != tgCalCtr.end ( ); ++itor ) {
	edgeNames.push_back ( itor->first );
    }
}

/**************************************************************
 *
 *
 */
void 
OneChnlCalContainer::displayOneEdgeCalValues ( ostream&              oStream,
					       CSC::DMD::teVenusType venusType,
					       const string&         edgeName )
{
    for ( size_t tgNum = 0 ; tgNum < numberOfTgs ( ); ++tgNum ) {
	AtgCalContainer& tgCalCtr = tgCalContainer ( tgNum, venusType );
	oStream << setw ( 12 ) << CSCFormatNumber ( tgCalCtr[edgeName], "S", 12 );
    }
}

/**************************************************************
 *
 *
 */
void 
OneChnlCalContainer::display ( ostream&              oStream,
			       CSC::DMD::teVenusType venusType,
			       double                timeScale,
			       bool                  scaled )
{
    vector<string> edgeNames;
    getEdgeNames ( edgeNames, venusType );

    vector<string>::iterator nameItor = edgeNames.begin ( );
    for ( ; nameItor != edgeNames.end ( ); ++nameItor ) {
	oStream << setw(3) << chnlNumber ( ) << setw ( 10 ) << *nameItor;
	displayOneEdgeCalValues (oStream, venusType, *nameItor );
	oStream << endl;
    }
}

/**************************************************************
 *
 *
 */
AtgCalContainer&
OneChnlCalContainer::tgCalContainer( int tgNumber, CSC::DMD::teVenusType venusType )
{

    while ( static_cast<size_t>(tgNumber) >= m_tgCalCntr.size ( ) ) {
	m_tgCalCntr.push_back ( aNweDefaultTgCalContainer ( venusType ) );
    }

    return *(m_tgCalCntr[ tgNumber ]);
}

/**************************************************************
 *
 *
 */
Dpin96TgCalContainer::~Dpin96TgCalContainer ( )
{
    std::vector<OneChnlCalContainer*>::iterator itor = 
	m_oneChnlCalContainer.begin( );

    for ( ; itor !=  m_oneChnlCalContainer.end( ); ++itor ) {
	delete *itor;
    }
}

/**************************************************************
 *
 *
 */
void 
Dpin96TgCalContainer::displayTgNumberHeader ( ostream& oStream )
{
    OneChnlCalContainer& oneChnlCalCntr = oneChnlCalContainer ( 0 );
    int x = 7;
    oStream << setw( 5 ) << "Chnl" << setw( x ) << "Edge";
     for ( size_t tg = 0 ; tg < oneChnlCalCntr.numberOfTgs ( ); ++tg ) {
 	oStream << setw ( 11 ) << "tg" << tg;
     }
     oStream << endl;
}

/**************************************************************
 *
 *
 */
void Dpin96TgCalContainer::display ( ostream&              oStream,
				     CSC::DMD::teVenusType venusType,
				     bool                  scaled )
{
    displayTgNumberHeader ( oStream );
    for ( size_t chnlNum = 0 ; chnlNum < numberOfChnls ( ); ++chnlNum ) {
	OneChnlCalContainer& oneChnlCalCntr = oneChnlCalContainer ( chnlNum );
	oneChnlCalCntr.display ( oStream, venusType, m_calValueTimeScale, scaled );
	oStream << endl;
    }

}

/**************************************************************
 *
 *
 */
void Dpin96TgCalContainer::setCalValueTimeScale ( double timeScale )
{
    m_calValueTimeScale = timeScale;
}

/**************************************************************
 *
 *
 */
OneChnlCalContainer& 
Dpin96TgCalContainer::oneChnlCalContainer( int chnlNumber )
{
    int chnl = m_oneChnlCalContainer.size ( );
    while ( chnlNumber >= chnl ) {
	m_oneChnlCalContainer.push_back ( new OneChnlCalContainer ( chnl++ ) );
    }
    
    return *(m_oneChnlCalContainer[ chnlNumber ]);
}

/**************************************************************
 *
 *
 */
AtgCalContainer& 
Dpin96TgCalContainer::getOneTgCalContainer( int chnlNumber, int tgNumber,
					    CSC::DMD::teVenusType venusType)
{
    OneChnlCalContainer& aChnlCalCntr = oneChnlCalContainer( chnlNumber );
    return aChnlCalCntr.tgCalContainer ( tgNumber, venusType );
}
