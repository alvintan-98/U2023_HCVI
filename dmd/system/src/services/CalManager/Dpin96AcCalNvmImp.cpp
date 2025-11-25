//
//------------------------------------------------------------------------------
//
// This class is responsible for reading the tg calibration
// values for the DPIN96.
//
//------------------------------------------------------------------------------
//
#include <sstream>
#include <iomanip>
#include <vector>
#include <map>


#include "OutputImpl.h"

#include "Dpin96AcCalNvmImp.h"

//------------------------------------------------------------------------------
//

using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
Dpin96AcCalNvmContainer::Dpin96AcCalNvmContainer(int slot)
    : m_tgCalibrated ( false ),
      m_interSlotCalValid ( false ),
      m_slot ( slot ) 
{
}

/**************************************************************
 *
 *
 */
Dpin96AcCalNvmImp::Dpin96AcCalNvmImp(int slot, const Dpin96AcCalNvmContainer &dpin96AcCALNvmContainer)
    : m_slot ( slot ),
      m_venusType ( CSC::DMD::keVenusOther ),
      m_acCalVersion ( acCalVersion, 0 , 0, 0 )
{
    if ( dpin96AcCALNvmContainer.m_tgCalibrated  == false )  return;

    m_venusType = dpin96AcCALNvmContainer.m_venusType;

    m_calDate = dpin96AcCALNvmContainer.m_calDate;

    m_tgCalContainer.setCalValueTimeScale ( dpin96AcCALNvmContainer.m_timeScale );

    m_acCalVersion.setMajorVer( dpin96AcCALNvmContainer.m_majorRev );
    m_acCalVersion.setMinorVer( dpin96AcCALNvmContainer.m_minorRev );

    extractCalValues ( dpin96AcCALNvmContainer.m_allTgEdgeTypesCal, 
		       dpin96AcCALNvmContainer.m_timeScale );
}

/**************************************************************
 *
 *
 */
void
Dpin96AcCalNvmImp::readCalFile( )
{
#ifdef DEBUG_MODE
    	std::stringstream strStrem ;
	strStrem << " Getting Ac Calibration for Dpin96 slot " << m_slot << "from on board EPROM." << endl;
	CSCOutputImpl::getInstance()->output(csc::Warning_T, strStrem.str( ).c_str ( ) );
#endif
}

/**************************************************************
 *
 *
 */
void
Dpin96AcCalNvmImp::extractCalValues ( const AllTgEdgeTypesCalValues& allCalValues,
				      double                         timeScale)				 
{
    AllTgEdgeTypesCalValues::const_iterator itor;

    for ( itor = allCalValues.begin ( ); itor != allCalValues.end ( ); ++itor ) {

	const string& edgeName = itor->first;

	const VectorOfUnsignedIntVector& oneEdgeTypeCalValues = itor->second;
	
	extractOneEdgeCalValues ( edgeName, oneEdgeTypeCalValues, timeScale );

    }
}

/**************************************************************
 *
 *
 */
void
Dpin96AcCalNvmImp::extractOneEdgeCalValues ( const string&                         edgeName, 
					     const vector< vector<unsigned int> >& oneEdgeTypeCalValues,
					     double                                timeScale)
{
    for ( unsigned int chnl = 0 ; chnl < oneEdgeTypeCalValues.size ( ); ++chnl ) {

	OneChnlCalContainer& oneChnlCalContainer = 
	    m_tgCalContainer.oneChnlCalContainer ( chnl );

	const vector<unsigned int>& oneChnlCalValues = oneEdgeTypeCalValues[ chnl ];

	for ( unsigned int tgNum = 0 ; tgNum < oneChnlCalValues.size ( ); ++tgNum ) {

	    AtgCalContainer& aTgCalContainer = 
		oneChnlCalContainer.tgCalContainer ( tgNum, m_venusType );
	
	    aTgCalContainer[ edgeName ] = oneChnlCalValues[ tgNum ] * timeScale;
	}

    }
}

/**************************************************************
 *
 *
 */
void 
Dpin96AcCalNvmImp::display ( std::ostream& oStream,
			     bool          scaled )
{
    oStream << endl << " Calibration values from on board EEprom " << endl << endl;
    char ctimeBuf[32];
    ctime_r(&m_calDate, ctimeBuf);
    oStream << " Calibrated on : " << ctimeBuf << endl;
    m_tgCalContainer.display ( oStream, m_venusType, scaled );
}

/**************************************************************
 *
 *
 */
double 
Dpin96AcCalNvmImp::getTgCalValue ( int                 chnlNum,
				   int                 tgNumber, 
				   const std::string& edgeName )
{
    AtgCalContainer&  atgCal = 
	m_tgCalContainer.getOneTgCalContainer ( chnlNum, tgNumber, m_venusType );

    if ( atgCal.find ( edgeName ) == atgCal.end ( ) ) {
	return 0;
    }

    return atgCal [ edgeName ];
}

/**************************************************************
 *
 *
 */
const CSCSFWVersion& 
Dpin96AcCalNvmImp::getAcCalVersion ( ) const
{
    return m_acCalVersion;
}

/**************************************************************
 *
 *
 */
void
Dpin96AcCalNvmImp::runTest ( )
{
}


