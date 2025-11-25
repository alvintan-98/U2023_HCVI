// *****************************************************************************
// File:        UTL_BaseTranslator.cpp
// Description: Base class for all translators.

#include "UnisonDriver.h"
#include "UTL_BaseTranslator.h"

//int vectors_added         = 0; 

// uncomment this out to enable debug_printfs
// #define debug_printfs


// -------------------------------------------------------------------------------------------------------
/****************************************************************************
                class UTLBaseTranslator
 ****************************************************************************/

UTLBaseTranslator::UTLBaseTranslator(unsigned int translation_id): 
    _transId(translation_id),
    _execMode(1),
    _sourceAddr(0),
    _labelIndex(-1),
    _vectors_added(0),
    _partial_translation(0)
{
}


UTLBaseTranslator::~UTLBaseTranslator()
{
}

