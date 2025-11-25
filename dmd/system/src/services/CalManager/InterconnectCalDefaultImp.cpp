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

#include "InterconnectCalDefaultImp.h"

//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
InterconnectCalDefaultImp::InterconnectCalDefaultImp ( )
{
}

/**************************************************************
 *
 *
 */
InterconnectCalDefaultImp::~InterconnectCalDefaultImp ( )
{
}

/**************************************************************
 *
 *
 */
double 
InterconnectCalDefaultImp::getCalValue(unsigned int ,   // slot
					 unsigned int)   // channelNumber
{
    return 0;
}

