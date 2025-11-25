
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



#ifndef RFEdgeAcprData_h
#define RFEdgeAcprData_h



#include "MeasDefs.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"


static const CSUInt32 MAX_EDGEACPR_BANDS = MAX_ACPR_BANDS;


/*
**   R F E d g e A c p r S e t t i n g s
*/

class RFEdgeAcprSettings
{

    //   C o n s t r u c t o r s

public:

    RFEdgeAcprSettings( ) ;



    //   D e s t r u c t o r

public:

    ~RFEdgeAcprSettings( ) ;



    //   P u b l i c   O p e r a t o r s

public:

    void operator =
    (
        const RFEdgeAcprSettings& rightHandSide
    ) ;



    CSBoolean operator ==
    (
        const RFEdgeAcprSettings& rightHandSide
    ) const ;



    CSBoolean operator !=
    (
        const RFEdgeAcprSettings& rightHandSide
    ) const ;



    //   P u b l i c   F u n c t i o n s

public:

    void ToString
    (
        CSString&                   destString,
        const RFEdgeAcprSettings*   pPrevious
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSUInt32  m_bandCount                     ;
    CSFloat64 m_bandwidths [ MAX_EDGEACPR_BANDS ] ;
    CSFloat64 m_frequencies[ MAX_EDGEACPR_BANDS ] ;

} ; // end class RFEdgeAcprSettings



/*
**   R F E d g e A c p r R e s u l t s
*/

class RFEdgeAcprResults
{

    //   C o n s t r u c t o r s

public:

    RFEdgeAcprResults( ) ;



    //   D e s t r u c t o r

public:

    ~RFEdgeAcprResults( ) ;



    //   P u b l i c   F u n c t i o n s

public:

    void ProcessResultMessage
    (
        CSTokenizer& tokenizer
    ) ;



    //   I n s t a n c e   V a r i a b l e s

public:

    CSUInt32  m_powerCount                     ;
    CSFloat32 m_powers_dBm  [ MAX_EDGEACPR_BANDS ] ;
    CSFloat32 m_powers_Watts[ MAX_EDGEACPR_BANDS ] ;

    CSUInt32  m_ratioCount                                  ;
    CSFloat32 m_ratiosNormalized_dB  [ MAX_EDGEACPR_BANDS - 1 ] ;
    CSFloat32 m_ratiosUnNormalized_dB[ MAX_EDGEACPR_BANDS - 1 ] ;

} ; // end RFEdgeAcprResults



/*
**   R F E d g e A c p r D a t a
*/

class RFEdgeAcprData
{

    //   C o n s t r u c t o r s

public:

    RFEdgeAcprData( ) ;



    //   D e s t r u c t o r s 

public:

    ~RFEdgeAcprData( ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFEdgeAcprSettings m_currentSettings                ;
    RFEdgeAcprSettings m_previousSettings               ;
    RFEdgeAcprResults  m_results[ MAX_MULTISITE_SITES ] ;

} ; // end class RFEdgeAcprData


#endif // RFEdgeAcprData_h

