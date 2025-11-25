#pragma once
#include <stdexcept>
#include <memory>
#include "client_lib/Common.h"
#include <boost/optional.hpp>
#include <functional>
#include <boost/thread/recursive_mutex.hpp>
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "ShmemMutex.h"


class BaseSymbol;
class Expr;
namespace UTL { class Object; }

namespace LTXC
{
    namespace ObjectAccess
    {
        class ShmSemaphore
        {
        public:
            // If noThrow is true, no exception is thrown if an error was seen
            ShmSemaphore(bool noThrow = false);
            // Throwing from a destructor is usually not a good idea.
            // If the UIPC system allowed for telling it to raise an exception to the client,
            // without actually throwing an exception from the server, the throw can be removed from
            // this destructor.
            ~ShmSemaphore() noexcept(false);
        private:
            boost::unique_lock<SharedMemory::mutex> shmLock;
            boost::unique_lock<boost::recursive_mutex> uipcLock;
            boost::unique_lock<boost::recursive_mutex> dispatchLock; // locks MTP ServerLoop dispatches
            bool setLock, noThrow;
        };

        // Only create this after the ShmSemaphore so that we have the mutex
        // before doing anything.
        // This is used to set the process type as a UI for Expr.
        // This causes expressions to be evaluated as soon as they are changed.
        // Use this in Set UIPC calls that change expressions.
        class SetProcessTypeAsUI
        {
        public:
            SetProcessTypeAsUI();
            ~SetProcessTypeAsUI();
        private:
            bool setType;
        };
        
        typedef std::shared_ptr<LTXC::Uipc::Servant> ServantPointerType;

        bool IsInObjectMap(BaseSymbol * ptr);
        void RemoveFromObjectMap(BaseSymbol * ptr);
        BaseSymbol * GetBaseSymbolFromObject(UTL::Object const &);
        void DestroyBaseSymbol(BaseSymbol * ptr);
        bool IsValidObjectName(std::string const &);

        // Sends legacy start/end batch events for TestTool, etc.
        void RefreshLegacyTools();

        // do_create option specifies if a new servant should be made
        // when it was not found in the map
        // This is for use with the delete event so that we avoid calling
        // methods on the BaseSymbol.
        boost::optional<std::pair<ObjectData,ServantPointerType>> GetObjectData(
            LTXC::Uipc::LocalServer & server,
            BaseSymbol * ptr,
            bool do_create = true);

        // Updates the name of the object if it is in the map
        void UpdateObjectMap(BaseSymbol * ptr);

        std::shared_ptr<LTXC::Uipc::Servant> GetClientFromObject(UTL::Object const & obj);

        ExpressionValue GetExpressionValues(Expr const *, GetDataContext const &);

        class ObjectPointer
        {
        public:
            ObjectPointer(BaseSymbol * ptr);
            virtual ~ObjectPointer()
            {
                clear();
            }
            bool valid()
            {
                if (!initialized)
                    initialize();
                if (baseSymbolOnly)
                    return ptr != NULL;

                return static_cast<bool>(data);
            }
            UTL::Object & get()
            {
                if (baseSymbolOnly)
                    throw std::runtime_error("Can not get UTL::Object for this type of object");
                if (!initialized)
                    initialize();

                if (!data)
                    throw std::runtime_error("Invalid object");

                return *data;
            }
            template<class T>
            T & cast()
            {
                return static_cast<T&>(get());
            }
            BaseSymbol * getBaseSymbol() const
            {
                return ptr;
            }
            void setBaseSymbolOnly() { baseSymbolOnly = true; }
            bool getBaseSymbolOnly() { return baseSymbolOnly; }
            void deleteObject()
            {
                BaseSymbol * symbol = ptr;
                clear();
                if (symbol)
                    DestroyBaseSymbol(symbol);
            }
            void clear()
            {
                ptr = NULL;
                data.reset();
            }
        private:
            std::shared_ptr<UTL::Object> data;
            BaseSymbol * ptr;
            bool initialized, baseSymbolOnly;

            void initialize();
        };

        template<ObjectType type>
        struct Helper
        {
            static ServantPointerType CreateServant(BaseSymbol *);
            static BaseSymbol* CreateObject(std::string const & name);
        };
    }
}
