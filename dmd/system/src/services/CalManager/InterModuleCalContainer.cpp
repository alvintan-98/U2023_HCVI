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
#include <sstream>
#include <assert.h>

#include "OutputImpl.h"

#include "InterModuleCalContainer.h"

//--------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

AmoduleCalContainer::AmoduleCalContainer ( int _moduleNumber, double _calValue )
    : m_moduleNumber ( _moduleNumber ), m_calValue ( _calValue )
{
}

/**************************************************************
 *
 *
 */
void
AmoduleCalContainer::displayCal ( std::ostream& oStream,
				  double        calValueTimeScale ) const
{
    oStream << "\t Module " << m_moduleNumber << " " 
	    << m_calValue /  calValueTimeScale << endl;
}

/**************************************************************
 *
 *
 */
InterModuleCalContainer::InterModuleCalContainer( )
{
    // nano seconds
    m_calValueTimeScale = 1e-9;
}

/**************************************************************
 *
 *
 */
InterModuleCalContainer::~InterModuleCalContainer( )
{
    ModulesCalList::iterator itor = m_modulesCalList.begin ( );
    for ( ; itor != m_modulesCalList.end ( ); ++itor ) {
	delete *itor;
    }

    m_modulesCalList.clear ( );
}

/**************************************************************
 *
 *
 */
void 
InterModuleCalContainer::setCalValueTimeScale ( double calValueTimeScale )
{
    m_calValueTimeScale = calValueTimeScale;
}

/**************************************************************
 *
 *
 */
const AmoduleCalContainer*
InterModuleCalContainer::getModuleCalContainer ( int _moduleNumber ) const
{
    ModulesCalList::const_iterator itor = m_modulesCalList.begin ( );
    for ( ; itor != m_modulesCalList.end ( ); ++itor ) {
	AmoduleCalContainer* calContainer = *itor;
	if ( calContainer->moduleNumber ( ) == _moduleNumber ) {
	    return *itor;
	}
    }
    return 0;
}

/**************************************************************
 *
 *
 */
bool InterModuleCalContainer::hasModule ( int moduleNumber )
{

    return getModuleCalContainer ( moduleNumber ) != 0 ;
}

/**************************************************************
 *
 *
 */
void InterModuleCalContainer::addOneModuleCal ( int moduleNumber,
					   double _calValue )
					   
{
    assert ( hasModule ( moduleNumber ) == false );

    AmoduleCalContainer* aCalContainer = 
	new AmoduleCalContainer ( moduleNumber,
				  _calValue * m_calValueTimeScale );

    m_modulesCalList.push_back ( aCalContainer );
}

/**************************************************************
 *
 *
 */
double InterModuleCalContainer::calValue ( int _moduleNumber ) const
{
    static std::map<int,bool> errorDisplayed;

    double cal = 0;

    const AmoduleCalContainer* aCalContainer = getModuleCalContainer ( _moduleNumber );
    if ( 0 != aCalContainer ) {
	cal = aCalContainer->calValue ( ); 
    } else if ( m_modulesCalList.size ( ) != 0 && 
		( errorDisplayed.find ( _moduleNumber ) == errorDisplayed.end ( ) ) ) {
	errorDisplayed[ _moduleNumber ] = true;
	std::stringstream oStream;
	oStream << "The Calibration for module " << _moduleNumber
		<< " is not found.";
	CSCOutputImpl::getInstance()->output(csc::Warning_T, oStream.str().c_str());
    }

    return cal;
}

/**************************************************************
 *
 *
 */
void 
InterModuleCalContainer::getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const
{
    ModulesCalList::const_iterator itor = m_modulesCalList.begin ( );
    for ( ; itor != m_modulesCalList.end ( ); ++itor ) {
	AmoduleCalContainer* calContainer = *itor;
	moduleNumbers.push_back ( calContainer->moduleNumber ( ) );
    }
}


/**************************************************************
 *
 *
 */
void 
InterModuleCalContainer::displayCal ( std::ostream& oStream,
				 bool          scaled ) const
{
    ModulesCalList::const_iterator itor = m_modulesCalList.begin ( );
    for ( ; itor != m_modulesCalList.end ( ); ++itor ) {
	AmoduleCalContainer* calContainer = *itor;
	calContainer->displayCal ( oStream, scaled ? m_calValueTimeScale : 1);
    }
}


