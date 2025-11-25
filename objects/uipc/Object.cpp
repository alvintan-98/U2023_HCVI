#include "Object.h"
#include "ObjectBase.h"
#include "UTL_OA_Axis.h"
#include "UTL_OA_Margin.h"
#include "UTL_OA_Shmoo.h"
#include "utl_ObjHdr.h"
#include "symtab.hxx"
   
namespace LTXC
{
    namespace ObjectAccess
    {
        extern LTXC::ObjectAccess::ObjectType ConvertType(ev_type type);

        ObjectServantImpl::ObjectServantImpl(BaseSymbol * ptr) : ObjectPointer(ptr)
        {

        }

        void ObjectServantImpl::Delete()
        {
            ShmSemaphore sem;
            if (!valid())
                return;
            deleteObject();
        }
        LTXC::ObjectAccess::ObjectType ObjectServantImpl::GetType()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * sym = getBaseSymbol();

            return ConvertType(sym->GetType());
        }
        std::string ObjectServantImpl::GetName()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            if (!getBaseSymbolOnly())
            {
                auto const & obj = get();
                return obj.GetName().operator const char *();
            }
            else
            {
                auto * sym = getBaseSymbol();
                return sym->GetName();
            }
        }
        void ObjectServantImpl::Rename(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);
            
            auto * sym = getBaseSymbol();
            sym->Rename(name.c_str());
        }
        
        ObjectData ObjectServantImpl::Clone(std::string const &)
        {
            throw std::runtime_error("Can not clone this object type");
        }
    }
}
