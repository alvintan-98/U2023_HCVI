#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <memory>
#include <assert.h>


#include "OmniTgEventTypesImp.h"

#include <cstdlib>

using namespace std;
using namespace CSC::DMD::CalManager;


OmniTgEventTypesImp* OmniTgEventTypesImp::m_omniTgEventTypesImp = 0;

/**************************************************************
 *
 *
 */ 
OmniTgEventTypes*
OmniTgEventTypes::OmniTgEventTypesInstance ( )
{
    return OmniTgEventTypesImp::OmniTgEventTypesImpInstance ( );
}


/**************************************************************
 *
 *
 */ 
OneEventType::OneEventType ( const std::string&    nameArg, 
			     OmniTgEventCatagory   catagoryArg,
			     double                defaultValueArg ) 
    : m_name ( nameArg ),
      m_catagory( catagoryArg ),
      m_defaultValue ( defaultValueArg )
{

}

/**************************************************************
 *
 *
 */ 
OmniTgEventTypesImp::OmniTgEventTypesImp ( )
{
    // the default cal value is in pico seconds
    m_calValueTimeScale = 1e-12;
}

/**************************************************************
 *
 *
 */
OmniTgEventTypesImp*
OmniTgEventTypesImp::OmniTgEventTypesImpInstance ( )
{
    if ( 0 == m_omniTgEventTypesImp ) {

	m_omniTgEventTypesImp = new OmniTgEventTypesImp ( );

	m_omniTgEventTypesImp->init ( );

	atexit ( OmniTgEventTypesImp::deleteInstance );
    }

    return m_omniTgEventTypesImp;
}

void
OmniTgEventTypesImp::init ( )
{

    // venus type 1
    addOneEvent ( CSC::DMD::keVenus1, "DrvH",   "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus1, "DrvL",   "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus1, "DrvHL",  "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus1, "DrvHiz", "Drive",   15000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbH",  "Strobe",  60000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbHZ", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbHV", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbL",  "Strobe",  60000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbV",  "Strobe",  60000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbLZ", "Strobe",  60000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbLV", "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus1, "StrbZ",  "Strobe",  60000 );
    addOneEvent ( CSC::DMD::keVenus1, "OpenW",  "Strobe",  60000 );
    addOneEvent ( CSC::DMD::keVenus1, "Na",     "NotUsed", 40000 );

    // venus type 2
    addOneEvent ( CSC::DMD::keVenus2, "DrvH",   "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus2, "DrvL",   "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus2, "DrvHL",  "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus2, "DrvHiz", "Drive",   15000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbH",  "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbHZ", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbHV", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbL",  "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbV",  "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbLZ", "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbLV", "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "StrbZ",  "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "OpenW",  "Strobe",  45000 );
    addOneEvent ( CSC::DMD::keVenus2, "Na",     "NotUsed", 40000 );

    // venus type 2R3
    addOneEvent ( CSC::DMD::keVenus2R3, "DrvH", "Drive",    20000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "DrvL", "Drive",    20000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "DrvHL", "Drive",   20000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "DrvHiz", "Drive",  15000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbH", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbHZ", "Strobe", 40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbHV", "Strobe", 40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbL", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbV", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbLZ", "Strobe", 40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbLV", "Strobe", 40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "StrbZ", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "OpenW", "Strobe",  40000 );
    addOneEvent ( CSC::DMD::keVenus2R3, "Na", "NotUsed",    40000 );

   // venus type 3
    addOneEvent ( CSC::DMD::keVenus3R7, "DrvH",   "Drive",   22500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "DrvL",   "Drive",   22500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "DrvHL",  "Drive",   22500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "DrvHiz", "Drive",   17500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbH",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbHZ", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbHV", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbL",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbV",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbLZ", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbLV", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "StrbZ",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "OpenW",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R7, "Na",     "NotUsed", 36500 );

   // venus type 3R8
    addOneEvent ( CSC::DMD::keVenus3R8, "DrvH",   "Drive",   22500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "DrvL",   "Drive",   22500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "DrvHL",  "Drive",   22500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "DrvHiz", "Drive",   17500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbH",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbHZ", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbHV", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbL",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbV",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbLZ", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbLV", "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "StrbZ",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "OpenW",  "Strobe",  36500 );
    addOneEvent ( CSC::DMD::keVenus3R8, "Na",     "NotUsed", 36500 );
}

/**************************************************************
 *
 *
 */ 
OmniTgEventTypesImp::~OmniTgEventTypesImp ( )
{
    VenusEventTypesList::iterator itor = m_venusEventTypes.begin ( );
	EventTypeList::iterator itorInner;
	EventTypeList* evTList;
    for ( ; itor != m_venusEventTypes.end ( ); ++itor ) {
		evTList = itor->second;
		itorInner = evTList->begin();
		for ( ; itorInner != evTList->end ( ); ++itorInner ) {
			delete itorInner->second;
		}
		evTList->clear();
	 delete evTList;
    }
	m_venusEventTypes.clear();
}

/**************************************************************
 *
 *
 */ 
void
OmniTgEventTypesImp::deleteInstance ( )
{
    if ( 0 != m_omniTgEventTypesImp ) {
	delete m_omniTgEventTypesImp;

	m_omniTgEventTypesImp = 0;
    }
}

/**************************************************************
 *
 *
 */
EventTypeList& 
OmniTgEventTypesImp::aVenusEventTypesList ( CSC::DMD::teVenusType venusType )
{
    if ( m_venusEventTypes.find ( venusType ) == m_venusEventTypes.end ( ) ) {
	m_venusEventTypes[ venusType ] = new EventTypeList ( );
    }

    return *(m_venusEventTypes[ venusType ]);
}

/**************************************************************
 *
 *
 */
void 
OmniTgEventTypesImp::addOneEvent ( CSC::DMD::teVenusType venusType,
				   const std::string&    eventName,
				   const std::string&    catagory,
				   double                defaultValue )
{
    OmniTgEventCatagory evtCatagory = eUnknown;

    if ( catagory == "Drive" ) evtCatagory = etgEvtDrive;
    else if ( catagory == "Strobe" ) evtCatagory = etgEvtStrobe;
    else if ( catagory == "NotUsed" ) evtCatagory = etgNotUsed;


    assert ( evtCatagory != eUnknown );

    EventTypeList& eventTypes = aVenusEventTypesList ( venusType );

    defaultValue             *= m_calValueTimeScale;

    if ( eventTypes.find ( eventName ) != eventTypes.end ( ) ) {
		delete eventTypes [ eventName ];
    }

	eventTypes [ eventName ]  = new OneEventType ( eventName, 
						   evtCatagory, 
						   defaultValue );
}

/**************************************************************
 *
 *
 */
void
OmniTgEventTypesImp::getAllTgEventTypeNames ( CSC::DMD::teVenusType     venusType,
					      std::vector<std::string>& eventNames )
{
    EventTypeList& eventTypes = aVenusEventTypesList ( venusType );
    EventTypeList::const_iterator evtItor = eventTypes.begin ( );
    for ( ; evtItor != eventTypes.end ( ); ++evtItor ) {
	eventNames.push_back( evtItor->second->name ( ) );
    }
}
/**************************************************************
 *
 *
 */
void
OmniTgEventTypesImp::getTheVenusTypes ( std::vector<CSC::DMD::teVenusType>& venusTypes )
{
    VenusEventTypesList::iterator itor = m_venusEventTypes.begin ( );
    for ( ; itor != m_venusEventTypes.end ( ); ++itor ) {
	venusTypes.push_back ( itor->first );
    }
}

/**************************************************************
 *
 *
 */
double
OmniTgEventTypesImp::defaultCalValue ( CSC::DMD::teVenusType venusType,
				       const std::string&    eventName )
{
    double calValue = 0;

    EventTypeList& eventTypes = aVenusEventTypesList ( venusType );
    EventTypeList::const_iterator evtItor = eventTypes.find ( eventName );
    if ( eventTypes.end ( ) != evtItor ) {
	calValue = evtItor->second->defaultValue ( );
    }

    return calValue;
}

/**************************************************************
 *
 *
 */
double
OmniTgEventTypesImp::defaultCalValue ( CSC::DMD::teVenusType venusType,
				       OmniTgEventCatagory   catagoryOfEvent )
{
    double calValue = 0;

    EventTypeList& eventTypes = aVenusEventTypesList ( venusType );

    EventTypeList::const_iterator evtItor = eventTypes.begin ( );
    for ( ; evtItor != eventTypes.end ( ); ++evtItor ) {
	if (  evtItor->second->catagory ( ) == catagoryOfEvent ) {
	    calValue = evtItor->second->defaultValue ( );
	    break;
	}
    }

    return calValue;
}

/**************************************************************
 *
 *
 */
OmniTgEventCatagory
OmniTgEventTypesImp::eventCatagory  ( CSC::DMD::teVenusType venusType,
				      const std::string&    eventName )
{
    OmniTgEventCatagory catagory = eUnknown;

    EventTypeList& eventTypes = aVenusEventTypesList ( venusType );
    EventTypeList::const_iterator evtItor = eventTypes.find ( eventName );
    if ( eventTypes.end ( ) != evtItor ) {
	catagory = evtItor->second->catagory ( );
    }

    return catagory;
}


/**************************************************************
 *
 *
 */
namespace CSC {
    namespace DMD {
	namespace CalManager {
	    class OmniTgEventTypesLoader {
	    public:
		OmniTgEventTypesLoader ( ) { 
		    OmniTgEventTypes::OmniTgEventTypesInstance ( );
		}
	    };
	    //	    static OmniTgEventTypesLoader omniTgEventTypesLoader;
	}
    }
}
