
#ifndef CLASS_H
#define CLASS_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFTools/CSList.h"

INTERNAL_USE_FILE

class MeasurementGroup;
class CSMeasurement;

/*======================================================================*
    Measurement Group List
 *======================================================================*/

class MGList : public CSListT<MeasurementGroup>
{

public:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    MGList();

/*======================================================================*
    Destructor
 *======================================================================*/
   ~MGList();

/*======================================================================*
    Find an MG by name
    Will return a null pointer if not found, 
    and throwIfNotFound==false
 *======================================================================*/
    MeasurementGroup* FindMG
    (
        const CSChar* MGName,
        CSBoolean throwIfNotFound = false
    );
    
/*======================================================================*
    Find an MG by ID
    Will return a null pointer if not found, 
    and throwIfNotFound==false
 *======================================================================*/
    MeasurementGroup* FindMGByID
    (
        const CSChar* MGID,
        CSBoolean throwIfNotFound = false
    );
    
/*======================================================================*
    Find an MG by load ID
    Will return a null pointer if not found, 
    and throwIfNotFound==false
 *======================================================================*/
    MeasurementGroup* FindMGByLoadID
    (
        const CSChar* MGID,
        CSBoolean throwIfNotFound = false
    );
    
/*======================================================================*
    Find an <MG,Measurement> by name
    Will return a null pointer if not found, 
    and throwIfNotFound==false
 *======================================================================*/
    CSMeasurement* FindMeas
    (
        const CSChar* MGName,
        const CSChar* MeasName,
        CSBoolean throwIfNotFound = false
    );
    
/*======================================================================*
    Find an <MG,Measurement> by ID
    Will return a null pointer if not found, 
    and throwIfNotFound==false
 *======================================================================*/
    CSMeasurement* FindMeasByID
    (
        const CSChar* MGID,
        const CSChar* MeasID,
        CSBoolean throwIfNotFound = false
    );
    
/*======================================================================*
    Find an <MG,Measurement> by load ID
    Will return a null pointer if not found, 
    and throwIfNotFound==false
 *======================================================================*/
    CSMeasurement* FindMeasByLoadID
    (
        const CSChar* MGID,
        const CSChar* MeasID,
        CSBoolean throwIfNotFound = false
    );
    
private:

};

#endif   // ifndef CLASS_H
