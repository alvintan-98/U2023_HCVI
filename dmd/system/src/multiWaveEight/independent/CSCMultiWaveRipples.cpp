#include "CSCMultiWaveRipplesRW.h"

#include <cmath>
#include <iostream>


using namespace CSC::DMD;
using namespace std;

/**
******************************************************************************

@brief CSCMultiWaveRipples

@param 

@return

*****************************************************************************/

CSCMultiWaveRipples::CSCMultiWaveRipples(const std::string& name)
{
	m_name 	= name;
	m_rw	= new CSCMultiWaveRipplesRW(this);
	
	/*if( dynamic_cast<CSCMultiWaveArbitraryWave> ())
	{
		cout << "Iam a CSCMultiWaveArbitraryWave!!" << endl; 
	}
	else if( dynamic_cast<CSCMultiWaveSineWave> ())
	{
		cout << "Iam a CSCMultiWaveSineWave!!" << endl;
	}
	else ( dynamic_cast<CSCMultiWaveRampWave> () )
	{
		cout << "Iam a CSCMultiWaveRampWave!!" << endl;
	}
	else
	{
		cout << "Iam a CSCMultiWaveRipples!!" << endl;
}*/
}
/**
******************************************************************************

@brief ~CSCMultiWaveRipples

@param 

@return

*****************************************************************************/

CSCMultiWaveRipples::~CSCMultiWaveRipples() 
{
	if ( m_rw )
	{	
		delete ( m_rw );
	}
}

/**
******************************************************************************

@brief getName

@param 

@return std::string

*****************************************************************************/

std::string CSCMultiWaveRipples::getName()
{
	return m_name; 
}

// ---------------------------------------------------------------------------
// ---------------------------- CSCSyncTracks --------------------------------
// ---------------------------------------------------------------------------

CSCSyncTracks::CSCSyncTracks(const CSCSyncTypes &syncType,const CSCSyncOperation &initValue)
{
	m_syncType = syncType;
}

CSCSyncTracks::~CSCSyncTracks()
{
}

void CSCSyncTracks::set(CSCSyncOperation type,unsigned int begin,unsigned int width)
{
	if(begin + width > m_syncs.size())
	{
		m_syncs.resize(begin + width);
	}

	for( unsigned int i = begin; i < begin + width; i++ )
	{
		m_syncs[i] = type; 
	}
}
