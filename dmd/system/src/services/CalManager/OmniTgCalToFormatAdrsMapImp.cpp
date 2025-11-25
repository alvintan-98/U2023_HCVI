#include <iostream>
#include <string>
#include <vector>

#include "OmniTgCalToFormatAdrsMapImp.h"
#include <map>
#include "CalUtility.h"
#include <iterator>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace CSC::DMD::CalManager;


OmniTgCalToFormatAdrsMap* 
OmniTgCalToFormatAdrsMap::OmniTgCalToFormatAdrsMapInstance ( )
{
    return OmniTgCalToFormatAdrsMapImp::OmniTgCalToFormatAdrsMapImpInstance ( );
}

/**************************************************************
 *
 *
 */
OmniTgCalToFormatAdrsMapImp*
OmniTgCalToFormatAdrsMapImp::OmniTgCalToFormatAdrsMapImpInstance ( )
{
    if ( 0 == m_omniTgCalToFormatAdrsMapImp ) {

	m_omniTgCalToFormatAdrsMapImp = new OmniTgCalToFormatAdrsMapImp ( );

	atexit ( OmniTgCalToFormatAdrsMapImp::deleteInstance );
    }

    return m_omniTgCalToFormatAdrsMapImp;
}

//--------------------------------------------------------------------------------
//

OmniTgCalToFormatAdrsMapImp* 
OmniTgCalToFormatAdrsMapImp::m_omniTgCalToFormatAdrsMapImp = 0;

/**************************************************************
 *
 *
 */
OmniTgCalToFormatAdrsMapImp::OmniTgCalToFormatAdrsMapImp ( )
{ 
    init ( );
}

/**************************************************************
 *
 *
 */
OmniTgCalToFormatAdrsMapImp::~OmniTgCalToFormatAdrsMapImp ( )
{
}


void
OmniTgCalToFormatAdrsMapImp::init ( )
{
    for (int j = 0; j < 29; ++j)
    {
        m_tgCalToTgFormatAdrsMap[j] = "DrvL";
        m_tgCalToTgFormatAdrsMap[j + 64] = "DrvH";
    }
    for (int j = 30; j < 64; ++j)
    {
        m_tgCalToTgFormatAdrsMap[j] = "StrbL";
        m_tgCalToTgFormatAdrsMap[j + 64] = "StrbH";
    }

    m_tgCalToTgFormatAdrsMap[0]  = "DrvL";   //  Unknown to low 
    m_tgCalToTgFormatAdrsMap[1]  = "DrvH";   //  never used 
    m_tgCalToTgFormatAdrsMap[8]  = "DrvL";   //  unknown to low 
    m_tgCalToTgFormatAdrsMap[9]  = "DrvL";   //  unknown to low 
    m_tgCalToTgFormatAdrsMap[13] = "DrvHiz"; //  Required for Timing Cal Char. Tools do not change
    m_tgCalToTgFormatAdrsMap[17] = "DrvL";   //  unknown to low 
    m_tgCalToTgFormatAdrsMap[18] = "DrvL";   //  unknown to low 
    m_tgCalToTgFormatAdrsMap[24] = "DrvL";   //  unknown to low 
    m_tgCalToTgFormatAdrsMap[29] = "DrvHiz"; //  unknown to High 

    // Compare low section starts
    m_tgCalToTgFormatAdrsMap[30] = "StrbL";  //  Required for Timing Cal Char. Tools do not change
    m_tgCalToTgFormatAdrsMap[31] = "StrbH";  //  Required for Timing Cal Char. Tools do not change
    m_tgCalToTgFormatAdrsMap[44] = "OpenW";  //  
    m_tgCalToTgFormatAdrsMap[45] = "StrbZ";  //  unknown to unknown 
    m_tgCalToTgFormatAdrsMap[46] = "StrbZ";  //  never used 
    m_tgCalToTgFormatAdrsMap[59] = "StrbL";  //  strobe for low 
    m_tgCalToTgFormatAdrsMap[63] = "StrbL";  //  never used 

    // Software test section
#if 0  // Take a look in bringup tool tomake sure it gets where it should
    m_tgCalToTgFormatAdrsMap[32] = "DrvL";
    m_tgCalToTgFormatAdrsMap[33] = "DrvH";
    m_tgCalToTgFormatAdrsMap[34] = "DrvHL";
    m_tgCalToTgFormatAdrsMap[35] = "DrvHiz";
    m_tgCalToTgFormatAdrsMap[36] = "StrbL";
    m_tgCalToTgFormatAdrsMap[37] = "StrbLZ";
    m_tgCalToTgFormatAdrsMap[38] = "StrbLV";
    m_tgCalToTgFormatAdrsMap[39] = "StrbH";
    m_tgCalToTgFormatAdrsMap[40] = "StrbHZ";
    m_tgCalToTgFormatAdrsMap[41] = "StrbHV";
    m_tgCalToTgFormatAdrsMap[42] = "StrbV";
    m_tgCalToTgFormatAdrsMap[43] = "StrbZ";
    m_tgCalToTgFormatAdrsMap[44] = "OpenW";
#endif
    // Drive High section starts 

    m_tgCalToTgFormatAdrsMap[64] =  "DrvL";  //  never used 
    m_tgCalToTgFormatAdrsMap[65] =  "DrvH";  //  unknow to high 
    m_tgCalToTgFormatAdrsMap[72] =  "DrvH";  //  unknow to high  
    m_tgCalToTgFormatAdrsMap[73] =  "DrvH";  //  unknow to high 
    m_tgCalToTgFormatAdrsMap[77] =  "DrvHiz"; //  Required for Timing Cal Char. Tools do not change
    m_tgCalToTgFormatAdrsMap[81] =  "DrvH";  //  unknow to high 
    m_tgCalToTgFormatAdrsMap[82] =  "DrvH";  //  unknow to high 
    m_tgCalToTgFormatAdrsMap[88] =  "DrvH";  //  unknow to high 
    m_tgCalToTgFormatAdrsMap[93] =  "DrvHiz"; //  unknow to high Z 

    // Compare high section starts 
    m_tgCalToTgFormatAdrsMap[94]  = "StrbL"; // Required for Timing Cal Char. Tools do not change
    m_tgCalToTgFormatAdrsMap[95]  = "StrbH"; // Required for Timing Cal Char. Tools do not change
    m_tgCalToTgFormatAdrsMap[108] = "OpenW"; // never used 
    m_tgCalToTgFormatAdrsMap[109] = "StrbZ"; // never used 
    m_tgCalToTgFormatAdrsMap[110] = "StrbZ"; // CW, EH, EL 
    m_tgCalToTgFormatAdrsMap[123] = "StrbH"; //   
    m_tgCalToTgFormatAdrsMap[127] = "StrbH"; // CW,EH, CL 
}


/**************************************************************
 *
 *
 */
TgCalToTgFormatAdrsMap& 
OmniTgCalToFormatAdrsMapImp::getTgCalToTgFrmtAdrsMap ( )
{
    return m_tgCalToTgFormatAdrsMap;
}


/**************************************************************
 *
 *
 */
void OmniTgCalToFormatAdrsMapImp::display ( std::ostream& oStream )
 {
     displayMap ( oStream, m_tgCalToTgFormatAdrsMap );
 }

/**************************************************************
 *
 *
 */
void 
OmniTgCalToFormatAdrsMapImp::deleteInstance ( )
{
    if ( 0 != m_omniTgCalToFormatAdrsMapImp ) {
	delete m_omniTgCalToFormatAdrsMapImp;
	m_omniTgCalToFormatAdrsMapImp = 0;
    }
}
