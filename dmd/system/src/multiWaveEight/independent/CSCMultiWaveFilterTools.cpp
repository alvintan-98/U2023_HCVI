#include "CSCMultiWaveFilterTools.h"
#include "CardImpBase.h"
#include <stdio.h>

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;

CSCMultiWaveEightFilterTools *CSCMultiWaveEightFilterTools::m_instance = NULL;

/**
 * constructor 
 *
 */

CSCMultiWaveEightFilterTools::CSCMultiWaveEightFilterTools() : multiwave::extended::singeltonAbstract()
{
	m_instance = this;
}

/**
 * destructor
 *
 */

CSCMultiWaveEightFilterTools::~CSCMultiWaveEightFilterTools()
{
	m_instance = NULL;
}
