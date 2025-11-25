#include "CSCMultiWavePmuTools.h"
#include <stdio.h>
#include <cmath>

#include "CInstrumentType.h"
#include <set>
#include <vector>
#include <map>

using namespace multiwave;
using namespace std;

CSCMultiWaveEightPmuTools *CSCMultiWaveEightPmuTools::m_instance = NULL;
/** 
******************************************************************************

@brief CSCMultiWavePmuTools
       
@param 

@return

*****************************************************************************/

CSCMultiWaveEightPmuTools::CSCMultiWaveEightPmuTools() : multiwave::extended::singeltonAbstract()
{
	m_instance = this;
}

/** 
******************************************************************************

@brief ~CSCMultiWavePmuTools
       
@param 

@return

*****************************************************************************/

CSCMultiWaveEightPmuTools::~CSCMultiWaveEightPmuTools()
{
	m_instance = NULL;
}

