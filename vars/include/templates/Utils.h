#pragma once
#include <string>

template<class T>
struct StaticValue
{
    static T & val()
    {
        static T * _val = NULL;
        if (!_val)
            _val = new T();
        return *_val;
    }
};

inline std::string SafeString(const char * str)
{
    const static std::string _str = "";
    if (str)
        return std::string(str);
    return _str;
}

template<class T> struct UnionVal;
template<> struct UnionVal<bool>
{
    template<class T> static bool & Get(T & ot)
    {
        return ot._bool;
    }
    template<class T> static const bool & Get(const T & ot)
    {
        return ot._bool;
    }
    template<class T> static void Set(T & ot, bool val)
    {
        ot._bool = val;
    }
};
template<> struct UnionVal<int>
{
    template<class T> static int & Get(T & ot)
    {
        return ot._int;
    }
    template<class T> static const int & Get(const T & ot)
    {
        return ot._int;
    }
    template<class T> static void Set(T & ot, int val)
    {
        ot._int = val;
    }
};
template<> struct UnionVal<unsigned>
{
    template<class T> static unsigned & Get(T & ot)
    {
        return ot._unsigned;
    }
    template<class T> static const unsigned & Get(const T & ot)
    {
        return ot._unsigned;
    }
    template<class T> static void Set(T & ot, unsigned val)
    {
        ot._unsigned = val;
    }
};
template<> struct UnionVal<double>
{
    template<class T> static double & Get(T & ot)
    {
        return ot._double;
    }
    template<class T> static const double & Get(const T & ot)
    {
        return ot._double;
    }
    template<class T> static void Set(T & ot, double val)
    {
        ot._double = val;
    }
};
