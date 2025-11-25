#pragma once
#include "mtplib/ev_type.h"
#include "program_data/BaseObject.h"

class BaseSymbol;
namespace stgcore { namespace ProgramData { class BaseObject; } }

ev_type convertUnisonTypeToEvType(stgcore::ProgramData::UnisonType type);

void LoadBaseSymbol(const stgcore::ProgramData::BaseObject& programDataBaseObject, BaseSymbol* baseSymbol);

// transfer base object fields from BaseSymbol to ProgramData object
void SaveBaseSymbol(const BaseSymbol* baseSymbol, stgcore::ProgramData::BaseObject& programDataBaseObject);
