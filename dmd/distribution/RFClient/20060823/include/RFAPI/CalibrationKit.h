
#ifndef CalibrationKit_H
#define CalibrationKit_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2002, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSStatus.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC CalibrationKit
{

public:

/*============================================================================*
    Default constructor
 *============================================================================*/
    CalibrationKit();


/*============================================================================*
    Constructor. Given a filename, this opens the file, reads the cal kit
    information, and closes the file.
 *============================================================================*/
    CalibrationKit
    (
        const CSChar* fileName // [in]
    );


/*============================================================================*
    Constructor. Given a filename, this opens the file, reads the cal kit
    information, and closes the file.
 *============================================================================*/
    CalibrationKit
    (
        const CSChar*   fileName, // [in]
              CSStatus& status
    );


/*============================================================================*
    Copy constructor
 *============================================================================*/
    CalibrationKit
    (
        const CalibrationKit& source // [in] Object to copy
    );


/*============================================================================*
    Copy consturctor.
 *============================================================================*/
    CalibrationKit::CalibrationKit
    (
        const CalibrationKit* source // [in] Source to copy from
    );


/*============================================================================*
    Destructor
 *============================================================================*/
    ~CalibrationKit();


    const CSChar* GetConnectorType() const;


/*============================================================================*
    Returns an array of 4 capacitances.
 *============================================================================*/
    const CSFloat32* GetFemaleOpenCapacitance() const;


    CSFloat32 GetFemaleOpenDelay_pSec() const;


    const CSChar* GetFemaleOpenPartNumber() const;


    CSFloat32 GetFemaleShortDelay_pSec() const;



    const CSChar* GetFemaleShortPartNumber() const;


    const CSChar* GetFemaleTerminationPartNumber() const;


    CSFloat32 GetImpedence_Ohms() const;


/*============================================================================*
    Returns an array of 4 capacitances.
 *============================================================================*/
    const CSFloat32* GetMaleOpenCapacitance() const;


    CSFloat32 GetMaleOpenDelay_pSec() const;


    const CSChar* GetMaleOpenPartNumber() const;


    CSFloat32 GetMaleShortDelay_pSec() const;



    const CSChar* GetMaleShortPartNumber() const;


    const CSChar* GetMaleTerminationPartNumber() const;


    const CSChar* GetManufacturer() const;


    const CSChar* GetModelNumber() const;


    CSFloat32 GetThruDelay_pSec() const;


    CSFloat32 GetThruLoss_dBAt1GHz() const;


/*============================================================================*
    Loads cal kit values from a file.
 *============================================================================*/
    void Load
    (
        const CSChar* fileName // [in]
    );


/*============================================================================*
    Loads cal kit values from a file.
 *============================================================================*/
    void Load
    (
        const CSChar*   fileName, // [in]
              CSStatus& status
    );


    void Load
    (
        CSTokenizer& tokenizer // [in]
    );


    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status
    );


/*============================================================================*
    Saves cal kit values to a file.
 *============================================================================*/
    void Save
    (
        const CSChar* fileName
    ) const;


    void Save
    (
        FILE*    fp,
        CSUInt32 indent= 0
    ) const;


//  S e t s

    void SetConnectorType
    (
        const CSChar* connectorType
    );


    void SetFemaleOpenCapacitance
    (
        CSFloat32 c0,
        CSFloat32 c1,
        CSFloat32 c2,
        CSFloat32 c3
    );


    void SetFemaleOpenDelay_pSec
    (
        CSFloat32 delay
    );


    void SetFemaleOpenPartNumber
    (
        const CSChar* partNumber
    );


    void SetFemaleShortDelay_pSec
    (
        CSFloat32 delay
    );


    void SetFemaleShortPartNumber
    (
        const CSChar* partNumber
    );


    void SetFemaleTerminationPartNumber
    (
        const CSChar* partNumber
    );


    void SetImpedence_Ohms
    (
        CSFloat32 impedence
    );


    void SetMaleOpenCapacitance
    (
        CSFloat32 c0,
        CSFloat32 c1,
        CSFloat32 c2,
        CSFloat32 c3
    );


    void SetMaleOpenDelay_pSec
    (
        CSFloat32 delay
    );


    void SetMaleOpenPartNumber
    (
        const CSChar* partNumber
    );


    void SetMaleShortDelay_pSec
    (
        CSFloat32 delay
    );


    void SetMaleShortPartNumber
    (
        const CSChar* partNumber
    );


    void SetMaleTerminationPartNumber
    (
        const CSChar* partNumber
    );


    void SetManufacturer
    (
        const CSChar* manufacturer
    );


    void SetModelNumber
    (
        const CSChar* modelNumber
    );


    void SetThruDelay_pSec
    (
        CSFloat32 delay
    );


    void SetThruLoss_dBAt1GHz
    (
        CSFloat32 loss
    );


private:

/*============================================================================*
    Used by the Load function to get the next token.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,               // [out]
        CSTokenizer& tokenizer,           // [in]
        CSBoolean    preserveCase = false // [in]
    );


    CSChar    m_connectorType[64];
    CSFloat32 m_femaleOpenCapacitance[4];
    CSFloat32 m_femaleOpenDelay_pSec;
    CSChar    m_femaleOpenPartNumber[64];
    CSFloat32 m_femaleShortDelay_pSec;
    CSChar    m_femaleShortPartNumber[64];
    CSChar    m_femaleTerminationPartNumber[64];
    CSFloat32 m_impedence_ohms;
    CSFloat32 m_maleOpenCapacitance[4];
    CSFloat32 m_maleOpenDelay_pSec;
    CSChar    m_maleOpenPartNumber[64];
    CSFloat32 m_maleShortDelay_pSec;
    CSChar    m_maleShortPartNumber[64];
    CSChar    m_maleTerminationPartNumber[64];
    CSChar    m_manufacturer[64];
    CSChar    m_modelNumber[64];
    CSFloat32 m_thruDelay_pSec;
    CSFloat32 m_thruLoss_dBAt1GHz;
};

#endif 

