//
// CSCIncidentEdgeCal.h
// November 21, 2011
// Kurt R. Bunce
// 
// On Diamond Systems, incident edge timing calibration was paerformed 
// during the same task as slot calibration.  The Load board on Phoenix
// systems makes this impossible.  We need to move that code to a
// separate task that runs without a load board.
//
#if !defined( _CSC_INCIDENT_EDGE_H )
#define _CSC_INCIDENT_EDGE_H

#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"

namespace CSC
{
    namespace Diag
    {
        namespace Dpin96
        {
            class CSCIncidentEdgeCal : public CSCDynamicFormatLogic
            {
    		    virtual void registerTask(void);
    		    virtual int runTask(void);
                void runSlot (void);
            public:
                CSCIncidentEdgeCal(void);
                virtual ~CSCIncidentEdgeCal(void);
            };
        }
    }
}
#endif // _CSC_INCIDENT_EDGE_H
