/*------------------------------------------------------------------------------
 *
 *
 *
 *
 *------------------------------------------------------------------------------
 */

#include <stdlib.h>
#include <iostream>

#include "DcTaskDoneServer.h"
#include "system/include/services/DPIN96CardImp.h"

#include <string>

#include <set>
#include <vector>
#include <map>


using namespace LTXC;

std::map<unsigned int, CSCCardImpBase* > DcTaskDoneServer::m_cardImps;
