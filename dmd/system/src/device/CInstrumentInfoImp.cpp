// Copyright (C) 2002 Credence Systems Corporation
// Author: Charles Ko


/* EG 07/16/03
the following commmented code was in many get.. functions but it doesn't
work properly if one just try to get the string in one created by default
constructor (example: string name; getInstrmtName(name);) So it was removed.*/
/*
	if ( InstrumentName.capacity() < m_strIntrmtName.size() ){
		return false;
	}
*/

#include "CSCInstrumentTypes.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include <string>
#include <iostream>


using namespace std; //sfw, moved inside module from header
using namespace LTXC;

