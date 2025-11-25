//****************************************************************************** //
//  Module : actm_ck_loopback.hxx
//  Purpose: Header file for dctm_registry
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_ACTM_CK_LOOPBACK_HXX_)
#define _ACTM_CK_LOOPBACK_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>

#include <dctm_ck.hxx>
// this declared everything we care about.


// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************
// we don't have to redeclare the class, in fact actm_cd_loopback has to be defined in there, right? 
// So we just look good and get included, without doing much.

// here's the maximum width of a digitized waveform:

const int wfmWidth = 1024 * 1024 * 2;  // 2-megawords I believe
const int fftWidth = wfmWidth;

// here are two enums i think will help :

typedef enum {none, loTerm, cmvTerm } DCTM_ASRC_OFFSET_CONNECTION ; // what's our standard for enum texts?
 
enum DCTM_ASRC_DIFF_MODE {singEnd, diff, psuedoD}; // and do we prefer 'enum' or 'typedef enum'? HEY YOU



#endif // _ACTM_CK_LOOPBACK_HXX_
