// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_Sequence.cxx
//
// Created: May, 2010
//
// Function: manages the defined HSIO send and capture sequences
//	
//
//
// History:
//    5/17/10   KGong  Initial version
//
//

#include "HSIO_Sequence.hxx"
#include "string"
#include "map"
#include "BaseEtic.hxx"

extern void SerdesTraceError (const char *filename, int line_num, const char *fmt, ...);

// ***************************************************************************************
//     HSIO_SequenceMgr class
// ***************************************************************************************

HSIO_SequenceMgr * HSIO_SequenceMgr::_instance = NULL;    // static singleton pointer

HSIO_SequenceMgr::HSIO_SequenceMgr() :
    _sequences (),
    _seqBeingDefined (NULL)
{
    // Intentionally kept blank
}

HSIO_SequenceMgr::~HSIO_SequenceMgr()
{
    removeAllSequences();
}

// get pointer to singleton
HSIO_SequenceMgr * HSIO_SequenceMgr::getInstance()
{
#if defined(PHASE_EXEC_LIB)
    if (_instance == NULL) {
        _instance = new HSIO_SequenceMgr();
    }
#endif // #if defined(PHASE_EXEC_LIB)
    if (_instance == NULL) {
	// Give error to the user about incorrect usage and/or process
    }
    return _instance;
}


bool  HSIO_SequenceMgr::removeAllSequences()
{
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_SequenceMgr::removeAllSequences ()");
    bool status = true;
    for ( HSIO_SequenceMap::iterator itr = _sequences.begin(); 
	  itr != _sequences.end(); ++itr )
    {
	HSIO_Sequence *seq = itr->second; 
	TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SequenceMgr::removeAllSequences (...), seq = 0x%08x", seq);
	delete seq;
    }
    _sequences.clear();

    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_SequenceMgr::removeAllSequences () = %d", (int)status);
    return (status);
}
const HSIO_Sequence *HSIO_SequenceMgr::getSequence( const int index ) const
{
    if(index >= _sequences.size())
    {
	SerdesTraceError(__FILE__, __LINE__, 
			 "HSIO_SequenceMgr::getSequence(index = %d), index is beyound the size of the sequence list %d.",
			 index, _sequences.size());
	return NULL;
    }

    int idx = 0;
    for (HSIO_SequenceMap::const_iterator itr = _sequences.begin(); 
	  itr != _sequences.end(); ++itr, idx++ )
    {
	if(idx == index)
	{
	    return itr->second; 
	}

    }
    return NULL;
}

const HSIO_Sequence *  HSIO_SequenceMgr::findSeqWithPgidAndSeqAddr(const EV_Pgid &pgid, int32 seqAddr)
{
    for ( HSIO_SequenceMap::iterator itr = _sequences.begin(); 
	  itr != _sequences.end(); ++itr )
    {
	HSIO_Sequence *seq = itr->second; 

	if((seqAddr >= seq->getSeqMemAddr()) &&
	   (seqAddr < seq->getSeqMemAddr() + seq->getSeqMemSize ()) &&
	   pgid.HasIntersection(seq->getPins()) ) 
	{
	    return seq;
	}
    }

    return NULL;
}

// ***************************************************************************************
//     HSIO_Sequence class
// ***************************************************************************************

HSIO_Sequence::HSIO_Sequence(HSIO_SequenceType seqType,
			     const char *name,
			     const EV_Pgid &pins,
			     int symbolLength,
			     ev_RTLS_serdes_disparity disparity):
    _seqType(seqType),
    _name(name),
    _symbolLength(symbolLength),
    _disparity(disparity), 
    _subRate(1), // defaults to prime rate
    _seqMemPatId(-1),
    _seqMemAddr(-1),
    _patMemPatId(-1),
    _patMemAddr(-1),
    _patMemSize(0),
    _seqDefCompleted(false)
{ 
    _pins.Allocate();
    _pins.Copy(pins);
    _loadedPins.Allocate();
    // Register myself as being defined
    HSIO_SequenceMgr *segMgr = HSIO_SequenceMgr::getInstance();
    segMgr->setSeqBeingDefined(this);
}

HSIO_Sequence::~HSIO_Sequence()
{
    ev_PG_Deallocate(_pins);
    ev_PG_Deallocate(_loadedPins);
}

bool HSIO_Sequence::isSubRateOK(int sub_rate)
{
    bool return_status = true;
    if(_subRate == 1)
    {
	if((sub_rate < 2 || sub_rate > 62) && ((sub_rate % 2) != 0))
	{
	    SerdesTraceError(__FILE__, __LINE__, "SubRate can be 1 or an even integer between 2 to 62");
            return_status = false;
	}
	_subRate = sub_rate;
    }
    else
    {
	if(sub_rate != _subRate)
	{
	    SerdesTraceError(__FILE__, __LINE__, "SubRate for this sequence has already been defined as %d", _subRate);
	    return_status = false;
	}
    }
    return (return_status);
}

