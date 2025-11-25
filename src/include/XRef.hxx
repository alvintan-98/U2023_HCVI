//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Ivan-Pierre Batinic
// Module: XRef.hxx
// Created: Jun 06, 1996
// Description:
//
// Xref.hxx is intended as a cpp macro inclusion file; the macros herein
// should be named with the format:
//
//      <given_object>[_...]_[_<modifier>]_<target_object>[_<verb>]
//
// Any simple defines must reflect system architecture in terms of object
// numerical or connective relations, utilitized within the cross-referencing
// macros.
//
// For example, the the PEC/Channel ID relationships have their own section
// where given either object's ID, one or more other object ID's may be either
// returned, or checked against other simple constants.  <<IPB>>
// 

#ifndef XREF_HXX
#define XREF_HXX

  //
 // PEC & Channel Algorithmic Macros: Translate the PEC/Channel mapping madness <<IPB>>
//

#define PINS_PER_PEC                          8

#define MAX_TPEC                                 MAX_TPINS / PINS_PER_PEC

#define PEC_MIN_CHAN(_pec_)            (((PINS_PER_PEC *( _pec_ / 2)) * 2) + (_pec_ & 1))
#define PEC_MAX_CHAN(_pec_)          (PEC_MIN_CHAN(_pec_) + (PINS_PER_PEC * 2) - 2)

#define CHAN_PEC(_chn_)                     (((_chn_ / (PINS_PER_PEC * 2)) * 2) + (_chn_ & 1))
#define CHAN_ISIN_PEC(_chn_,_pec_) ((_chn_ <= PEC_MAX_CHAN(_pec_)) && (_chn_ >= PEC_MIN_CHAN(_pec_)))
                             
  //
 // Domain Conversions and Material Characteristics <<IPB>>
//  NOTE: Specs and approximations courtesy of Motorola ECLiPS Data

#define SPEC_GLASS_EPOXY_ER 4.8  // Dielectric constant (G10 & FR4 (std) boards) 
#define SPEC_GLASS_POLYMIDE_ER 4.5  // Dielectric constant (Harsh Env. boards) 
#define SPEC_PTFE_ER 2.1          // Dielectric constant (PTFE: Glass-Teflon) 

#define APPROX_COAX_TPD(_Er_) /* Er: dielec. K; returns: nS/ft. */  (1.016 * sqrt(_Er_))
                                   

#define SPEC_RG174_TPD_INCH 135 pS 
#define SPEC_RG174_TPD_FOOT ( SPEC_RG174_TPD_INCH * 12 )

#define TPD_RG174_INCH(_tpd_)     (_tpd_ / (SPEC_RG174_TPD_INCH) )
#define TPD_RG174_FOOT(_tpd_)     (_tpd_ / (SPEC_RG174_TPD_FOOT) )

  //
 // Unit Conversions
//

#define CM_INCHES(_cm_)       (_cm_ / 2.54)
#define INCHES_CM(_in_)       (_in_ * 2.54)

#define MM_INCHES(_mm_)       (_mm_ / 25.4)
#define INCHES_MM(_in_)       (_in_ * 25.4)

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif


