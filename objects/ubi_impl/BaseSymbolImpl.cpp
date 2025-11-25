#include "symtab.hxx"
#include "BaseSymbolImpl.h"

using namespace LTXC::UBI;
using namespace std;

UBIBaseSymbolImpl::UBIBaseSymbolImpl(BaseSymbol *ptr) : m_ptr(ptr)
{
}

UBIBaseSymbolImpl::~UBIBaseSymbolImpl()
{
}

//
// invoke BaseSymbol::Destruct()
void UBIBaseSymbolImpl::Destruct()
{
    SharedMemory::lock shmLock;
    if (m_ptr) m_ptr->Destruct();
}

//
// call GetType on the BaseSymbol
int32_t UBIBaseSymbolImpl::GetType()
{
    return m_ptr ? m_ptr->GetType() : -1;
}

//
// call GetName on the BaseSymbol
std::string UBIBaseSymbolImpl::GetName()
{
    return m_ptr ? (m_ptr->GetName() ?: "") : "";
}

std::string UBIBaseSymbolImpl::GetComment()
{
    return m_ptr ? (m_ptr->GetComment() ?: "") : "";
}

void UBIBaseSymbolImpl::SetComment(std::string &&Comment)
{
    if (m_ptr) m_ptr->PutComment(Comment.c_str());
}

//
// call Rename on the BaseSymbol
void UBIBaseSymbolImpl::Rename(std::string &&Name)
{
    SharedMemory::lock shmLock;
    if (m_ptr) m_ptr->Rename(Name.c_str());
}

//
// for derived obects to get the BaseSymbol ptr
BaseSymbol* UBIBaseSymbolImpl::getPtr()
{
    return m_ptr;
}

void UBIBaseSymbolImpl::getBaseData(BaseDataType& baseData) const
{ 
    getBaseData(m_ptr, baseData);
}

void UBIBaseSymbolImpl::getBaseData(const BaseSymbol *ptr, BaseDataType& baseData)
{
    baseData.Name = ptr ? (ptr->GetName() ?: "") : "";
    baseData.Comment = ptr ? (ptr->GetComment() ?: "") : "";
    baseData.DisplayName = ptr ? (ptr->GetDisplayName() ?: "") : "";
    if (baseData.DisplayName.empty())
        baseData.DisplayName = baseData.Name;
    baseData.TransactionId = ptr ? (ptr->GetTransactionId() ?: 0) : 0;
}



