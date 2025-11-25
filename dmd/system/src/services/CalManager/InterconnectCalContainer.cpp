//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2003
//
//  Version:        1.0
//
//  Date:           Sept 2005
//
//_____________________________________________________________________________
//

#include <iomanip>

#include "InterconnectCalContainer.h"

//--------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
InterconnectCalContainer::InterconnectCalContainer( )
{
    // the default value is nano
    m_calValueTimeScale = 1e-9;
}

/**************************************************************
 *
 *
 */
InterconnectCalContainer::~InterconnectCalContainer( )
{
    m_interconnectCalValues.clear ( );
}

/**************************************************************
 *
 *
 */
void
InterconnectCalContainer::setCalValueTimeScale ( double calValueTimeScale )
{
    m_calValueTimeScale = calValueTimeScale;
}

/**************************************************************
 *
 *
 */
void
InterconnectCalContainer::addCalValue(unsigned int slot, unsigned int channelNumber, double newCalValue)
{
    unsigned int mapIndex = toMapIndex(slot, channelNumber);
    // change the cal value to seconds.
    m_interconnectCalValues[ mapIndex ] = newCalValue * m_calValueTimeScale;
}

/**************************************************************
 *
 *
 */
bool
InterconnectCalContainer::channelHasCalValue(unsigned int slot, unsigned int channelNumber)
{
    unsigned int mapIndex = toMapIndex(slot, channelNumber);
    return  m_interconnectCalValues.find ( mapIndex ) !=  
	m_interconnectCalValues.end ( ) ;
}

/**************************************************************
 *
 *
 */
double 
InterconnectCalContainer::calValue(unsigned int slot, unsigned int channelNumber)
{
    double cal = 0;

    unsigned int mapIndex = toMapIndex(slot, channelNumber);
    if ( m_interconnectCalValues.find ( mapIndex ) !=  
	 m_interconnectCalValues.end ( ) ) {

	cal = m_interconnectCalValues[ mapIndex ];

    }

    return cal;
}


/**************************************************************
 *
 *
 */
void InterconnectCalContainer::display ( std::ostream& oStream,
					 bool          scaled )
{
    InterconnectCalVector::iterator itor = m_interconnectCalValues.begin ();
    for ( ; itor != m_interconnectCalValues.end ( ); ++itor ) {
	unsigned int slot, channelNumber;
	toSlot(itor->first, slot, channelNumber);
	oStream << "Slot" << setw ( 3 ) << slot << " Channel " << setw ( 4 ) << channelNumber 
		<< setw( 10 ) << itor->second / ( scaled ? m_calValueTimeScale : 1 ) << endl;
    }
}


