////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Henk Zantman
// Module:      EVe_Domains.hxx
// Created:     Oct 23, 2001
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/23/01  hfz  Initial implementation
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/etic/EVe_Domains.hxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef EVE_DOMAINS_HXX
#define EVE_DOMAINS_HXX

#include <etic/BaseEtic.hxx>
#include <Segments.hxx>
#include <mtplib/mtp_endian.hxx>

/* 
 *  The EVe_Domains etic is used by system software to set/reset the segment info
 *  and segment config structures in the tpa cxt.
 */

class EVe_Domains : public EVe_BaseEtic
{
    public:
        enum DomainType {
            SET_USED_SEGMENTS,
            SET_ACTIVE_SEGMENTS,
            SET_SEGMENT_CONFIG,
            CLEAR_SEGMENT_CONFIG,
            SET_SEGMENT_RESERVED,
            INVALID_SEGMENT
        };

        /* constructor for setting SegmentConfig */
        EVe_Domains (DomainType type, int which, const ev_SegmentConfig &config);
        /* constructor for clearing SegmentConfig */
        EVe_Domains (DomainType type, int which);
        /* constructor for changing the Reserved flag */
        EVe_Domains (DomainType type, int which, boolean flag);

        void SetDomain (int domain);
        void SetReserved (boolean flag);

#if defined (TPA)
        void SetSegmentConfig ();
        void ClearSegmentConfig();
        void SetSegmentReserved ();
#endif
            struct _bits_{
                BITFIELD3(
                    unsigned int Spare    : 27,  // spare bits
                    unsigned int Reserved :  1,  // set/reset flag for the reserved domain
                    unsigned int Domain   :  4   // holds which physical domain (1 of 16) is being processed / handled
                )
            } ;

    private:
        DomainType Type;
        ev_SegmentConfig Config;

        union {
            unsigned32 Word;
            _bits_ bits;
        };
        ETIC_DECLARATIONS(EVe_Domains);
};

#endif
