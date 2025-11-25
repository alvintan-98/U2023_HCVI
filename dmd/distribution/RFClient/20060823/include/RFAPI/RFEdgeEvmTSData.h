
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



#ifndef RFEdgeEvmTSData_h
#define RFEdgeEvmTSData_h



#include "MeasDefs.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"



/*
**   R F E d g e E v m T S S e t t i n g s
*/

class RFEdgeEvmTSSettings
{

    //   C o n s t r u c t o r s

public:

    RFEdgeEvmTSSettings( ) ;



    //   D e s t r u c t o r

public:

    ~RFEdgeEvmTSSettings( ) ;



    //   P u b l i c   O p e r a t o r s

public:

    void operator =
    (
        const RFEdgeEvmTSSettings& rightHandSide
    ) ;



    CSBoolean operator ==
    (
        const RFEdgeEvmTSSettings& rightHandSide
    ) const ;



    CSBoolean operator !=
    (
        const RFEdgeEvmTSSettings& rightHandSide
    ) const ;



    //   P u b l i c   F u n c t i o n s

public:

    void ToString
    (
              CSString&            destString,
        const RFEdgeEvmTSSettings* pPrevious
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSUInt32  m_correlationSearchFrom       ;
    CSUInt32  m_correlationSearchTo         ;
    CSUInt32  m_firstSymbolNumber           ;
    CSChar    m_idealSymbolsFilename[ 256 ] ;
    CSUInt32  m_lastSymbolNumber            ;
    CSBoolean m_requestSymbols              ;
    CSBoolean m_requestWaveform             ;
    CSUInt32  m_trainingSequenceNumber      ;

} ; // end class RFEdgeEvmTSSettings



/*
**   R F E d g e E v m T S R e s u l t s
*/

class RFEdgeEvmTSResults
{

    //   C o n s t r u c t o r s

public:

    RFEdgeEvmTSResults( ) ;



    //   D e s t r u c t o r

public:

    ~RFEdgeEvmTSResults( ) ;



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
    CSFloat32  m_evmBySymbol[ 148 ]          ;
    CSUInt32   m_firstSymbol                 ;
    CSFloat32  m_iSymbols[ 148 ]             ;
    CSUInt32   m_iqWaveformSize              ;
    CSFloat32* m_iWaveform                   ;
    CSUInt32   m_lastSymbol                  ;
    CSFloat32  m_peakEvm                     ;
    CSFloat32  m_qSymbols[ 148 ]             ;
    CSFloat32* m_qWaveform                   ;
    CSUInt32   m_receiver                    ;
    CSFloat32  m_symbolCorrelation           ;
    CSUInt32   m_symbolCount                 ;
    CSFloat32  m_trainingSequenceCorrelation ;

} ; // end RFEdgeEvmTSResults



/*
**   R F E d g e E v m T S D a t a
*/

class RFEdgeEvmTSData
{

    //   C o n s t r u c t o r s

public:

    RFEdgeEvmTSData( ) ;



    //   D e s t r u c t o r s 

public:

    ~RFEdgeEvmTSData( ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFEdgeEvmTSSettings m_currentSettings                ;
    RFEdgeEvmTSSettings m_previousSettings               ;
    RFEdgeEvmTSResults  m_results[ MAX_MULTISITE_SITES ] ;

} ; // end class RFEdgeEvmTSData


#endif // RFEdgeEvmTSData_h

