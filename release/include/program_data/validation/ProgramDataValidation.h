#pragma once
#include <memory>
#include <string>
#include <vector>

#pragma GCC visibility push(default)

namespace stgcore { namespace ProgramData {

    class BaseObject;
    class Store;

    struct ValidateError
    {
        std::string                       context;
        std::string                       message;
        std::shared_ptr<BaseObject const> object;
        ValidateError() {}
        ValidateError(std::string const& message, std::string const& context, std::shared_ptr<BaseObject const> object = {})
            : context(context)
            , message(message)
            , object(object)
        {
        }

        bool operator!=(ValidateError const& rhs) { return message != rhs.message || context != rhs.context; }
    };
    std::ostream& operator<<(std::ostream& os, ValidateError const& err);

    struct ValidateResults
    {
        bool                       valid;
        std::vector<ValidateError> errors;
        void                       addError(std::string const& message, std::string const& context, std::shared_ptr<BaseObject const> object = {});
        ValidateResults&           operator+=(ValidateResults const& other);
        ValidateResults();
    };

    // Validate contents of Store
    ValidateResults validateStore(std::shared_ptr<Store const> const& store);
    ValidateResults validateObject(std::shared_ptr<BaseObject const> const& object, std::shared_ptr<Store const> const& store);
}}
#pragma GCC visibility pop
