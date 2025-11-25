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

#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <assert.h>

#include "OutputImpl.h"

#include "InterSlotCalContainer.h"

//--------------------------------------------------------------
//
using namespace std;
using namespace CSC::DMD::CalManager;

//--------------------------------------------------------------
//
double AslotCalContainer::m_defaultCalValue = 0;

//--------------------------------------------------------------
//
AslotCalContainer::AslotCalContainer(int mySlotNumber, double aSlotCalValue)
    : m_slotNumber ( mySlotNumber ),
      m_calValue ( aSlotCalValue )
{
}

/**************************************************************
 *
 *
 */
void
AslotCalContainer::setDefaultCalValue ( double theDefaultCalValue )
{
    m_defaultCalValue = theDefaultCalValue;
}

/**************************************************************
 *
 *
 */
void
AslotCalContainer::displayCal ( std::ostream& oStream,
				  double        calValueTimeScale ) const
{
    oStream << "Slot" << setw(3) << m_slotNumber << " " 
	    << setw(15) << m_calValue /  calValueTimeScale << endl;
}

/**************************************************************
 *
 *
 */
InterSlotCalContainer::InterSlotCalContainer( )
{
    // nano seconds
    m_calValueTimeScale = 1e-9;
}

/**************************************************************
 *
 *
 */
InterSlotCalContainer::~InterSlotCalContainer( )
{
    PerModuleInterSlotsCalList::iterator moduleItor = m_perModuleInterSlotsCalList.begin ( );

    for ( ; moduleItor != m_perModuleInterSlotsCalList.end ( ); ++moduleItor ) {
	deleteInterSlotsCalList ( *(moduleItor->second) ) ;
	delete moduleItor->second;
    }

    m_perModuleInterSlotsCalList.clear ( );
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::deleteInterSlotsCalList ( InterSlotsCalList& slotsCalList )
{
    InterSlotsCalList::iterator slotItor = slotsCalList.begin ( );
    for ( ; slotItor != slotsCalList.end ( ); ++slotItor ) {
	delete *slotItor;
    }
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::setCalValueTimeScale ( double myCalValueTimeScale )
{
    m_calValueTimeScale = myCalValueTimeScale;
}

/**************************************************************
 *
 *
 */
double
InterSlotCalContainer::calValueTimeScale ( )
{
    return m_calValueTimeScale;
}

/**************************************************************
 *
 *
 */
InterSlotsCalList*
InterSlotCalContainer::getAmodulesSlotsCalContainer(bool create) const
{
  //TODO rework module
  int  module(0);
    InterSlotsCalList* slotsCalList = 0;

    if ( m_perModuleInterSlotsCalList.find ( module ) != m_perModuleInterSlotsCalList.end ( ) ) {
	slotsCalList = m_perModuleInterSlotsCalList.find ( module )->second;
    } else if ( create ) {
	slotsCalList = new InterSlotsCalList ( );
	InterSlotCalContainer* noneConstThis = const_cast<InterSlotCalContainer*>(this);
	noneConstThis->m_perModuleInterSlotsCalList[ module ] = slotsCalList;
    }

    return slotsCalList ;
}

/**************************************************************
 *
 *
 */
const AslotCalContainer *InterSlotCalContainer::getSlotCalContainer(int slotNumber) const
{
  //TODO rework module
  InterSlotsCalList* slotsCalList = getAmodulesSlotsCalContainer (/*module*/);

    if ( 0 == slotsCalList ) return 0;

    InterSlotsCalList::const_iterator itor = slotsCalList->begin ( );

    for ( ; itor != slotsCalList->end ( ); ++itor ) {
	AslotCalContainer* calContainer = *itor;
	if ( calContainer->slotNumber ( ) == slotNumber ) {
	    return *itor;
	}
    }

    return 0;
}

/**************************************************************
 *
 *
 */
bool 
InterSlotCalContainer::hasSlot(int slotNumber)
{

    return getSlotCalContainer(slotNumber) != 0;
}

/**************************************************************
 *
 *
 */
void InterSlotCalContainer::addOneSlotCal(int slotNumber, double aSlotCalValue)
					   
{
    AslotCalContainer *aCalContainer = new AslotCalContainer(slotNumber, aSlotCalValue * m_calValueTimeScale);

  //TODO rework module
    getAmodulesSlotsCalContainer(true)->push_back(aCalContainer);
}

/**************************************************************
 *
 *
 */
double 
InterSlotCalContainer::calValue(int slotNumber) const
{
    double cal = AslotCalContainer::defaultCalValue( );

    const AslotCalContainer *aCalContainer = getSlotCalContainer(slotNumber);

    if ( 0 != aCalContainer ) {
	cal = aCalContainer->calValue ( ); 
    } 

    return cal;
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::getAllSlotNumbers(std::vector<int>& slotNumbers) const
{
  //TODO rework module
    InterSlotsCalList* slotsCalList = getAmodulesSlotsCalContainer (/*module*/);

    if ( 0 != slotsCalList ) {
	InterSlotsCalList::const_iterator itor = slotsCalList->begin ( );
	for ( ; itor != slotsCalList->end ( ); ++itor ) {
	    AslotCalContainer* calContainer = *itor;
	    slotNumbers.push_back ( calContainer->slotNumber ( ) );
	}
    }
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const
{
    PerModuleInterSlotsCalList::const_iterator itor = m_perModuleInterSlotsCalList.begin ( );
    for ( ; itor != m_perModuleInterSlotsCalList.end ( ); ++itor ) {
	moduleNumbers.push_back ( itor->first);
    }
}

/**************************************************************
 *
 *
 */
void InterSlotCalContainer::getAmodulesInterSlotCalData(InterSlotCalValuesMap& interslotCalValues ) const
{
  //TODO rework module
    std::vector<int> slotNumbers;

    getAllSlotNumbers(slotNumbers);

    std::vector<int>::iterator itor = slotNumbers.begin ( );
    for ( ; itor != slotNumbers.end ( ); ++itor ) {
	int slot = *itor;
	interslotCalValues[slot] = calValue(slot);
    }
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::getAllInterSlotCalValues ( AllModuleInterSlotCalMap&
						  modulesInterSlotCal ) const
{
    std::vector<int> moduleNumbers;

    getAllModuleNumbers ( moduleNumbers );

    std::vector<int>::iterator itor = moduleNumbers.begin ( );
    for ( ; itor != moduleNumbers.end ( ); ++itor ) {
  //TODO rework module
	getAmodulesInterSlotCalData(modulesInterSlotCal[*itor]);
    }

}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::sumAmodulesCalValues ( InterSlotsCalList& slotsCalList,
						double&       sumOfCalValues,
						int&          numberOfSlots )
{
    InterSlotsCalList::const_iterator itor = slotsCalList.begin ( );
    for ( ; itor != slotsCalList.end ( ); ++itor ) {
	AslotCalContainer* calContainer = *itor;
	sumOfCalValues += calContainer->calValue ( );
	numberOfSlots  += 1;
    }
}

/**************************************************************
 *
 *
 */
double
InterSlotCalContainer::calcDefaultCalValue ( )
{
    double sumOfCalValues = 0;
    int    numberOfSlots = 0;

    PerModuleInterSlotsCalList::const_iterator itor = m_perModuleInterSlotsCalList.begin ( );
    for ( ; itor != m_perModuleInterSlotsCalList.end ( ); ++itor ) {
	sumAmodulesCalValues ( *(itor->second), sumOfCalValues,
			       numberOfSlots );
    }

    return (  0 == numberOfSlots ? 0 : sumOfCalValues / numberOfSlots );
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::setDefaultCalValue (  )
{

     setDefaultCalValue( calcDefaultCalValue ( ) );
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::setDefaultCalValue (  double theDefaultCalValue )
{
    AslotCalContainer::setDefaultCalValue ( theDefaultCalValue );
}

/**************************************************************
 *
 *
 */
double
InterSlotCalContainer::defaultCalValue (  ) const
{
    return AslotCalContainer::defaultCalValue ( ) ;
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::displayCal ( std::ostream&       oStream,
				    bool                scaled,
				    const InterSlotsCalList& slotsCalList) const
{
    InterSlotsCalList::const_iterator itor = slotsCalList.begin ( );
    for ( ; itor != slotsCalList.end ( ); ++itor ) {
	AslotCalContainer* calContainer = *itor;
	calContainer->displayCal ( oStream, scaled ? m_calValueTimeScale : 1);
    }
}

/**************************************************************
 *
 *
 */
void 
InterSlotCalContainer::displayCal ( std::ostream& oStream,
				    bool          scaled ) const
{
    PerModuleInterSlotsCalList::const_iterator itor = 
	m_perModuleInterSlotsCalList.begin ( );

    for ( ; itor != m_perModuleInterSlotsCalList.end ( ); ++itor ) {
	displayCal ( oStream, scaled, *(itor->second) );
    }

    oStream << setw ( 10 ) << "Default CalValue " 
	    << setw ( 10 ) << defaultCalValue ( ) << endl;
}


