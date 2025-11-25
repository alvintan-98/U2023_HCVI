#include <string>
#include <map>
#include <vector>

#include "VarInternals.h"
#include "VarMacros.h"

using namespace UTL;

// *****************************************************************************

static std::map<std::string, int> & GlobalVarLU()
{
    static std::map<std::string, int> * _instance = new std::map<std::string, int>();
    return *_instance;
}
static std::vector<BasicVar *> & GlobalVars()
{
    static std::vector<BasicVar *> * _instance = new std::vector<BasicVar *>();
    return *_instance;
}
static std::vector<BasicVar *> & InitGlobalVars()
{
    static std::vector<BasicVar *> * _instance = new std::vector<BasicVar *>();
    return *_instance;
}
static std::vector<int> & InitVarLocs()
{
    static std::vector<int> * _instance = new std::vector<int>();
    return *_instance;
}

void utl_BasicVar::InitGlobalsOnStart()
{
    std::lock_guard<std::recursive_mutex> lock(utlSvMutex());
    for (int ii = 0; ii < InitGlobalVars().size(); ii++) {
        int gloc = InitVarLocs()[ii];
        if ((InitGlobalVars()[ii] != NULL) && (gloc >= 0) && (gloc < GlobalVars().size()) && (GlobalVars()[gloc] != NULL)) 
            *(GlobalVars()[gloc]) = *(InitGlobalVars()[ii]);
    }
}

static BasicVar &UTL_CreateInLibrary(const char *var_name, const BasicVar &init, GLOBAL_VAR_INIT init_control)
{

    const char *lu_name = var_name;
    if ((lu_name == NULL) || (strlen(lu_name) < 1)) {
        char buff[1024];
        sprintf(buff, "Attempt to create Global variable (Type %s, Config %s) with NULL or empty string.", utl_TypeName(init.GetType()), utl_ConfigName(init.GetConfig()));
        utl_SVReportError(UTL_ERR_TYPE_CHANGE, buff);
        lu_name = "NULL";
    }
    std::map<std::string, int>::iterator it1 = GlobalVarLU().find(lu_name);
    if (it1 == GlobalVarLU().end()) {
        std::lock_guard<std::recursive_mutex> lock(utlSvMutex());
        int loc = GlobalVars().size();
        BasicVar *ptr = new BasicVar(init);
        ptr -> OptimizeForLoadedSites();
        if (init.CreatedAsBasicVar() == false)
            ptr -> LockType();
        GlobalVars().push_back(ptr);
        GlobalVarLU()[lu_name] = loc;
        if (init_control == INIT_ON_START) {
            int loc2 = InitGlobalVars().size();
            BasicVar *ptr2 = new BasicVar(init);
            if (init.CreatedAsBasicVar() == false)
                ptr2 -> LockType();
            InitGlobalVars().push_back(ptr2);
            InitVarLocs().push_back(loc);
        }
        return *(GlobalVars()[loc]);
    }
    BasicVar &ret = *(GlobalVars()[it1 -> second]);
    if ((ret.GetType() != init.GetType()) || (ret.GetConfig() != init.GetConfig())) {
        char buff[1024];
        sprintf(buff, "Global variable %s: Attempt to modify variable type (%s) / config (%s) from previous definition (%s : %s)",
                ((var_name == NULL) || strlen(var_name) < 1) ? "Un-named" : var_name, utl_TypeName(ret.GetType()), utl_ConfigName(ret.GetConfig()),
                utl_TypeName(init.GetType()), utl_ConfigName(init.GetConfig()));
        utl_SVReportError(UTL_ERR_TYPE_CHANGE, buff);
    }
    if (init_control == INIT_ON_LOAD) {
        ret = UTL_VOID;                 // might be an array that needs to be reset
        ret = init;
    }
    return ret;
}

BasicVar &BasicVar::CreateInLibrary(const char *var_name, const BasicVar &init, GLOBAL_VAR_INIT init_control)
{
    return UTL_CreateInLibrary(var_name, init, init_control);
}

// *****************************************************************************


BaseGlobalVar::BaseGlobalVar(const char *var_name, const BasicVar &val, GLOBAL_VAR_INIT init) : Var(UTL_CreateInLibrary(var_name, val, init))
{
}

BaseGlobalVar::~BaseGlobalVar()
{
}

BaseGlobalVar &BaseGlobalVar::operator = (const BaseGlobalVar &ot)
{
    Var = ot.Var;
    return *this;
}

const BasicVar &BaseGlobalVar::GetValue() const
{
    return Var;
}

namespace UTL{ 
std::ostream &operator << (std::ostream &ostr, const BaseGlobalVar &sv)
{
    ostr << sv.GetValue();
    return ostr;
}
} // namespace UTL 

// *****************************************************************************

#define GLOBAL_MACRO(name) \
    Global ## name::Global ## name(const char *var_name, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, name(), init) { }                           \
    Global ## name::Global ## name(const char *var_name, const name &val, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, val, init) { }             \
    Global ## name::Global ## name(const char *var_name, const Global ## name &ot, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ot.Var, init) { } \
    Global ## name::~Global ## name() { }                                                                                                            \
    Global ## name &Global ## name::operator = (const Global ## name &ot) { Var = ot.Var; return *this; }                                            \
    name &Global ## name::Value() { return ( name &)Var; }                                                                                           \
    const name &Global ## name::Value() const { return (const name &)Var; }                                                                          \
    Global ## name::operator name &() { return ( name &)Var; }                                                                                       \
    Global ## name::operator const name &() const { return (const name &)Var; }

#define SV_TYPE_IMPL(display, pre, post, type, cfg) \
    GLOBAL_MACRO(pre ## post) \
    GLOBAL_MACRO(ArrayOf ## pre ## post)

SV_TYPES_MACRO_NOENUM()

#undef SV_TYPE_IMPL














// *****************************************************************************

GlobalPinM::GlobalPinM(const char *var_name, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, PinM(), init)
{
}

GlobalPinM::GlobalPinM(const char *var_name, const PinM &val, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, val, init)
{
}

GlobalPinM::GlobalPinM(const char *var_name, const GlobalPinM &ot, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ot.Var, init)
{
}

GlobalPinM::~GlobalPinM()
{
}

GlobalPinM &GlobalPinM::operator = (const GlobalPinM &ot)
{
    Var = ot.Var;
    return *this;
}

PinML GlobalPinM::operator + (const GlobalPinM &ot) const
{
    PinML temp((const PinM &)Var);
    temp += ot.Value();
    return temp;
}

PinM &GlobalPinM::Value()
{
    return (PinM &)Var;
}

const PinM &GlobalPinM::Value() const
{
    return (const PinM &)Var;
}

GlobalPinM::operator PinM &()
{
    return (PinM &)Var;
}

GlobalPinM::operator const PinM &() const
{
    return (const PinM &)Var;
}

// *****************************************************************************

GlobalPinML::GlobalPinML(const char *var_name, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, PinML(), init)
{
}

GlobalPinML::GlobalPinML(const char *var_name, const PinML &val, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, val, init)
{
}

GlobalPinML::GlobalPinML(const char *var_name, const GlobalPinML &ot, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ot.Var, init)
{
}

GlobalPinML::~GlobalPinML()
{
}

GlobalPinML &GlobalPinML::operator = (const GlobalPinML &ot)
{
    Var = ot.Var;
    return *this;
}

PinML GlobalPinML::operator + (const GlobalPinM &ot) const
{
    PinML temp((const PinML &)Var);
    temp += ot.Value();
    return temp;
}

PinML GlobalPinML::operator + (const GlobalPinML &ot) const
{
    PinML temp((const PinML &)Var);
    temp += ot.Value();
    return temp;
}

PinML GlobalPinML::operator - (const GlobalPinM &ot) const
{
    PinML temp((const PinML &)Var);
    temp -= ot.Value();
    return temp;
}

PinML GlobalPinML::operator - (const GlobalPinML &ot) const
{
    PinML temp((const PinML &)Var);
    temp -= ot.Value();
    return temp;
}

PinML &GlobalPinML::Value()
{
    return (PinML &)Var;
}

const PinML &GlobalPinML::Value() const
{
    return (const PinML &)Var;
}

GlobalPinML::operator PinML &()
{
    return (PinML &)Var;
}

GlobalPinML::operator const PinML &() const
{
    return (const PinML &)Var;
}

// *****************************************************************************

GlobalArrayOfPinM::GlobalArrayOfPinM(const char *var_name, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ArrayOfPinM(), init)
{
}

GlobalArrayOfPinM::GlobalArrayOfPinM(const char *var_name, const ArrayOfPinM &val, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, val, init)
{
}

GlobalArrayOfPinM::GlobalArrayOfPinM(const char *var_name, const GlobalArrayOfPinM &ot, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ot.Var, init)
{
}

GlobalArrayOfPinM::~GlobalArrayOfPinM()
{
}

GlobalArrayOfPinM &GlobalArrayOfPinM::operator = (const GlobalArrayOfPinM &ot)
{
    Var = ot.Var;
    return *this;
}

ArrayOfPinM &GlobalArrayOfPinM::Value()
{
    return (ArrayOfPinM &)Var;
}

const ArrayOfPinM &GlobalArrayOfPinM::Value() const
{
    return (const ArrayOfPinM &)Var;
}

GlobalArrayOfPinM::operator ArrayOfPinM &()
{
    return (ArrayOfPinM &)Var;
}

GlobalArrayOfPinM::operator const ArrayOfPinM &() const
{
    return (const ArrayOfPinM &)Var;
}

// *****************************************************************************

GlobalArrayOfPinML::GlobalArrayOfPinML(const char *var_name, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ArrayOfPinML(), init)
{
}

GlobalArrayOfPinML::GlobalArrayOfPinML(const char *var_name, const ArrayOfPinML &val, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, val, init)
{
}

GlobalArrayOfPinML::GlobalArrayOfPinML(const char *var_name, const GlobalArrayOfPinML &ot, GLOBAL_VAR_INIT init) : BaseGlobalVar(var_name, ot.Var, init)
{
}

GlobalArrayOfPinML::~GlobalArrayOfPinML()
{
}

GlobalArrayOfPinML &GlobalArrayOfPinML::operator = (const GlobalArrayOfPinML &ot)
{
    Var = ot.Var;
    return *this;
}

ArrayOfPinML &GlobalArrayOfPinML::Value()
{
    return (ArrayOfPinML &)Var;
}

const ArrayOfPinML &GlobalArrayOfPinML::Value() const
{
    return (const ArrayOfPinML &)Var;
}

GlobalArrayOfPinML::operator ArrayOfPinML &()
{
    return (ArrayOfPinML &)Var;
}

GlobalArrayOfPinML::operator const ArrayOfPinML &() const
{
    return (const ArrayOfPinML &)Var;
}

