
#ifndef ResultsCallback_H
#define ResultsCallback_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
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

 /*=======================================================*
  | Purpose:
  |     Results callback object of a CSMeasurement
  |     This object is passed to CSMeasurement::AddResultsCallback
  |     to add a callback to a measurement.
  |     The function specified in the object will be called
  |     when new data arrives
  |     The callback is removed by deleting the callback object
  |
  |     The callback function must have the signature specified
  |     by ResultCallbackFunc below
  |
  *=======================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSList.h"

INTERNAL_USE_FILE

class CSMeasurement;

typedef void (*ResultCallbackFunc)
(
    CSMeasurement*  pMeas,              // [in] originating measurement
    void*           userData            // [in] user data passed in AddResultsCallback call
);

class RFAPI_LINKSPEC ResultCallback : public CSLinkT<ResultCallback>
{

public:


/*======================================================================*
    Constructor
 *======================================================================*/
    ResultCallback
    (
        CSMeasurement*    pMeasurement, // [in] pointer to base measurement
        ResultCallbackFunc  function,   // [in] pointer to function to call on callback
        void*               userData    // [in] arbitrary data passed on callback
    ) : m_pMeasurement(pMeasurement),
        m_function(function),
        m_userData(userData)
    {
    }


/*======================================================================*
    Call the callback
 *======================================================================*/
    void CallCallback()
    {
        (*m_function)(m_pMeasurement, m_userData);
    }

    CSMeasurement*      m_pMeasurement;
    ResultCallbackFunc  m_function;
    void*               m_userData;
};

#endif   // ifndef ResultsCallback_H

