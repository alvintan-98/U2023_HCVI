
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



#ifndef RFBlueTooth2EvmTSData_h
#define RFBlueTooth2EvmTSData_h



#include "MeasDefs.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"



/*
**   R F B l u e T o o t h 2 E v m T S S e t t i n g s
*/

class RFBlueTooth2EvmTSSettings
{

    //   C o n s t r u c t o r s

public:

    RFBlueTooth2EvmTSSettings( ) ;



    //   D e s t r u c t o r

public:

    ~RFBlueTooth2EvmTSSettings( ) ;



    //   P u b l i c   O p e r a t o r s

public:

    void operator =
    (
        const RFBlueTooth2EvmTSSettings& rightHandSide
    ) ;



    CSBoolean operator ==
    (
        const RFBlueTooth2EvmTSSettings& rightHandSide
    ) const ;



    CSBoolean operator !=
    (
        const RFBlueTooth2EvmTSSettings& rightHandSide
    ) const ;



    //   P u b l i c   F u n c t i o n s

public:

    void ToString
    (
              CSString&            destString,
        const RFBlueTooth2EvmTSSettings* pPrevious
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSUInt32  m_numberOfSymbols ;
    CSBoolean m_requestSymbols  ;
    CSBoolean m_requestWaveform ;
    CSUInt32  m_syncSearchFrom  ;
    CSUInt32  m_syncSearchTo    ;

} ; // end class RFBlueTooth2EvmTSSettings



/*
**   R F B l u e T o o t h 2 E v m T S R e s u l t s
*/

class RFBlueTooth2EvmTSResults
{

    //   C o n s t r u c t o r s

public:

    RFBlueTooth2EvmTSResults( ) ;



    //   D e s t r u c t o r

public:

    ~RFBlueTooth2EvmTSResults( ) ;



    //   P u b l i c   F u n c t i o n s

public:

    void ProcessResultMessage
    (
        CSTokenizer& tokenizer
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

	CSFloat32  m_devm              ;
	CSFloat32* m_devmBySymbol      ;
	CSUInt32   m_devmBySymbolCount ;
    CSFloat32  m_evm               ;
    CSFloat32* m_evmBySymbol       ;
    CSUInt32   m_evmBySymbolCount  ;
	CSFloat32  m_peakDevm          ;
    CSFloat32  m_peakEvm           ;
    CSUInt32   m_receiver          ;
    CSFloat32  m_symbolCorrelation ;
    CSUInt32   m_symbolCount       ;
    CSFloat32* m_symbolsI          ;
    CSFloat32* m_symbolsQ          ;
    CSFloat32  m_syncCorrelation   ;
    CSUInt32   m_syncIndex[ 2 ]    ;
    CSUInt32   m_waveformCount     ;
    CSFloat32* m_waveformI         ;
    CSFloat32* m_waveformQ         ;

} ; // end RFBlueTooth2EvmTSResults



/*
**   R F B l u e T o o t h 2 E v m T S D a t a
*/

class RFBlueTooth2EvmTSData
{

    //   C o n s t r u c t o r s

public:

    RFBlueTooth2EvmTSData( ) ;



    //   D e s t r u c t o r s 

public:

    ~RFBlueTooth2EvmTSData( ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFBlueTooth2EvmTSSettings m_currentSettings                ;
    RFBlueTooth2EvmTSSettings m_previousSettings               ;
    RFBlueTooth2EvmTSResults  m_results[ MAX_MULTISITE_SITES ] ;

} ; // end class RFBlueTooth2EvmTSData


#endif // RFBlueTooth2EvmTSData_h

