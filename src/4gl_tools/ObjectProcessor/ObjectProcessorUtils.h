#pragma once
#include "program_data/Field.h"
#include "mtplib/ev_type.h"
#include <memory>

class BaseSymbol;
class Expr;
namespace stgcore {
namespace ProgramData {
    class ObjectReference;
    class BaseObject;
    class Expression;
}
namespace ObjectProcessor {
    ProgramData::Expression GetExpression(const Expr* ee);
    void                    LoadExpression(Expr* expr, const ProgramData::Field<ProgramData::Expression>& programDataExpressionField);
    void                    LoadExpression(Expr* expr, const ProgramData::Expression& programDataExpression);

    // transfer base object fields from ProgramData to BaseSymbol object
    void LoadBaseSymbol(const ProgramData::BaseObject& programDataBaseObject, BaseSymbol* baseSymbol);

    // transfer base object fields from BaseSymbol to ProgramData object
    void SaveBaseSymbol(const BaseSymbol* baseSymbol, ProgramData::BaseObject& programDataBaseObject);

    // this is the main lookup for an ObjectReference. It will create and load the references BaseSymbol if needed
    BaseSymbol* GetReferencedObject(const ProgramData::ObjectReference& reference, bool optionallyLoad = true, bool optionallyCreateForwardReference = false);

    // This is used by the ExternalReference object to get the BaseSymbols for its child objects
    BaseSymbol*                              GetReferencedObject(const std::shared_ptr<ProgramData::BaseObject>& baseObject);
    std::shared_ptr<ProgramData::BaseObject> GetBaseObjectForBaseSymbol(const BaseSymbol* baseSymbol);
    std::shared_ptr<ProgramData::BaseObject> GetBaseObjectFromName(const std::string& name);
    ProgramData::ObjectReference             GetReferenceToBaseSymbol(const BaseSymbol* baseSymbol, bool setReference = false);


    std::string ev_type_to_string(ev_type type);

    void ObjectProcessorAdvisory(const char* formatString, ...);
    void ObjectProcessorError(const char* formatString, ...);
}
}
