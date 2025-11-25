#include "Wrap_EVO_Option.h"

namespace stgcore { namespace PrivacyWrappers {

    void Access<EVO_Option>::Update(OpVarStruct* op_var)
    {
        if (IsDisplayAccessAllowed())
            ptr()->::EVO_Option::Update(op_var);
    }

    void Access<EVO_Option>::packOpVarStruct(OpVarStruct* op_var)
    {
        if (IsDisplayAccessAllowed())
            ptr()->::EVO_Option::packOpVarStruct(op_var);
        else
        {
            op_var->name             = strdup(ptr()->GetName());
            op_var->value_expression = strdup("");
            op_var->value_value      = strdup("");
            op_var->value_multivalue = strdup("");
            op_var->value_multirange = strdup("");
            op_var->comment          = strdup("");
            op_var->direction        = 0;
            op_var->mode             = 0;
            op_var->internal         = 0;
        }
    }

    template class Access<::EVO_Option>;
    template class BaseObjectCaster<::EVO_Option>;
}}
