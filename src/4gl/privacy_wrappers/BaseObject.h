#pragma once
#include <type_traits>

#include "mtplib/ev_type.h"

#include "symtab.hxx"

namespace stgcore { namespace PrivacyWrappers {

    // Base type for common stuff like construction, assignment, comparison
    template <class T>
    class BasePointerHolder
    {
    public:
        BasePointerHolder()
            : basePtr()
        {
        }
        BasePointerHolder(const T* ptr)
            : basePtr(const_cast<T*>(ptr))
        {
        }
        BasePointerHolder(BasePointerHolder const& ot)
            : basePtr(ot.basePtr)
        {
        }
        ~BasePointerHolder() {}

        BasePointerHolder& operator=(T* ptr)
        {
            basePtr = ptr;
            return *this;
        }

        BasePointerHolder& operator=(const T* ptr)
        {
            basePtr = const_cast<T*>(ptr);
            return *this;
        }

        BasePointerHolder& operator=(BasePointerHolder const& ot)
        {
            basePtr = ot.basePtr;
            return *this;
        }

        bool operator==(const T* ptr) const
        {
            return basePtr == ptr;
        }
        bool operator!=(const T* ptr) const
        {
            return basePtr != ptr;
        }

        // Reverse comparison operators (ie. pointer type on the left)
        friend inline bool operator==(const T* ptr, BasePointerHolder<T> const& obj)
        {
            return obj == ptr;
        }
        friend inline bool operator!=(const T* ptr, BasePointerHolder<T> const& obj)
        {
            return obj != ptr;
        }

        explicit operator bool() const
        {
            return basePtr != nullptr;
        }

        T*       GetBasePointer() { return basePtr; }
        const T* GetBasePointer() const { return basePtr; }

    protected:
        T* basePtr;
    };

    // BaseSymbol version of this instantiated in BaseObject.cpp
    extern template class BasePointerHolder<::BaseSymbol>;


    // BaseSymbol base class for all the APIs called on BaseSymbol or other parent types (BaseSharedObject, etc)
    class BaseObject : public BasePointerHolder<::BaseSymbol>
    {
    public:
        using base_type = BasePointerHolder<::BaseSymbol>;

        using base_type::base_type;
        using base_type::operator=;
        using base_type::operator==;
        using base_type::operator!=;
        using base_type::operator bool;

        // BaseSymbol and other base class APIs
        void                     Destruct(boolean overlay = FALSE);
        BaseStatusObj*           GetAncestor(int which) const;
        int                      NumAncestors() const;
        boolean                  AmIRegistered(long window_id = -1);
        const char*              GetAioLoadFromFile() const;
        const char*              GetAioPathEvc() const;
        const char*              GetAioPathName() const;
        boolean                  GetCacheSaveFlag() const;
        const char*              GetComment() const;
        stgcore::Privacy         GetDerivedPrivacy() const;
        std::vector<const char*> GetDerivedPrivacyTrail() const;
        const char*              GetDisplayName() const;
        BaseSymbol*              GetExternalRef() const;
        const char*              GetFullName() const;
        const char*              GetIconName();
        const char*              GetName() const;
        BaseSymbol*              GetNextEvaObject() const;
        stgcore::Privacy         GetUserPrivacy() const;
        bool                     IsReadOnly() const;
        void                     PutComment(const char* comment);
        void                     Register(long window = -1);
        boolean                  Rename(const char* n, const char* special_chars = 0);
        const char*              ResolveAIOFilePath(boolean read_mode = (boolean)TRUE);
        void                     SetUserPrivacy(stgcore::Privacy privacy);
        void                     UnRegister(long window = -1);
        ev_type                  GetType() const;

        // Returns true if the loaded program is not protected or remote debug is on
        // or the object is public
        bool IsDisplayAccessAllowed() const;
    };

    template <class T>
    class Access
    {
    };

    // If T inherits from BaseSymbol, use BaseObject as the parent class
    // Otherwise use BasePointerHolder
    template <class T>
    using Base = typename std::conditional<std::is_base_of<::BaseSymbol, T>::value, BaseObject, BasePointerHolder<T>>::type;

    // Curiously recurring template pattern (CRTP) to implement
    // some common functionalities while maintaining type safety:
    template <class T>
    class BaseObjectCaster : public Base<T>
    {
    public:
        using type      = T;
        using base_type = Base<T>;

        using base_type::base_type;

        BaseObjectCaster()
            : base_type()
        {
        }
        // Type safe copy constructor
        BaseObjectCaster(const BaseObjectCaster& ot)
            : base_type(ot)
        {
        }

        using base_type::operator==;
        using base_type::operator!=;

        // Forward equality of the holder to the Base pointer comparison
        bool operator==(BaseObjectCaster const& ot) const
        {
            return base_type::operator==(ot.basePtr);
        }

        bool operator!=(BaseObjectCaster const& ot) const
        {
            return base_type::operator!=(ot.basePtr);
        }

        // Type safe operators - allows assignment from the same T but not from a
        // different type
        BaseObjectCaster& operator=(T* ptr)
        {
            base_type::operator=(ptr);
            return *this;
        }
        BaseObjectCaster& operator=(BaseObjectCaster const& ot)
        {
            base_type::operator=(ot);
            return *this;
        }

        // Arrow operators allow code currently treating stuff as a pointer to
        // continue to do so ie. reduce the number of changes to the code necessary
        Access<T>* operator->() { return static_cast<Access<T>*>(this); }

        Access<T> const* operator->() const
        {
            return static_cast<Access<T> const*>(this);
        }

    protected:
        T*       ptr() { return static_cast<T*>(this->basePtr); }
        const T* ptr() const { return static_cast<const T*>(this->basePtr); }
    };
}}

// Shortcut wrapper type - can be outside the namespace as it doesn't cause any
// symbols to be generated
template <class T, class = typename stgcore::PrivacyWrappers::Access<T>::type>
using PrivacyWrapper = stgcore::PrivacyWrappers::Access<T>;
