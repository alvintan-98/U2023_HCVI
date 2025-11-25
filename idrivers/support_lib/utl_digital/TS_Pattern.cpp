// ***************************************************************************** 
// TS_Pattern.cpp
// ***************************************************************************** 

#include "TS_Pattern.h"
#include <vector>

// *****************************************************************************
//        TSPattern class
// *****************************************************************************

//virtual
TSPattern::~TSPattern()
{
    DestroyTranslators();
    _translators.clear();
    _translation_ids.clear();
    _translation_req.clear();
}

void TSPattern::AddTranslationId(int domain_index, int translation_id)
{
    if (domain_index >= _translation_ids.size())
	_translation_ids.resize(domain_index +1);

    std::vector<int>& domain_transaltion_ids = _translation_ids[domain_index];
    domain_transaltion_ids.push_back(translation_id);
}

int TSPattern::
GetTranslationId(int domain_index, int index) const
{
    if (domain_index >= _translation_ids.size()) return -1;
    const std::vector<int>& domain_trans_ids =  _translation_ids[domain_index];
    if (index >= domain_trans_ids.size()) return -1;
    return domain_trans_ids[index];
}

int TSPattern::
GetTranslationIndex(int domain_index, int translation_id) const
{
    if (domain_index >= _translation_ids.size()) return -1  ;
    const std::vector<int>& domain_trans_ids =  _translation_ids[domain_index];
    
    int num_translations = domain_trans_ids.size();
    int trans_index = 0;
    for (;trans_index < num_translations && domain_trans_ids[trans_index] != translation_id; trans_index++);
    return (trans_index < num_translations) ? trans_index : -1;
}



int TSPattern::
GetNumDomains() const
{
    return _translation_ids.size();
}

int TSPattern::
GetNumTranslations(int domain_index) const
{
    if (domain_index >= _translation_ids.size()) return 0;
    return  _translation_ids[domain_index].size();
}

bool TSPattern::
IsTranslationRequired(int domain_index, int trans_index ) const
{
    if (domain_index >= _translation_req.size()) return false;
    const std::vector<bool>& domain_trans_req = _translation_req[domain_index];
    if (trans_index >= domain_trans_req.size()) return false;
    return domain_trans_req[trans_index];
}

void TSPattern::
SetTranslationRequiredFlag(int domain_index, int trans_index, bool flag_value) 
{
    if (domain_index >= _translation_req.size()) 
	_translation_req.resize(domain_index+1);
    
    std::vector<bool>& domain_trans_req = _translation_req[domain_index];
    if (trans_index >= domain_trans_req.size())
	domain_trans_req.resize(trans_index+1);

    domain_trans_req[trans_index] = flag_value;
}


bool TSPattern::
IsTranslationRequired(int domain_index) const
{
    if (domain_index >= _translation_req.size()) return false;
    return _domain_translation_req[domain_index];
}

void TSPattern::
SetTranslationRequiredFlag(int domain_index, bool flag_value) 
{
    if (domain_index >= _domain_translation_req.size()) 
	_domain_translation_req.resize(domain_index+1);
    _domain_translation_req[domain_index] = flag_value;
}


// Find a translator knowing the index
UTLBaseTranslator* TSPattern::
GetTranslatorByIndex(int domain_index, int trans_index)
{
    if (domain_index >= _translation_ids.size()) return NULL;
    if (domain_index >= _translators.size()) return NULL;
    std::vector<UTLBaseTranslator*>& domain_translators = _translators[domain_index];
    if (trans_index >= domain_translators.size()) return NULL;
    return (UTLBaseTranslator*)domain_translators[trans_index];
}



void TSPattern::
StoreTranslator(int domain_index, int trans_index, UTLBaseTranslator* translator)
{
    if (domain_index >= _translators.size())
	_translators.resize(domain_index +1);

    std::vector<UTLBaseTranslator*>& domain_transators = _translators[domain_index];
    if (trans_index >= domain_transators.size()) 
	domain_transators.resize(trans_index+1);
    domain_transators[trans_index] = translator;	
}

void TSPattern::
DestroyTranslators()
{
    std::vector<std::vector<UTLBaseTranslator*> >::iterator domain_it;
    for (domain_it = _translators.begin(); domain_it != _translators.end(); domain_it++) {
	std::vector<UTLBaseTranslator*>::iterator trans_it;
	std::vector<UTLBaseTranslator*>& domain_translators = *domain_it;
	    for (trans_it = domain_translators.begin(); trans_it != domain_translators.end(); ++trans_it) {
		if (*trans_it) {
		    delete *trans_it;
		    *trans_it = NULL;          
		}
	    }
    }
#if defined(STAND_ALONE)
    _translators.resize(0);
    _translation_ids.resize(0);
    _domain_translation_req.resize(0);
    _translation_req.resize(0);
#endif
}

// API to validate the current pattern has compiled all the pins to load across the digital slices.
// Returns false, if for any digital slice of the pattern, whole instrument variation is missing or
// if one or more pins are are missing from the instrument variation.
// Returns true, if there are no pins to load for the digital type.
bool TSPattern::
CheckPatternPinCompilation(const int digital_type_id, const utl_HWAttr& digital_type_attr) const
{
#if !defined(STAND_ALONE)
    UTLPatternSupport utlPat(_pId);
    UTLDigitalSliceIter dsIter = utlPat.GetDigitalSliceIter();
    for (dsIter.Begin(digital_type_attr); !dsIter.End(); ++dsIter) { 
        UTLDigitalSlice slice = (*dsIter); 
	const UTL::PinML srcPins = utlPat.GetPins(slice); 
	utl_IPinML iSrcPins = UTL_GetInternalPinML(srcPins);
	iSrcPins.SetFilter(digital_type_attr);

	utl_IPinML iInstrPins;
	// we know that there is at least one pin in this slice belongs to utl_HWAttr 'digital_type_attr'
	// we are finding the first PatternLV with the specified digitalId
	UTLPatternType patType(UTL_END_PATTERN_CONTENT_TYPES, digital_type_id, slice.GetDataRatio());
	UTLInstrPatVarSupport instrPat = utlPat.GetTranslatedPatternVar(slice, patType, true);
	if ( instrPat.Valid() ) {
	    const UTL::PinML instrPins = instrPat.GetPins();
	    iInstrPins = UTL_GetInternalPinML(instrPins);
	    if(iInstrPins >=  iSrcPins) { // this is a comparason of unfiltered pins!!!
		continue;
	    }
	}

	// we get here could because there are pins of other 'digital_type_attr's in 'srcPins'
	// let's exam one pin at a time, 'digital_type_attr' pins only this time.
	std::set<int> missingPgids;
	// calculate missing pins, start from all pins of this type from src pattern,
	for (utl_IPinMLIter pinIter = iSrcPins.Begin(); !pinIter.End() ; pinIter++ ) {
	    int pgid = (*pinIter).GetPgid();
	    missingPgids.insert(pgid);
	}

	// minus the pins that have already been compiled
	if ( instrPat.Valid() ) {
	    for (utl_IPinMLIter pinIter = iInstrPins.Begin(); !pinIter.End() ; pinIter++ ) {
		int pgid = (*pinIter).GetPgid();
		missingPgids.erase(pgid);
	
	    }
	}

	if(missingPgids.empty()) {
	    continue;
	}

	// report error
	std::stringstream msg;  
	msg << "Problem encountered in TSPattern::CheckPatternPinCompilation(). In pattern \"" << utlPat.GetName() << "\", pins : ";
	int i = 0;
	for(std::set<int>::iterator iter=missingPgids.begin(); iter != missingPgids.end(); ++iter, ++i) {
	    if(i == 5) {
		msg << "..., ";
		break;
	    }
	    const UTL::PinML pin = UTL_GetPinMLFromPgid(*iter);
	    msg << pin << ", ";
	}
	msg << "reside on instrument of type \"" << UTLPatternSupport::GetDigitalTypeIdName(digital_type_id) << "\", but these pins have not been compiled for this instrument type.";
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, msg.str().c_str());
	return false;
    }
#endif // !(STAND_ALONE)
    return true;
}















