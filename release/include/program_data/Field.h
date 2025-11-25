#pragma once
#include <stdexcept>
#include <memory>
#include <map>
#include <string>
#include <vector>
#include <iostream>
#include <type_traits>
#include <iomanip>

namespace stgcore { namespace ProgramData {

    template <class T>
    std::string enumKeyToString(const std::map<std::string, T>& stringToEnumMap)
    {
        std::string rval;
        size_t index = 0;
        auto lastElement = stringToEnumMap.size() - 1;
        for (auto& mapPair : stringToEnumMap)
        {
            if (index != lastElement)
                rval += mapPair.first + ", ";
            else
                rval += mapPair.first;
            index++;
        }
        return rval;
    }

    template <class T>
    T from_string(std::string const& /*input*/) { throw std::runtime_error(std::string(__FUNCTION__) + " not defined."); return T(); }

    template <>
    inline std::string from_string<std::string>(std::string const& input) { return input; }

    template <>
    inline double from_string<double>(std::string const& input) { return std::stod(input); }

    template <>
    inline int from_string<int>(std::string const& input) { return std::stoi(input); }

    template <>
    inline unsigned int from_string<unsigned int>(std::string const& input) { return static_cast<unsigned int>(std::stoul(input, nullptr, 0)); }

    template <>
    inline bool from_string<bool>(std::string const& input)
    {
        if (!input.empty())
        {
            if (input.at(0) == 't' || input.at(0) == 'T')
                return true;
        }
        return false;
    }

    template <class T>
    std::map<std::string, T> getMap() { return std::map<std::string, T>(); }

    template <class T>
    class Field
    {
    private:
        T             data;
        unsigned long transactionCount;

    public:
        Field();
        Field(const Field<T>& init); // copy constructor
        Field(const T& init);
        Field(const T* init);
        Field(const std::shared_ptr<T>& init);
        // Construct using a char* if not void with automatic conversion, enabled only for non char types
        template <class OT,
                  typename std::enable_if<std::is_same<OT, char>::value && !std::is_same<T, OT>::value, OT>::type* = nullptr>
        Field(const OT* input); // read as: Field(const char * value);

        // Constructor convert from string function, enabled only for non-string types
        template <class OT,
                  typename std::enable_if<std::is_same<OT, std::string>::value && !std::is_same<T, OT>::value, OT>::type* = nullptr>
        Field(const OT& value); // read as: Field(const std::string& value);

        const T*  operator->() const;                         // return value pointer if set, else throw exception
        const T&  operator*() const;                          // return value reference if set, else throw exception
        T*        operator->();                               // return value pointer
        T&        operator*();                                // return value reference
        explicit  operator bool() const;                      // True if field contains a valid value
        Field<T>& operator=(const Field<T>& input);           // assign from Field of same type
        Field<T>& operator=(const T& input);                  // assign variable by reference
        Field<T>& operator=(const T* input);                  // assign variable by it's pointer (with null check)
        Field<T>& operator=(const std::shared_ptr<T>& input); // assign variable by shared pointer (with null check)
        // set field using a char* if not void with automatic conversion, enabled only for non char types
        template <class OT,
                  typename std::enable_if<std::is_same<OT, char>::value && !std::is_same<T, OT>::value, OT>::type* = nullptr>
        Field<T>& operator=(const OT* input); // read as: operator=(const char * value);

        // operator= convert from string function, enabled only for non-string types
        template <class OT,
                  typename std::enable_if<std::is_same<OT, std::string>::value && !std::is_same<T, OT>::value, OT>::type* = nullptr>
        Field<T>&
        operator=(const OT& value); // read as: operator=(const std::string& value);

        bool      has_value() const;                     // true if value is set
        const T&  value() const;                         // return value reference if set, else throw exception
        const T&  value_or(const T& defaultValue) const; // return value if set, else return parameter
        void      reset();                               // clear set value
        Field<T>& set(const T& input);                   // set value, increment transaction count
        Field<T>& set(const T* input);                   // set value, increment transaction count
        Field<T>& set(const Field<T>& input);            // copy value and transaction count from parameter

        Field<T>& setString(const std::string& input); // set field using a string with automatic conversion
        Field<T>& setString(const char* input);        // set field using a char* if not void with automatic conversion

        Field<T>&     setIfNewer(const Field<T>& input); // copy value and transaction count from parameter if parameter has higher transaction count
        bool          isNewer(const Field<T>& input);    // true if parameter has higher transaction count
        unsigned long getTransactionCount() const;       // return transaction counter
        // std::ostream& operator<<(std::ostream&, const Field<T>& data);
        bool operator==(Field<T> const& rhs) const;
        bool operator!=(Field<T> const& rhs) const;
        bool operator<(Field<T> const& rhs) const;
    };


    template <class T>
    Field<T>::Field()
        : transactionCount(0)
    {
    }

    // copy constructor
    template <class T>
    Field<T>::Field(const Field<T>& init)
    {
        set(init);
    }

    template <class T>
    Field<T>::Field(const T& init)
        : data(init)
        , transactionCount(1)
    {
    }

    template <class T>
    Field<T>::Field(const T* init)
        : transactionCount(0)
    {
        operator=(init);
    }

    template <class T>
    Field<T>::Field(const std::shared_ptr<T>& init)
        : transactionCount(0)
    {
        operator=(init);
    }

    // Constructor using a char* if not void with automatic conversion, enabled only for non char types
    template <class T>
    template <class OT,
              typename std::enable_if<std::is_same<OT, char>::value && !std::is_same<T, OT>::value, OT>::type*>
    Field<T>::Field(const OT* init) // read as: Field(const char * init);
        : transactionCount(0)
    {
        operator=(init);
    }

    // Constructor convert from string function, enabled only for non-string types
    template <class T>
    template <class OT,
              typename std::enable_if<std::is_same<OT, std::string>::value && !std::is_same<T, OT>::value, OT>::type*>
    Field<T>::Field(const OT& init) // read as: Field(const std::string& init);
        : transactionCount(0)
    {
        operator=(init);
    }

    template <class T>
    const T* Field<T>::operator->() const
    {
        if (has_value())
            return &data;
        else
            throw std::runtime_error("no value available");
    }

    template <class T>
    T* Field<T>::operator->()
    {
        ++transactionCount; // assume that if the non-const deref operator is called, they changed the field.
        return &data;
    }

    template <class T>
    const T& Field<T>::operator*() const
    {
        return value();
    }

    template <class T>
    T& Field<T>::operator*()
    {
        ++transactionCount; // assume that if the non-const deref operator is called, they changed the field.
        return data;
    }

    template <class T>
    Field<T>::operator bool() const
    {
        return has_value();
    }

    template <class T>
    bool Field<T>::has_value() const
    {
        return (transactionCount != 0);
    }

    template <class T>
    const T& Field<T>::value() const
    {
        if (has_value())
            return data;
        else
            throw std::runtime_error("no value available");
    }

    template <class T>
    const T& Field<T>::value_or(const T& defaultValue) const
    {
        return (has_value() ? value() : defaultValue);
    }

    template <class T>
    void Field<T>::reset()
    {
        transactionCount = 0;
    }

    template <class T>
    Field<T>& Field<T>::set(const T& input)
    {
        data = input;
        ++transactionCount;
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::set(const T* input)
    {
        if (input)
            set(*input);
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::set(const Field<T>& input)
    {
        data             = input.data;
        transactionCount = input.getTransactionCount();
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::setIfNewer(const Field<T>& input)
    {
        if (isNewer(input))
            set(input);
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::setString(const std::string& input)
    {
        set(from_string<T>(input));
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::setString(const char* input)
    {
        if (input)
            setString(std::string(input));
        return *this;
    }

    // copy constructor
    template <class T>
    Field<T> & Field<T>::operator=(const Field<T>& init)
    {
        set(init);
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::operator=(const T& input)
    {
        set(input);
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::operator=(const T* input)
    {
        if (input)
            set(*input);
        return *this;
    }

    template <class T>
    Field<T>& Field<T>::operator=(const std::shared_ptr<T>& input)
    {
        if (input)
            set(*input);
        return *this;
    }

    // set field using a char* if not void with automatic conversion, enabled only for non char types
    template <class T>
    template <class OT,
              typename std::enable_if<std::is_same<OT, char>::value && !std::is_same<T, OT>::value, OT>::type*>
    Field<T>& Field<T>::operator=(const OT* input) // read as: operator=(const char * value);
    {
        setString(input);
        return *this;
    }

    // operator= convert from string function, enabled only for non-string types
    template <class T>
    template <class OT,
              typename std::enable_if<std::is_same<OT, std::string>::value && !std::is_same<T, OT>::value, OT>::type*>
    Field<T>&
    Field<T>::operator=(const OT& value) // read as: operator=(const std::string& value);
    {
        setString(value);
        return *this;
    }

    template <class T>
    bool Field<T>::isNewer(const Field<T>& input)
    {
        return (transactionCount < input.getTransactionCount());
    }

    template <class T>
    unsigned long Field<T>::getTransactionCount() const { return transactionCount; }


    template <class T>
    T StringToEnum(const std::map<std::string, T>& stringToEnumMap, const std::string& label)
    {
        auto found = stringToEnumMap.find(label);
        if (found != stringToEnumMap.end())
            return found->second;
        else
        {
            std::string error = "\"" + label + "\" is not a legal member of enumeration.\nValid Types: [" + enumKeyToString(stringToEnumMap) + "]";
            throw std::invalid_argument(error);
        }
        return static_cast<T>(0);
    }
    template <class T>
    const std::string& EnumToString(const std::map<std::string, T>& stringToEnumMap, T enumValue)
    {
        static const std::string defaultReturn;
        for (auto& mapPair : stringToEnumMap)
        {
            if (mapPair.second == enumValue)
                return mapPair.first;
        }
        std::string error = "Illegal conversion member of enumeration.\nValid Types: [" + enumKeyToString(stringToEnumMap) + "]";
        throw std::invalid_argument(error);
        return defaultReturn;
    }

    template <typename T>
    std::ostream& operator<<(std::ostream& out, const Field<T>& data)
    {
        if (data)
            out << data.value();
        else
            out << "(uninitialized)";
        return out;
    }
    class BaseObject;
    std::ostream& operator<<(std::ostream& out, const std::shared_ptr<BaseObject>& );
    std::ostream& operator<<(std::ostream& out, const std::vector<std::shared_ptr<BaseObject>>& );

    template <class T>
    bool Field<T>::operator==(Field<T> const& rhs) const
    {
        if (has_value() && rhs.has_value()) 
            return (data == rhs.data);

        // if neither has value, return true as it's equal if both are empty
        // but if only one has value, return false
        return (has_value() == rhs.has_value());
    }

    template <class T>
    bool Field<T>::operator!=(Field<T> const& rhs) const
    {
        if (has_value() && rhs.has_value()) 
            return (data != rhs.data);

        // if one has value, they aren't equal
        return (has_value() || rhs.has_value());    
    }

    template <class T>
    bool Field<T>::operator<(Field<T> const& rhs) const
    {
        if (has_value() && rhs.has_value()) 
            return (data < rhs.data);
        
        // rhs has a value, but if it failed above, lhs does not
        // 'anything' (rhs) is more than 'nothing' (lhs)
        // so lhs < rhs is true
        if (rhs.has_value())
            return true;

        // rhs does not have a value; lhs may or may not. 
        // In both cases, there is no way for lhs 
        // to be less than the nothing in rhs. 
        // lhs is either equal to nothing
        // or greather than nothing.
        return false;
    }

    // These specializations are needed to get the compare operator to recurse into the objects pointed to
    // by the shared_ptr. Otherwise it just compares the pointer values.
    template <>
    bool Field<std::shared_ptr<BaseObject>>::operator==(Field<std::shared_ptr<BaseObject>> const& rhs) const;

    template <>
    bool Field<std::shared_ptr<BaseObject>>::operator!=(Field<std::shared_ptr<BaseObject>> const& rhs) const;

    template <>
    bool Field<std::shared_ptr<BaseObject>>::operator<(Field<std::shared_ptr<BaseObject>> const& rhs) const;

    template <typename T>
    std::ostream& operator<<(std::ostream& out, const std::vector<Field<T>>& data)
    {
        out << "[";
        for (auto iter = data.begin(); iter != data.end(); ++iter)
        {
            if (iter != data.begin())
                out << ",";
            if (*iter)
                out << *iter;
        }
        out << "]";
        return out;
    }

}}
