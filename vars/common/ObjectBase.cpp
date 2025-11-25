// ****************************** Unison ***************************************
// ObjectBase.cpp
// Unison object base class and site class implementation.
// ****************************** Unison ***************************************


#include <VarInternals.h>
#include <utl_Expression.h>
#include <utl_LimitStruct.h>
#include <utl_SerMap.h>
#include <BasicVarInterface.h>

#include "SiteSupport.h"

using namespace UTL;
using namespace std;

std::recursive_mutex & utlSvMutex()
{
    static std::recursive_mutex * instance = new std::recursive_mutex;
    return *instance;
}

utl_Expression * utl_Expression::_instance = NULL;

const char *GetObjectTypeName(OBJECT_TYPE type);

const StringS utl_BasicObj::
GetText() const
{
    StringS ret(GetObjectTypeName(GetType()));
    return ret;
}

static std::vector<utl_BasicObj *> *utl_BasicObjArr = NULL;
static std::map<std::string, int> *utl_BasicObjLU = NULL;

void utl_BasicObj::
UpdateObjLookup(const char *name, utl_BasicObj *ptr)
{
    if (utl_BasicObjArr == NULL) {
	utl_BasicObjArr = new std::vector<utl_BasicObj *>();
	utl_BasicObjLU = new std::map<std::string, int>();
    }
    if ((name != NULL) && (name[0] != '\0')) {
        std::map<std::string, int>::iterator it1 = utl_BasicObjLU -> find(name);
        if (it1 != utl_BasicObjLU -> end()) {
            int loc = it1 -> second; 
            if (loc >= utl_BasicObjArr -> size())
                utl_BasicObjArr -> resize(loc + 1);
            (*utl_BasicObjArr)[loc] = ptr;
        }
        else {
            int loc = utl_BasicObjArr -> size();
            utl_BasicObjArr -> push_back(ptr);
            (*utl_BasicObjLU)[name] = loc;
        }
    }
}

utl_BasicObj *utl_BasicObj::
FindObj(const char *name)
{
    if (utl_BasicObjArr == NULL) {
	utl_BasicObjArr = new std::vector<utl_BasicObj *>();
	utl_BasicObjLU = new std::map<std::string, int>();
    }
    if ((name != NULL) && (name[0] != '\0')) {
        std::map<std::string, int>::iterator it1 = utl_BasicObjLU -> find(name);
        if (it1 != utl_BasicObjLU -> end()) {
            int loc = it1 -> second; 
            if ((loc >= 0) && (loc < utl_BasicObjArr -> size()))
                return (*utl_BasicObjArr)[loc];
        }
    }
    return NULL;
}

void utl_BasicObj::
Print() const
{
    cout << GetObjectTypeName(GetType());
}

std::string utl_SiteEnumToString(SITE site)
{
    if (site > NO_SITES && site < MAX_SUPPORTED_SITES)
    {
        std::stringstream strm;
        strm << "SITE_" << site;
        return strm.str();
    }
    return "";
}

static inline bool checkForVMBasedObject(utl_ObjHdr &hd,
                                         const char *name,
                                         bool flag_error = true)
{
    if ((hd.EO.PtrIndex == 0) && (name != NULL) && (name[0] != '\0')) {				// check for non shared memory named objects
       utl_BasicObj *ptr = utl_BasicObj::FindObj(name);
       if (ptr != NULL) {
          if ((hd.LO.Type != OBJ_NO_TYPE) && (ptr -> GetType() != hd.LO.Type)) {
             if (flag_error == true)
                utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Invalid Object type");
             return false;
          }
          hd.LO.Ptr = ptr;
          hd.LO.IsLocal = true;
          hd.LO.Type = ptr -> GetType();
          ptr -> IncRefs();
          return true;
       }
       else if ((flag_error) && IsObjectAccessInitDone()) { 				// use the Get processing now that we have discounted a local object lookup
          if (utl_ObjectAccessor::instance().ObjectHasTypeConflict(name, hd.EO.Type))
             utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Invalid Object type");
          else
             utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Object not found");
          return false;
       }
    }
    return false;
}

static inline void updateNonBaseSymbolHandle(hdr_handle   &HD,
                                             const char   *name,
                                             const Object &obj)
{
    // obj.GetType() gets an error if init is not done
    if (!utl_ObjectAccessor::instance().InitDone())
        return;

    // update handle for non BaseSymbol object
    if (obj.GetType() == OBJ_LIMIT_STRUCT)
        HD = utl_LimitStruct::GetHandle(name);
    else if (obj.GetType() == OBJ_SERMAP)
        HD = utl_SerMap::GetHandle(name);
}

// ***************************************************************************** 
// Object class
namespace UTL
{
// *****************************************************************************
// *****************************************************************************

Object::
Object(OBJECT_TYPE type) : HD(utl_ObjHdr::BasicLO(type)) {}

Object::
Object(const StringS &name, OBJECT_TYPE type) : HD(utl_ObjHdr::BasicGetEO(type))
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    utl_ObjectAccessor::instance().SetupFindHandle(hd,name);		// the test for valid object is in checkForVMBasedObject
    if (checkForVMBasedObject(hd, name, true) == false)
       updateNonBaseSymbolHandle(HD, name, *this);
}

Object::
Object(const char * name) : HD(utl_ObjHdr::BasicGetEO())
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    utl_ObjectAccessor::instance().SetupFindHandle(hd,name);		// the test for valid object is in checkForVMBasedObject
    if (checkForVMBasedObject(hd, name, true) == false)
       updateNonBaseSymbolHandle(HD, name, *this);
}

Object::
Object(const char * name, OBJECT_TYPE type) : HD(utl_ObjHdr::BasicGetEO(type))
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    utl_ObjectAccessor::instance().SetupFindHandle(hd,name);		// the test for valid object is in checkForVMBasedObject
    if (checkForVMBasedObject(hd, name, true) == false)
       updateNonBaseSymbolHandle(HD, name, *this);
}

Object::
Object(const MagicVar &ot) : HD(utl_ObjHdr::BasicLO())
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Object *)&ot) -> HD);
    hd.EO.MType = ohd.EO.MType;
    hd.EO.PtrIndex = ohd.EO.PtrIndex;
}

Object::
Object(const Object &ot) : HD(utl_ObjHdr::BasicLO())
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(ot.HD);

    if (ohd.EO.Type == OBJ_EXPR)
    {
        HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );
        hd.EO.TypeUL = true;
        utl_Expression::SetupExpression(hd, ohd);
    }
    else
    {
        HD = ot.HD;
        hd.EO.IsBasic = true;
        hd.EO.TypeUL = true;
        if ((hd.LO.IsLocal) && (hd.LO.Ptr != NULL))
            hd.LO.Ptr -> IncRefs();
    
        utl_ObjectAccessor::instance().CheckHandle_Constructor(*this,ot);
    }
}

Object::
~Object()
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    Clear();
    hd.EO.Guard = 0;
}

void Object::
Clear()
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    // Expression uses special code as Expr's are not BaseSymbols
    if (hd.LO.Type == OBJ_EXPR)
    {
        if (hd.EO.IsTemp && hd.EO.PtrIndex)
        {
            try
            {
                // Return the Expr* to the free expression list or reduce the ref count if there are other references
                utl_Expression::FreeLocalExpr(hd.EO.PtrIndex);
                hd.EO.PtrIndex = 0;
            }
            catch(std::exception & except)
            {
                UTL_ErrorTrace trace( "Expression::~Expression()" );
                UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                                 "Invalid Object.",
                                 NULL, __FILE__, __LINE__ );
            }
        }
        hd.EO.PtrIndex = 0;
    }
    else 
    {
        if ((hd.LO.Ptr != NULL) && (hd.LO.IsLocal))
        {
            if (hd.LO.Ptr -> DecRefs())
                hd.LO.Ptr -> Reclaim();         // put variable back on free list
        }
        if( hd.EO.IsCreate )
        {
           utl_ObjectAccessor::instance().RemoveObject( hd );
        }
    
        hd.LO.Ptr = NULL;
    }
}

Object &Object::
operator = (const Object &ot)
{
    if (this == &ot)
        return *this;

    // this should only be called when someone does an equal on the Object
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    // If we're not a valid HD, do setup
    if (!hd.IsValid())
        HD = utl_ObjHdr::BasicGetEO();

    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(ot.HD);

    const bool IsBasic = hd.EO.IsBasic;               // save present settings
    const bool TypeUL = hd.EO.TypeUL;

    if (hd.LO.IsLocal && hd.LO.Ptr != NULL)
        Clear();

    // Clear the pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    if (!ot.Valid())
        return *this;

    if (!TypeUL && hd.EO.Type != ohd.EO.Type && (!ohd.EO.IsFind || ohd.EO.Type != OBJ_NO_TYPE))
    {
        utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Object type mismatch");
    }
    else if (ohd.LO.IsLocal == false)
    {
        HD = ot.HD;
        hd.EO.IsBasic   = IsBasic;            // restore settings
        hd.EO.TypeUL    = TypeUL;

        utl_ObjectAccessor::instance().CheckHandle_Assignment(*this,ot);
    }
    else if (ohd.LO.Type == OBJ_EXPR)
    {
        HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );
        try
        {
            utl_Expression::AssignExpression(hd,ohd);
        }
        catch(std::exception & except)
        {
            hd.EO.PtrIndex = 0;
    
            UTL_ErrorTrace trace( "Expression::operator=( const Expression & )()" );
            UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                             "Invalid Object.",
                             NULL, __FILE__, __LINE__ );
        }
        hd.EO.IsBasic = IsBasic;
        hd.EO.TypeUL = TypeUL;
    }
    else if (ohd.LO.Ptr != NULL)
    {
        HD = ot.HD;
        hd.EO.IsBasic = IsBasic;
        hd.EO.TypeUL = TypeUL;
        hd.LO.Ptr -> IncRefs();
    }
    else
    {
        HD = ot.HD;
        hd.EO.IsBasic = IsBasic;
        hd.EO.TypeUL = TypeUL;
    }

    return *this;
}

Object &Object::
operator = (const StringS &name)
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    // If we're not a valid HD, do setup
    if (!hd.IsValid())
        HD = utl_ObjHdr::BasicGetEO();

    if (hd.LO.IsLocal && hd.LO.Ptr != NULL)
        Clear();

    hd.EO.IsLocal = false;
    hd.EO.IsFind = false;

    const char *st = name;
    if (st != NULL && st[0] != '\0')
    {
        utl_ObjectAccessor::instance().SetupFindHandle(hd,st);		// the test for valid object is in checkForVMBasedObject
        if (utl_ObjectAccessor::instance().CheckHandle_Assignment(*this))
            updateNonBaseSymbolHandle(HD, st, *this);
        else
            checkForVMBasedObject(hd, st, true);
    }
    else
    {
        hd.EO.Type = OBJ_NO_TYPE;
        hd.EO.PtrIndex = 0;
    }
    return *this;
}

Object &Object::
operator = (const char * st)
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    // If we're not a valid HD, do setup
    if (!hd.IsValid())
        HD = utl_ObjHdr::BasicGetEO();

    if (hd.LO.IsLocal && hd.LO.Ptr != NULL)
        Clear();

    hd.EO.IsLocal = false;
    hd.EO.IsFind = false;

    if (st != NULL && st[0] != '\0')
    {
        if (hd.EO.TypeUL == true)
            hd.EO.Type = OBJ_NO_TYPE;

        utl_ObjectAccessor::instance().SetupFindHandle(hd,st);		// the test for valid object is in checkForVMBasedObject
        if (utl_ObjectAccessor::instance().CheckHandle_Assignment(*this))
            updateNonBaseSymbolHandle(HD, st, *this);
        else
            checkForVMBasedObject(hd, st, true);
    }
    else
    {
        hd.EO.Type = OBJ_NO_TYPE;
        hd.EO.PtrIndex = 0;
    }
    return *this;
}

Object &Object::
operator = (const MagicVar &ot)
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);

    if (hd.LO.IsLocal && hd.LO.Ptr != NULL)
        Clear();

    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Object *)&ot) -> HD);

    hd.EO.MType = ohd.EO.MType;
    hd.EO.PtrIndex = ohd.EO.PtrIndex;


    return *this;
}

bool Object::
operator == (const Object & ot) const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(ot.HD);
    utl_ObjectAccessor::instance().CheckHandle_Method(*this);
    utl_ObjectAccessor::instance().CheckHandle_Method(ot);
    return(((ohd.EO.IsLocal == hd.EO.IsLocal) &&
           ((ohd.LO.Ptr == hd.LO.Ptr) ||
            (ohd.EO.PtrIndex == hd.EO.PtrIndex))) || 
            (hd.LO.IsLocal && (hd.LO.Ptr != NULL) && (ohd.LO.Ptr != NULL) && (hd.LO.Ptr -> VMEqual(*ohd.LO.Ptr))));
}

bool Object::
operator == (const MagicVar & ot) const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Object *)&ot) -> HD);
    utl_ObjectAccessor::instance().CheckHandle_Method(*this);
    return ((hd.EO.PtrIndex == 0) && (hd.EO.MType == ohd.EO.MType));
}

bool Object::
operator != (const Object & ot) const
{
    return !operator==(ot);
}

bool Object::
operator != (const MagicVar & ot) const
{
    return !operator==(ot);
}

OBJECT_TYPE Object::
GetType () const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    utl_ObjectAccessor::instance().CheckHandle_Method(*this);
    if (!hd.EO.IsLocal && hd.EO.PtrIndex > 0)
    {
        if (hd.EO.IsFind)
            return utl_ObjectAccessor::instance().FindType(hd.EO.PtrIndex);
        else
            return utl_ObjectAccessor::instance().GetType(hd.EO.PtrIndex);
    }
    return hd.LO.Type;
}

bool Object::
Valid() const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    return(hd.IsValid() == true && hd.EO.PtrIndex > 0 && (
                                 (hd.LO.Type == OBJ_EXPR && utl_Expression::IsValid(hd)) ||
                                 (hd.LO.IsLocal == true  && hd.LO.Type != OBJ_EXPR && hd.LO.Ptr -> GetNumRefs() && hd.LO.Ptr->Valid()) ||
                                 (hd.LO.IsLocal == false && utl_ObjectAccessor::instance().CheckHandle_Method(*this, false) == true)
                                 )
          ) ? true : false;
}

const StringS Object::
GetName() const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    StringS ret;

    if (hd.LO.Type == OBJ_EXPR && Valid())
    {
        const Expr * expr = utl_Expression::GetExprPtr(hd);
        if (expr)
            ret = expr->GetName();
    }
    else if (hd.EO.IsLocal == false)
    {
        if (hd.EO.PtrIndex > 0)
        {
            if (utl_ObjectAccessor::instance().CheckHandle_Method(*this) == false)
            {
                ret = "";
            }
            else
                ret = utl_ObjectAccessor::instance().GetName(hd.EO.PtrIndex);
        }
        else
            ret = "UTL_VOID";
    }
    else if (hd.LO.Ptr == 0)
    {
        ret = "UTL_VOID";
    }
    else if (hd.LO.Ptr->BaseSymbolDefined()) {
        BaseSymbol *obj = hd.LO.Ptr->GetBaseSymbol(false);
        if (obj)
            ret = obj->GetName();
    }
    else if ((hd.LO.IsLocal) && (hd.LO.Ptr != NULL))
    {
       ret = hd.LO.Ptr -> GetVMName();
    }
    return ret;
}

void Object::
Print() const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);

    if (hd.LO.Type == OBJ_EXPR && Valid())
    {
        const Expr * expr = utl_Expression::GetExprPtr(hd);
        if (expr)
        {
            cout << expr->GetValue(NATURAL_FORMAT);
        }
    }
    else if ((hd.LO.IsLocal) && (hd.LO.Ptr != NULL))
        hd.LO.Ptr -> Print();
    else if (utl_ObjectAccessor::instance().CheckHandle_Method(*this) == true)
    {
        cout << GetName();
    }
    else
        cout << "UTL_VOID";
}

static char DBStrs[8][8192];
static int DBI = 0;

static char *GetDBStr()
{
    DBI++;
    return DBStrs[(DBI - 1) & 7];
}

const char *Object::
SvGuiToolTip() const
{
    char *str = GetDBStr();
    StringS temp = "UTL_VOID";

    if ( Valid() ) // 123340
      {
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    if ((hd.LO.IsLocal) && (hd.LO.Ptr != NULL))
        temp = GetName();
    else if (hd.EO.IsLocal == false)
    {
        if (hd.EO.PtrIndex > 0)
        {
            if (utl_ObjectAccessor::instance().CheckHandle_Method(*this) == false)
            {
                BaseSymbol * sym = utl_ObjectAccessor::instance().GetSymbol(hd.EO.PtrIndex);
                if (sym != NULL)
                {
                    ev_type type = sym->GetType();
                    temp = "OA ";
                    temp += ev_GetTypeStr(type);
                }
            }
            else
                temp = utl_ObjectAccessor::instance().GetName(hd.EO.PtrIndex);
        }
    }

    strcpy(str, (const char *)temp);
      }
    else
      {
      	strcpy(str, (const char *)"Not in scope"); // 125069
      }
    return str;
}

void Object::
LockType()
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    if (hd.EO.IsBasic)
    {
        utl_ObjectAccessor::instance().CheckHandle_Method(*this);
        hd.EO.TypeUL = false;
    }
    // If the object is IsFind should we throw?
    else
        utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Invalid Object");
}

bool Object::
UnlockType()
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    if (hd.EO.IsBasic)
    {
        utl_ObjectAccessor::instance().CheckHandle_Method(*this);
        hd.EO.TypeUL = true;
        return true;
    }
    else
        return false;
}

bool Object::
GetTypeLock() const
{
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    utl_ObjectAccessor::instance().CheckHandle_Method(*this);
    return hd.EO.TypeUL == false;
}

Object Object::
Find(const StringS &name)
{
    return Find(( const char* )name );
}

Object Object::
Find(const char *name)
{
    Object ret(OBJ_NO_TYPE,0);
    ret.HD = utl_ObjHdr::BasicFindEO();

    if (name != NULL && name[0] != '\0')
    {
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(ret.HD);
        utl_ObjectAccessor::instance().SetupFindHandle(hd,name);
    }

    return ret;
}

Object Object::
Find(const StringS &name, OBJECT_TYPE type)
{
    return Find(( const char* )name, type );
}

Object Object::
Find(const char *name, OBJECT_TYPE type)
{
    Object ret(OBJ_NO_TYPE,0);
    ret.HD = utl_ObjHdr::BasicFindEO(type);

    if (name != NULL && name[0] != '\0')
    {
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(ret.HD);
        utl_ObjectAccessor::instance().SetupFindHandle(hd,name);
        if (utl_ObjectAccessor::instance().InitDone() == true && utl_ObjectAccessor::instance().CheckHandle_Method(ret) == false)
        {
            hd.EO.PtrIndex = 0;
            hd.EO.Type = OBJ_NO_TYPE;
        }
    }
    return ret;
}

//------------------------------------------------------------------------------
Object Object::Create( OBJECT_TYPE the_type )
{
   return Create( NULL, the_type );
}

//------------------------------------------------------------------------------
Object Object::Create( const StringS& the_name, OBJECT_TYPE the_type )
{
   return Create(( const char* )the_name, the_type );
}

//------------------------------------------------------------------------------
Object Object::Create( const char* the_name, OBJECT_TYPE the_type )
{
   switch (the_type) {
      case OBJ_AXIS:
      case OBJ_BITMAP:
      case OBJ_EXPR:
      case OBJ_LIMIT_TABLE:
      case OBJ_LOG:
      case OBJ_OPVAR:
      case OBJ_SEARCH:
      case OBJ_SHMOO:
      case OBJ_MARGIN:
         break;

      default: {
         char buf[100];
         sprintf(buf, "Creating '%s' Object is not supported.", GetObjectTypeName(the_type));
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, buf, NULL, __FILE__, __LINE__);
         break;
      }
   }

   Object ret( OBJ_NO_TYPE, 0 );
   if (CreateVMObject(the_name, the_type, ret) == false) {
      ret.HD = utl_ObjHdr::BasicFindEO( the_type );

      utl_ObjHdr& hd = utl_ObjHdr::GetHdr(ret.HD);
      utl_ObjectAccessor::instance().SetupCreateHandle( hd, the_name );
   }

   return ret;
}

//------------------------------------------------------------------------------
void Object::Delete( Object& the_object )
{
   utl_ObjHdr &hd = utl_ObjHdr::GetHdr( the_object.HD );
   if( !hd.LO.IsLocal && ( hd.EO.PtrIndex > 0 ) && hd.EO.IsCreate )
   {
      utl_ObjectAccessor::instance().RemoveObject( hd, false );
      hd.EO.PtrIndex = 0;
   }
}

//------------------------------------------------------------------------------
Object FindObject(const StringS & name)
{
    return Object::Find((const char*)name);
}

Object FindObject(const char * name)
{
    return Object::Find(name);
}

Object FindObject(const StringS & name, OBJECT_TYPE type)
{
    return Object::Find((const char*)name,type);
}

Object FindObject(const char * name, OBJECT_TYPE type)
{
    return Object::Find(name,type);
}

Object GetObject(const StringS & name)
{
    return Object((const char*)name);
}

Object GetObject(const char * name)
{
    return Object(name);
}

Object GetObject(const StringS & name, OBJECT_TYPE type)
{
    return Object((const char*)name,type);
}


Object GetObject(const char * name, OBJECT_TYPE type)
{
    return Object(name,type);
}

Object CreateObject( OBJECT_TYPE the_type )
{
   return Object::Create( NULL, the_type );
}

Object CreateObject( const StringS& the_name, OBJECT_TYPE the_type )
{
   return Object::Create(( const char* )the_name, the_type );
}

Object CreateObject( const char* the_name, OBJECT_TYPE the_type )
{
   return Object::Create( the_name, the_type );
}

void DeleteObject( Object& the_object )
{
   return Object::Delete( the_object );
}

ostream &operator << (ostream & st, const Object & ot)
{
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( ot.HD );
    if (!ot.Valid())
        st << "UTL_VOID";
    else if (hd.LO.IsObj)
    {
        switch ( hd.LO.Type )
        {
        case OBJ_SITES:
            {
                const Sites & obj = reinterpret_cast<const Sites&>(ot);
                st << obj;
            }
            break;
        case OBJ_EXPR:
            {
                const Expr * expr = utl_Expression::GetExprPtr(hd);
                if ( expr )
                    st << expr->GetValue(NATURAL_FORMAT);
            }
            break;
        case OBJ_LIMIT_STRUCT:
            {
                const utl_LimitStruct * ptr = dynamic_cast<const utl_LimitStruct*>(hd.LO.Ptr);
                if (ptr)
                {
                    st << "Test Number: " << ptr->GetTestNumber() << ",\n"
                       << "Dlog Text: " << ptr->GetDlogText() << ",\n"
                       << "Low Limit: " << ptr->GetLowLimit() << ",\n"
                       << "High Limit: " << ptr->GetHighLimit() << ",\n"
                       << "Fail Bin: ";

                    UTL::Object bin = ptr->GetFailBin();
                    if (bin.Valid() && bin.GetType() == OBJ_BIN)
                    {
                        const utl_StdHdr & bhd = reinterpret_cast<const utl_StdHdr&>(bin);
                        hdr_index_type it = bhd.EO.PtrIndex;
                        if (it > 0)
                            st << utl_ObjectAccessor::instance().GetName(it);
                        else
                            st << "UTL_VOID";
                    }
                    else
                        st << "UTL_VOID";
                }
            }
            break;
        default:
            {
                st << GetObjectTypeName(ot.GetType());
                if (!hd.LO.IsLocal)
                {
                    hdr_index_type it = hd.EO.PtrIndex;
                    if (it > 0)
                        st << "(" << utl_ObjectAccessor::instance().GetName(it) << ")";

                    // Example to get the BaseSymbol pointer:
                    // FindSymbol does not error if it is not found, but can return NULL
                    // GetSymbol would UTL_ReportError if the symbol stored on the object isn't valid due to lazy lookup from a global
                    // const BaseSymbol * ptr = utl_ObjectAccessor::instance().FindSymbol(it);
                }
                // Example else to get the utl_BasicObj pointer:
                /*else
                {
                    const utl_BasicObj * ptr = hd.LO.Ptr;
                }*/
            }
        }
    }
    return st;
}


const StringS Object::GetText() const
{
    std::stringstream strm;
    strm << *this;
    return StringS(strm.str().c_str());
}

}
// ***************************************************************************** 
// utl_Sites class

utl_Sites::
~utl_Sites()
{
}

const StringS utl_Sites::
GetText() const
{
    StringS ret("Sites");
    return ret;
}

void utl_Sites::
Print() const
{
}

void utl_Sites::
ProcessGlobals(bool force)
{
    using namespace UTL::SV::Sites::Internal;
    if (Global == UTL_GLOBAL_ACTIVE_NUM)
    {
        // active sites
	const utl_Sites *Mask = (EnabledSites != NULL) ? EnabledSites : (SelectedSites != NULL) ? SelectedSites : LoadedSites;

        // skip subset checking if force is true
        if (!force && Mask != NULL)
        {   
            // make sure Active is a subset of enabled
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] &= Mask -> SiteArr[ii];
            if ((MaxSite > NO_SITES) && (SiteActive((SITE)MaxSite) == false))
            {
		int start = MaxSite - 2;
                MaxSite = NO_SITES;
                for (int ii = start; ii >= 0; ii--)
                {
                    if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        MaxSite = ii + 1;
                        break;
                    }
                }
            }
        }

        UTL_SiteInfo::NumActiveSites = 0;
        for (int site = SITE_1; site <= MaxSite; site++)
            if (SiteActive((SITE)site))
                UTL_SiteInfo::ActiveArr[UTL_SiteInfo::NumActiveSites++] = (SITE)site;
    }
    else if (Global == UTL_GLOBAL_ENABLED_NUM)
    {
        // enabled sites
	const utl_Sites *Mask = (SelectedSites != NULL) ? SelectedSites : LoadedSites;
        if (Mask != NULL)
        {   
            // make sure Enabled is a subset of selected
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] &= Mask -> SiteArr[ii];
            if ((MaxSite > NO_SITES) && (SiteActive((SITE)MaxSite) == false))
            {
		int start = MaxSite - 2;
                MaxSite = NO_SITES;
                for (int ii = start; ii >= 0; ii--)
                {
                    if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        MaxSite = ii + 1;
                        break;
                    }
                }
            }
        }
        UTL_SiteInfo::NumEnabledSites = 0;
        for (int site = SITE_1; site <= MaxSite; site++)
            if (SiteActive((SITE)site))
                UTL_SiteInfo::EnabledArr[UTL_SiteInfo::NumEnabledSites++] = (SITE)site;
    }
    else if (Global == UTL_GLOBAL_SELECTED_NUM)
    {
        // selected sites
        if (LoadedSites != NULL)
        {   
            // make sure Selected is a subset of loaded
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] &= LoadedSites -> SiteArr[ii];
            if ((MaxSite > NO_SITES) && (SiteActive((SITE)MaxSite) == false))
            {
		int start = MaxSite - 2;
                MaxSite = NO_SITES;
                for (int ii = start; ii >= 0; ii--)
                {
                    if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        MaxSite = ii + 1;
                        break;
                    }
                }
            }
        }
        UTL_SiteInfo::NumSelectedSites = 0;
        for (int site = SITE_1; site <= MaxSite; site++)
            if (SiteActive((SITE)site))
                UTL_SiteInfo::SelectedArr[UTL_SiteInfo::NumSelectedSites++] = (SITE)site;
    }
    else if (Global == UTL_GLOBAL_LOADED_NUM)
    {   
        // loaded sites
        bool Changed = false;
        int OldNumLoadedSites = UTL_SiteInfo::NumLoadedSites;
        int OrigMax = (UTL_SiteInfo::NumLoadedSites > 0) ? UTL_SiteInfo::LoadedArr[UTL_SiteInfo::NumLoadedSites - 1] : 0;
        UTL_SiteInfo::NumLoadedSites = 0;

        StaticSiteData::siteset_type sitesSet;
        sitesSet.reserve(MaxSite);

        for (int site = SITE_1; site <= MaxSite; site++)
            if (SiteActive((SITE)site))
            {
                if (!Changed && UTL_SiteInfo::LoadedArr[UTL_SiteInfo::NumLoadedSites] != (SITE)site)
                    Changed = true;
                UTL_SiteInfo::LoadedArr[UTL_SiteInfo::NumLoadedSites++] = (SITE)site;
                sitesSet.insert((SITE)site);
            }
        if (!Changed && UTL_SiteInfo::NumLoadedSites != OldNumLoadedSites)
            Changed = true;
        int NewMax = (UTL_SiteInfo::NumLoadedSites > 0) ? UTL_SiteInfo::LoadedArr[UTL_SiteInfo::NumLoadedSites - 1] : 0;
        if (SelectedSites != NULL)
            SelectedSites -> SetSite(*this);
        if (EnabledSites != NULL)
            EnabledSites -> SetSite(*this);
        if (ActiveSites != NULL)
            ActiveSites -> SetSite(*this);
        if (SuspendedSites != NULL)
            SuspendedSites -> SetSite(*this);

        if (EnabledSites)
            EnabledSites->CheckEqualToSites();
        if (ActiveSites)
            ActiveSites->CheckEqualToSites();
        if (LoadedSites)
            LoadedSites->CheckEqualToSites();
        if (SelectedSites)
            SelectedSites->CheckEqualToSites();

        if (Changed)
            utl_BasicVar::UpdateSites(OrigMax);

            StaticSiteData::SetLoadedSites(sitesSet);
    }
    else if (Global == UTL_GLOBAL_SUSPENDED_NUM)
    {
        // enabled sites
	const utl_Sites *Mask = (SelectedSites != NULL) ? SelectedSites : LoadedSites;
        if (Mask != NULL)
        {   
            // make sure Suspended is a subset of selected
            for (int ii = 0; ii < utlSiteNumWords; ii++)
                SiteArr[ii] &= Mask -> SiteArr[ii];
            if ((MaxSite > NO_SITES) && (SiteActive((SITE)MaxSite) == false))
            {
		int start = MaxSite - 2;
                MaxSite = NO_SITES;
                for (int ii = start; ii >= 0; ii--)
                {
                    if (SiteArr[ii >> 6] & ((int64_t)1 << (ii & 0x3F)))
                    {
                        MaxSite = ii + 1;
                        break;
                    }
                }
            }
        }
        NumSuspendedSites = 0;
        for (int site = SITE_1; site <= MaxSite; site++)
            if (SiteActive((SITE)site))
                SuspendedArr[NumSuspendedSites++] = (SITE)site;
    }
}

int utl_Sites::
GetNumSites() const
{
    if (Global > 0)
    {
        switch (Global)
        {
        case UTL_GLOBAL_ACTIVE_NUM:
            return UTL_SiteInfo::NumActiveSites;
        case UTL_GLOBAL_ENABLED_NUM:
            return UTL_SiteInfo::NumEnabledSites;
        case UTL_GLOBAL_SELECTED_NUM:
            return UTL_SiteInfo::NumSelectedSites;
        case UTL_GLOBAL_LOADED_NUM:
            return UTL_SiteInfo::NumLoadedSites;
        case UTL_GLOBAL_SUSPENDED_NUM:
            return NumSuspendedSites;
        }
        return 0;
    }
    else
    {
        int ret = 0;
        for (int ii = 0; ii < utlSiteNumWords; ++ii)
            if (SiteArr[ii] != 0)
                ret += utl_BitCountT(SiteArr[ii]).NumBitsSet();
        return ret;
    }
    return 0;
}

utl_Sites *utl_Sites::ActiveSites = NULL;
utl_Sites *utl_Sites::EnabledSites = NULL;
utl_Sites *utl_Sites::SelectedSites = NULL;
utl_Sites *utl_Sites::LoadedSites = NULL;
utl_Sites *utl_Sites::SuspendedSites = NULL;
int utl_Sites::NumSuspendedSites = 0;
SITE utl_Sites::SuspendedArr[MAX_SUPPORTED_SITES] = { NO_SITES};

int UTL_SiteInfo::NumActiveSites = 0;
SITE UTL_SiteInfo::ActiveArr[MAX_SUPPORTED_SITES] = { NO_SITES};
int UTL_SiteInfo::NumEnabledSites = 0;
SITE UTL_SiteInfo::EnabledArr[MAX_SUPPORTED_SITES] = { NO_SITES};
int UTL_SiteInfo::NumSelectedSites = 0;
SITE UTL_SiteInfo::SelectedArr[MAX_SUPPORTED_SITES] = { NO_SITES};
int UTL_SiteInfo::NumLoadedSites = 0;
SITE UTL_SiteInfo::LoadedArr[MAX_SUPPORTED_SITES] = { NO_SITES};

// ***************************************************************************** 
// Sites class

union utl_SiteHD
{
    struct
    {
        utl_SiteIterator *Ptr;
        int pad;
    } RD;
    hdr_handle WD;

    static utl_SiteIterator *GetPtr(hdr_handle &hd) { return((utl_SiteHD *)&hd) -> RD.Ptr;}
    static const utl_SiteIterator *GetPtr(const hdr_handle &hd) { return((const utl_SiteHD *)&hd) -> RD.Ptr;}
    static void SetPtr(hdr_handle &hd, utl_SiteIterator *ptr) { ((utl_SiteHD *)&hd) -> RD.Ptr = ptr;}
};

// Global variable:
// the magic numbers tell the utl_Sites class under the Sites class that they
// are the global instance so they can behave accordingly. Any change to LoadedSites
// should be reflected in ActiveSites. Any change to ActiveSites must be a subset
// or equal to LoadedSites. Any change to LoadedSites from user source should
// cause a fault (changes are made through utl_Sites class).


namespace UTL{ 
Sites LoadedSites = (SITE)UTL_LOADED_MAGIC_NUM;
Sites SelectedSites = (SITE)UTL_SELECTED_MAGIC_NUM;
Sites EnabledSites = (SITE)UTL_ENABLED_MAGIC_NUM;
Sites ActiveSites = (SITE)UTL_ACTIVE_MAGIC_NUM;
Sites SuspendedSites = (SITE)UTL_SUSPENDED_MAGIC_NUM;
} 

Sites::
Sites(SITE site) : Object(OBJ_SITES, 0)
{
    utl_Sites *ptr = utl_Sites::ObtainObj(site);
    HD = ptr -> GetHandle(OBJ_SITES);
}

Sites::
Sites(const Sites &ot) : Object(OBJ_SITES, 0)
{
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((optr != NULL) && optr -> IsReadOnly())
    {
        utl_Sites *ptr = utl_Sites::ObtainObj(NO_SITES);
        HD = ptr -> GetHandle(OBJ_SITES);
        (*ptr) = (*optr);
    }
    else
    {
        // the following is the behavior of the smart copy. When one valid
        // variable is assigned to another, the changing variable simply
        // becomes a reference to the other. But when one changes, they
        // are separated again. This is necessary to not incur performance
        // hits when passing variables by value.
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(ot.HD);
        HD = ot.HD;     // need all the attributes
        if (ohd.LO.Ptr != NULL)
            hd.LO.Ptr -> IncRefs();
    }
}

Sites::
~Sites()
{
}

Sites Sites::
operator + (SITE site) const
{
    Sites temp;
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        utl_Sites *ptr2 = (utl_Sites *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
        (*ptr2) = (*ptr);
        ptr2 -> AddSite(site);
    }
    return temp;
}

Sites Sites::
operator + (const Sites &ot) const
{
    Sites temp;
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        utl_Sites *ptr2 = (utl_Sites *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
        (*ptr2) = (*ptr);
        const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
        if (optr != NULL)
            ptr2 -> AddSite(*optr);
    }
    return temp;
}

Sites Sites::
operator - (SITE site) const
{
    Sites temp;
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        utl_Sites *ptr2 = (utl_Sites *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
        (*ptr2) = (*ptr);
        ptr2 -> RemoveSite(site);
    }
    return temp;
}

Sites Sites::
operator - (const Sites &ot) const
{
    Sites temp;
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        utl_Sites *ptr2 = (utl_Sites *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
        (*ptr2) = (*ptr);
        const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
        if (optr != NULL)
            ptr2 -> RemoveSite(*optr);
    }
    return temp;
}

Sites Sites::
operator | (const Sites &ot) const
{
    Sites temp;
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        utl_Sites *ptr2 = (utl_Sites *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
        (*ptr2) = (*ptr);
        const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
        if (optr != NULL)
            (*ptr2) |= (*optr);
    }
    return temp;
}

Sites Sites::
operator & (const Sites &ot) const
{
    Sites temp;
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        utl_Sites *ptr2 = (utl_Sites *)(utl_ObjHdr::GetHdr(temp.HD).LO.Ptr);
        (*ptr2) = (*ptr);
        const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
        if (optr != NULL)
            (*ptr2) &= (*optr);
    }
    return temp;
}

bool Sites::
operator == (SITE site) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return(*ptr) == site;
    return false;
}

bool Sites::
operator == (const Sites &ot) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
        return(*ptr) == (*optr);
    return (ptr == optr);
}

bool Sites::
operator != (SITE site) const
{
    return !operator==(site);
}

bool Sites::
operator != (const Sites &ot) const
{
    return !operator==(ot);
}

bool Sites::
operator < (SITE site) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return(*ptr) < site;
    return false;
}

bool Sites::
operator < (const Sites &ot) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
        return((*ptr) < (*optr));
    return false;
}

bool Sites::
operator <= (SITE site) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return(*ptr) <= site;
    return false;
}

bool Sites::
operator <= (const Sites &ot) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
        return((*ptr) <= (*optr));
    return false;
}

bool Sites::
operator > (SITE site) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return(*ptr) > site;
    return false;
}

bool Sites::
operator > (const Sites &ot) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
        return((*ptr) > (*optr));
    return false;
}

bool Sites::
operator >= (SITE site) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return(*ptr) >= site;
    return false;
}

bool Sites::
operator >= (const Sites &ot) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
        return((*ptr) >= (*optr));
    return false;
}

Sites &Sites::
operator = (SITE site)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        ptr -> SetSite(site);
    }
    return *this;
}

Sites &Sites::
operator = (const Sites &ot)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if (ptr != NULL)
    {
        if (ptr -> IsReadOnly()) // Active/Loaded/Selected/Enabled/Suppended are Global ReadOnly.
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (optr != NULL)
        {   
            // no smart copy of read only sites
            if (optr -> IsReadOnly())
            {
                (*ptr) = (*optr);
                return *this;
            }
        }
    }
    // the following is the behavior of the smart copy. When one valid
    // variable is assigned to another, the changing variable simply
    // becomes a reference to the other. But when one changes, they
    // are separated again. This is necessary to not incur performance
    // hits when passing variables by value.
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(ot.HD);
    if ((hd.LO.Ptr != NULL) && (ohd.LO.Ptr != NULL))
    {
        if (hd.LO.Ptr -> DecRefs())
            hd.LO.Ptr -> Reclaim();             // puts the variable on the class stack
        hd.LO.Ptr = ohd.LO.Ptr;
        hd.LO.Ptr -> IncRefs();
    }
    else if (ohd.LO.Ptr != NULL)
    {
        HD = ot.HD;                             // need all the attributes
        hd.LO.Ptr -> IncRefs();
    }
    return *this;
}

Sites &Sites::
operator += (SITE site)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        ptr -> AddSite(site);
    }
    return *this;
}

Sites &Sites::
operator += (const Sites &ot)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        ptr -> AddSite(*optr);
    }
    return *this;
}

Sites &Sites::
operator -= (SITE site)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        ptr -> RemoveSite(site);
    }
    return *this;
}

Sites &Sites::
operator -= (const Sites &ot)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        ptr -> RemoveSite(*optr);
    }
    return *this;
}

Sites &Sites::
operator |= (const Sites &ot)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        (*ptr) |= (*optr);
    }
    return *this;
}

Sites &Sites::
operator &= (const Sites &ot)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(ot.HD).LO.Ptr);
    if ((ptr != NULL) && (optr != NULL))
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return *this;
        }

        if (ptr -> GetNumRefs() > 1)
            HD = ptr -> SmartCopy(ptr);
        (*ptr) &= (*optr);
    }
    return *this;
}

int Sites::
DisableFailingSites(const BoolM &results)
{
    utl_Sites *ptr = (utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    int ret = 0;
    if (ptr != NULL)
    {
        if (ptr -> IsReadOnly())
        {
             utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Can not modify read-only Sites");
             return ret;
        }

        int nsites = 0;
        SITE arr[MAX_SUPPORTED_SITES];
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        int sn = 0;
        for (sn = 0; sn < nsites; sn++)		// don't remove in the loop, might be ActiveSites
            if (results[sites[sn]] == false)
                if (ptr -> SiteActive(sites[sn]))
                    arr[ret++] = sites[sn];
	if (ret > 0) {
            if (ptr -> GetNumRefs() > 1)
            	HD = ptr -> SmartCopy(ptr);
            for (sn = 0; sn < ret; sn++)
                ptr -> RemoveSite(arr[sn]);
	}
    }
    return ret;
}

static BoolM *SITES_BOOL = NULL;

const BoolM &Sites::
GetPassingSites() const
{
    if (SITES_BOOL == NULL)
	SITES_BOOL = new BoolM;
    *SITES_BOOL = false;
    int nsites = 0;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int sn = 0; sn < nsites; sn++)
	(*SITES_BOOL)[sites[sn]] = true;

    return *SITES_BOOL;
}

const Sites Sites::
GetExpressionSites()
{
    return ActiveSites;
}

SITE Sites::
GetLargestSite() const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return ptr -> GetMaxSite();
    return NO_SITES;
}

int Sites::
GetNumSites() const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
    {
        return ptr->GetNumSites();
    }
    return 0;
}

bool Sites::
IsSiteEnabled(SITE site) const
{
    const utl_Sites *ptr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ptr != NULL)
        return ptr -> SiteActive(site);
    return false;
}

SiteIter Sites::
Begin() const
{
    SiteIter temp(0);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    utl_SiteIterator *ptr = (optr != NULL) ? new utl_SiteIterator(*optr, false) : new utl_SiteIterator();
    utl_SiteHD::SetPtr(temp.HD, ptr);
    return temp;
}

SiteIter Sites::
RBegin() const
{
    SiteIter temp(0);
    const utl_Sites *optr = (const utl_Sites *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    utl_SiteIterator *ptr = (optr != NULL) ? new utl_SiteIterator(*optr, true) : new utl_SiteIterator();
    utl_SiteHD::SetPtr(temp.HD, ptr);
    return temp;
}

namespace UTL{ 
ostream &operator << (ostream & st, const Sites & ot)
{
    if (!ot.Valid())
        st << "UTL_VOID";
    else
    {
    SiteIter it = ot.Begin();
    if (it.End())
    {
        st << "NO_SITES";
    }
    else
    {
        st << it;
        ++it;
        for(;!it.End(); ++it)
        {
            st << "," << it;
        }
    }
    }
    return st;
}

Sites operator + (SITE lh, SITE rh)
{
    Sites ret(lh);
    ret += rh;
    return ret;
}

Sites operator + (SITE lh, const Sites & rh)
{
    return rh + lh;
}
} // namespace UTL 

// ***************************************************************************** 
// SiteIter class

SiteIter::
SiteIter() : HD(UTL_HDVOID)
{
    utl_SiteIterator *ptr = new utl_SiteIterator();
    utl_SiteHD::SetPtr(HD, ptr);
}

SiteIter::
SiteIter(const SiteIter &ot) : HD(UTL_HDVOID)
{
    const utl_SiteIterator *optr = utl_SiteHD::GetPtr(ot.HD);
    utl_SiteIterator *ptr = (optr != NULL) ? new utl_SiteIterator(*optr) : new utl_SiteIterator();
    utl_SiteHD::SetPtr(HD, ptr);
}

SiteIter::
~SiteIter()
{
    utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        delete ptr;
    HD = UTL_HDVOID;
}

SiteIter &SiteIter::
operator ++ ()
{
    utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        ++(*ptr);
    return *this;
}

SiteIter &SiteIter::
operator -- ()
{
    utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        --(*ptr);
    return *this;
}

static const SITE NO_SITE_VALUE = NO_SITES;
SiteIter::
operator const SITE * () const
{
    const utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        return(const SITE *)(*ptr);
    return &NO_SITE_VALUE;
}

SiteIter &SiteIter::
operator = (const SiteIter &ot)
{
    utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    const utl_SiteIterator *optr = utl_SiteHD::GetPtr(ot.HD);
    if ((ptr != NULL) && (optr != NULL))
        (*ptr) = (*optr);
    return *this;
}

void SiteIter::
Begin()
{
    utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        return ptr -> Begin();
}

void SiteIter::
RBegin()
{
    utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        return ptr -> RBegin();
}

bool SiteIter::
End() const
{
    const utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        return ptr -> End();
    return true;
}

bool SiteIter::
REnd() const
{
    return End();
}

SITE SiteIter::
GetValue() const
{
    const utl_SiteIterator *ptr = utl_SiteHD::GetPtr(HD);
    if (ptr != NULL)
        return *((const SITE*)(*ptr));
    return NO_SITE_VALUE;
}

namespace UTL{ 
ostream &operator << (ostream & st, const SiteIter & ot)
{
    st << utl_SiteEnumToString(ot.GetValue());
    return st;
}

const StringS SiteIter::GetText() const
{
    std::stringstream strm;
    strm << *this;
    return StringS(strm.str().c_str());
}

} // namespace UTL 

// ***************************************************************************** 
// UTL_SiteInfo class

bool UTL_SiteInfo::
ValidActiveSite(UTL::SITE site)
{
    return utl_Sites::ValidActiveSite(site);
}

bool UTL_SiteInfo::
ValidEnabledSite(UTL::SITE site)
{
    return utl_Sites::ValidEnabledSite(site);
}

bool UTL_SiteInfo::
ValidSelectedSite(UTL::SITE site)
{
    return utl_Sites::ValidSelectedSite(site);
}

bool UTL_SiteInfo::
ValidLoadedSite(UTL::SITE site)
{
    return utl_Sites::ValidLoadedSite(site);
}

