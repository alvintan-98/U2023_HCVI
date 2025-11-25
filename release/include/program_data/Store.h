#pragma once

#include "UnisonType.h"
#include "Visitor.h"
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace stgcore {
namespace ProgramData {
    class BaseObject;
    class StoreImpl;
    typedef std::string ObjectId;

    // Storage for program data objects.
    // Implementation should not have details about object fields (except maybe
    // ExternalReference children) All modification of objects needs to go through
    // the API, so that the proper notifications can be generated.
    class Store
    {
    public:
        // Virtual base class for subscribers
        class Notifications
        {
        public:
            virtual void ObjectAdded(ObjectId /*id*/, UnisonType /*type*/,
                                     const std::string& /*newName*/) const {};
            virtual void ObjectChanged(ObjectId /*id*/) const {};
            virtual void ObjectDeleted(ObjectId /*id*/) const {};
            virtual void ObjectRenamed(ObjectId /*id*/,
                                       const std::string& /*newName*/) const {};
        };

        // SubscriberId is to keep track of the Subscribers so that they can
        // unsubscribe to notifications
        using SubscriberId = unsigned int;
        // ObjectList is intended for GUIs when they need to present a list of
        // available objects
        using ObjectList = std::vector<std::pair<ObjectId, std::string>>;
        // Shared pointer to a const version of the BaseObject, this is returned by
        // the getters
        using ObjectPtr = std::shared_ptr<const BaseObject>;

        Store();
        Store(std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>> const& objects);
        ~Store();

        // Lookup Service. Returns lists of available objects
        ObjectList GetObjectList() const;
        ObjectList GetObjectListByType(UnisonType type) const;

        // Object getters, note: gotten objects cannot be changed
        std::vector<ObjectPtr> GetObjects() const;
        std::vector<ObjectPtr> GetObjectsByType(UnisonType type) const;
        ObjectPtr              GetObjectByID(ObjectId id) const;
        ObjectPtr              GetObjectByName(const std::string& name) const;
        void                   VisitObjects(ConstVisitor& visitor) const; // Visitor Pattern

        // Object Modification, will generate notifications
        void SetObject(ObjectPtr object); // Add/Replace object in store
        void SetObjects(std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>> const& objects); // Add/Replace object in store
        void DeleteObject(ObjectId id);   // Remove object from store
        void VisitObjects(
            Visitor& visitor); // Visit all objects in store, with option to modify

        // Notifications
        SubscriberId Subscribe(Notifications& callback); // All notifications
        SubscriberId SubscribeObject(
            ObjectId       id,
            Notifications& callback); // Notifications about a specific object
        SubscriberId
        SubscribeType(UnisonType     type,
                      Notifications& callback); // Notifications about changes to the
                                                // list of objects of this type
        void Unsubscribe(SubscriberId id);

    private:
        std::unique_ptr<StoreImpl> impl;
    };
} // namespace ProgramData
} // namespace stgcore