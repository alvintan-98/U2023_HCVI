
/*============================================================================*
 |                                                                            |
 | Copyright (C) 2005, Credence Systems Corp.                                 |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence Systems Corporation. No part of this  |
 | program may be copied, transmitted, or duplicated by any means without     |
 | prior written approval of Credence Systems Corporation.                    |
 |                                                                            |
 *============================================================================*/



#ifndef RFWcdmaEvmData_h
#define RFWcdmaEvmData_h



#include "MeasDefs.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"



/*
**   R F E d g e A c p r S e t t i n g s
*/

class RFWcdmaEvmSettings
{

    //   C o n s t r u c t o r s

public:

    RFWcdmaEvmSettings( ) ;



    //   D e s t r u c t o r

public:

    ~RFWcdmaEvmSettings( ) ;



    //   P u b l i c   O p e r a t o r s

public:

    void operator =
    (
        const RFWcdmaEvmSettings& rightHandSide
    ) ;



    CSBoolean operator ==
    (
        const RFWcdmaEvmSettings& rightHandSide
    ) const ;



    CSBoolean operator !=
    (
        const RFWcdmaEvmSettings& rightHandSide
    ) const ;



    //   P u b l i c   F u n c t i o n s

public:

    void ToString
    (
        CSString& destString
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSChar    m_idealWaveformName[ 1024 ]   ;
    CSBoolean m_recomputeInternalParameters ;
    CSBoolean m_samplesRequested            ;
    CSBoolean m_symbolsRequested            ;

} ; // end class RFWcdmaEvmSettings



/*
**   R F E d g e A c p r R e s u l t s
*/

class RFWcdmaEvmResults
{

    //   C o n s t r u c t o r s

public:

    RFWcdmaEvmResults( ) ;



    //   D e s t r u c t o r

public:

    ~RFWcdmaEvmResults( ) ;



    //   P u b l i c   F u n c t i o n s

public:

    void ProcessResultMessage
    (
        CSTokenizer& tokenizer
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSFloat32  m_evm            ;
    CSFloat32* m_iSamples       ;
    CSFloat32* m_iSymbols       ;
    CSUInt32   m_maxSampleCount ;
    CSUInt32   m_maxSymbolCount ;
    CSFloat32* m_qSamples       ;
    CSFloat32* m_qSymbols       ;
    CSUInt32   m_sampleCount    ;
    CSUInt32   m_symbolCount    ;

} ; // end RFWcdmaEvmResults



/*
**   R F E d g e A c p r D a t a
*/

class RFWcdmaEvmData
{

    //   C o n s t r u c t o r s

public:

    RFWcdmaEvmData( ) ;



    //   D e s t r u c t o r s 

public:

    ~RFWcdmaEvmData( ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFWcdmaEvmSettings m_currentSettings                ;
    RFWcdmaEvmSettings m_previousSettings               ;
    RFWcdmaEvmResults  m_results[ MAX_MULTISITE_SITES ] ;

} ; // end class RFWcdmaEvmData


#endif // RFWcdmaEvmData_h

