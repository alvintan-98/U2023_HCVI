#include "BaseObject.h"
#include "symtab.hxx"

#include "IsDisplayAccessAllowed.h"

namespace stgcore { namespace PrivacyWrappers {

    template class BasePointerHolder<::BaseSymbol>;

    bool BaseObject::IsDisplayAccessAllowed() const
    {
        return stgcore::PrivacyWrappers::IsDisplayAccessAllowed(basePtr);
    }

    void BaseObject::Destruct(boolean overlay)
    {
        return basePtr->::BaseStatusObj::Destruct(overlay);
    }

    BaseStatusObj* BaseObject::GetAncestor(int which) const
    {
        return basePtr->::BaseStatusObj::GetAncestor(which);
    }

    int BaseObject::NumAncestors() const
    {
        return basePtr->::BaseStatusObj::NumAncestors();
    }

    boolean BaseObject::AmIRegistered(long window_id)
    {
        return basePtr->::BaseSymbol::AmIRegistered(window_id);
    }

    const char* BaseObject::GetAioLoadFromFile() const
    {
        return basePtr->::BaseSymbol::GetAioLoadFromFile();
    }

    const char* BaseObject::GetAioPathEvc() const
    {
        return basePtr->::BaseSymbol::GetAioPathEvc();
    }

    const char* BaseObject::GetAioPathName() const
    {
        return basePtr->::BaseSymbol::GetAioPathName();
    }

    boolean BaseObject::GetCacheSaveFlag() const
    {
        return basePtr->::BaseSymbol::GetCacheSaveFlag();
    }

    const char* BaseObject::GetComment() const
    {
        return basePtr->::BaseSymbol::GetComment();
    }

    stgcore::Privacy BaseObject::GetDerivedPrivacy() const
    {
        return basePtr->::BaseSymbol::GetDerivedPrivacy();
    }

    std::vector<const char*> BaseObject::GetDerivedPrivacyTrail() const
    {
        return basePtr->::BaseSymbol::GetDerivedPrivacyTrail();
    }

    const char* BaseObject::GetDisplayName() const
    {
        return basePtr->::BaseSymbol::GetDisplayName();
    }

    BaseSymbol* BaseObject::GetExternalRef() const
    {
        return basePtr->::BaseSymbol::GetExternalRef();
    }

    const char* BaseObject::GetFullName() const
    {
        return basePtr->::BaseSymbol::GetFullName();
    }

    const char* BaseObject::GetIconName()
    {
        return basePtr->::BaseSymbol::GetIconName();
    }

    const char* BaseObject::GetName() const
    {
        return basePtr->::BaseSymbol::GetName();
    }

    BaseSymbol* BaseObject::GetNextEvaObject() const
    {
        return basePtr->::BaseSymbol::GetNextEvaObject();
    }

    stgcore::Privacy BaseObject::GetUserPrivacy() const
    {
        return basePtr->::BaseSymbol::GetUserPrivacy();
    }

    bool BaseObject::IsReadOnly() const
    {
        return basePtr->::BaseSymbol::IsReadOnly();
    }

    void BaseObject::PutComment(const char* comment)
    {
        return basePtr->::BaseSymbol::PutComment(comment);
    }

    void BaseObject::Register(long window)
    {
        return basePtr->::BaseSymbol::Register(window);
    }

    boolean BaseObject::Rename(const char* n, const char* special_chars)
    {
        return basePtr->::BaseSymbol::Rename(n, special_chars);
    }

    const char* BaseObject::ResolveAIOFilePath(boolean read_mode)
    {
        return basePtr->::BaseSymbol::ResolveAIOFilePath(read_mode);
    }

    void BaseObject::SetUserPrivacy(stgcore::Privacy privacy)
    {
        return basePtr->::BaseSymbol::SetUserPrivacy(privacy);
    }

    void BaseObject::UnRegister(long window)
    {
        return basePtr->::BaseSymbol::UnRegister(window);
    }

    ev_type BaseObject::GetType() const
    {
        return basePtr->::BaseTypedObject::GetType();
    }

}}
