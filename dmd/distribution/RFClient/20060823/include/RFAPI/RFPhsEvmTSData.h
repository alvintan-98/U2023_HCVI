
/*============================================================================*
 |                                                                            |
 | Copyright (C) 2006, Credence Systems Corp.                                 |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence Systems Corporation. No part of this  |
 | program may be copied, transmitted, or duplicated by any means without     |
 | prior written approval of Credence Systems Corporation.                    |
 |                                                                            |
 *============================================================================*/



#ifndef RFPhsEvmTSData_h
#define RFPhsEvmTSData_h



#include "MeasDefs.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"



/*
**   R F P h s E v m T S S e t t i n g s
*/

class RFPhsEvmTSSettings
{

    //   C o n s t r u c t o r s

public:

    RFPhsEvmTSSettings( ) ;



    //   D e s t r u c t o r

public:

    ~RFPhsEvmTSSettings( ) ;



    //   P u b l i c   O p e r a t o r s

public:

    void operator =
    (
        const RFPhsEvmTSSettings& rightHandSide
    ) ;



    CSBoolean operator ==
    (
        const RFPhsEvmTSSettings& rightHandSide
    ) const ;



    CSBoolean operator !=
    (
        const RFPhsEvmTSSettings& rightHandSide
    ) const ;



    //   P u b l i c   F u n c t i o n s

public:

    void ToString
    (
              CSString&            destString,
        const RFPhsEvmTSSettings* pPrevious
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSUInt32  m_correlationSearchFrom  ;
    CSUInt32  m_correlationSearchTo    ;
    CSUInt32  m_firstSymbolNumber      ;
    CSUInt32  m_lastSymbolNumber       ;
    CSBoolean m_requestSymbols         ;
    CSBoolean m_requestWaveform        ;
    CSBoolean m_uplinkMessage          ;

} ; // end class RFPhsEvmTSSettings



/*
**   R F P h s E v m T S R e s u l t s
*/

class RFPhsEvmTSResults
{

    //   C o n s t r u c t o r s

public:

    RFPhsEvmTSResults( ) ;



    //   D e s t r u c t o r

public:

    ~RFPhsEvmTSResults( ) ;



    //   P u b l i c   F u n c t i o n s

public:

    void ProcessResultMessage
    (
        CSTokenizer& tokenizer
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSUInt32   m_correlationIndex[ 2 ]       ;
    CSFloat32  m_evm                         ;
    CSFloat32  m_evmBySymbol[ 112 ]          ;
    CSFloat32  m_iSymbols[ 112 ]             ;
    CSUInt32   m_iqWaveformSize              ;
    CSFloat32* m_iWaveform                   ;
    CSFloat32  m_peakEvm                     ;
    CSFloat32  m_qSymbols[ 112 ]             ;
    CSFloat32* m_qWaveform                   ;
    CSUInt32   m_receiver                    ;
    CSFloat32  m_symbolCorrelation           ;
    CSUInt32   m_symbolCount                 ;
    CSFloat32  m_trainingSequenceCorrelation ;

} ; // end RFPhsEvmTSResults



/*
**   R F P h s E v m T S D a t a
*/

class RFPhsEvmTSData
{

    //   C o n s t r u c t o r s

public:

    RFPhsEvmTSData( ) ;



    //   D e s t r u c t o r s 

public:

    ~RFPhsEvmTSData( ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFPhsEvmTSSettings m_currentSettings                ;
    RFPhsEvmTSSettings m_previousSettings               ;
    RFPhsEvmTSResults  m_results[ MAX_MULTISITE_SITES ] ;

} ; // end class RFPhsEvmTSData


#endif // RFPhsEvmTSData_h

