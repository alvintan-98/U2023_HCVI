#pragma once

#include <string.h>
#include <list>
#include <string>
#include <iostream>
#include "globals.h"
#include <stdexcept>
#include <sstream>
#include <map>

class Test
{
private:
    typedef std::vector<const Test *> test_list_type;
    typedef std::map<std::string, const Test *> test_map_type;
public:
    Test(const std::string & name, bool first = false) : name(name)
    {
        tests().push_back(this);
        tests_map()[name] = this;
    }
    void Run() const
    {
        RunTest();
    }
    virtual void RunTest() const = 0;
    virtual ~Test()
    {
    }
    const std::string & Name() const
    {
        return name;
    }
    static void RunTests()
    {
        {
            test_list_type::const_iterator it = tests().begin(), end = tests().end();

            for(; it != end; ++it)
            {
                (*it)->Run();
            }
        }
    }
    static void RunTests(const std::string & name)
    {
        test_map_type::const_iterator it = tests_map().find(name);
        if (it != tests_map().end())
        {
            (*it).second->Run();
        }
        else
        {
            throw std::runtime_error("Test not found: " + name);
        }
    }
private:
    std::string name;
    static test_list_type & tests();
    static test_map_type & tests_map();
};

template<class LH, class RH>
inline bool check_equal(LH const & lh, RH const & rh)
{
    return lh == rh;
}
inline bool check_equal(const char * lh, const char * rh)
{
    if(lh == rh)
        return true;
    if(lh && rh)
        return strcmp(lh, rh) == 0;
    return false;
}
inline bool check_equal(char * lh, const char * rh)
{
    return check_equal(const_cast<const char *>(lh), rh);
}
inline bool check_equal(const char * lh, char * rh)
{
    return check_equal(lh,  const_cast<const char *>(rh));
}
inline bool check_equal(char * lh, char * rh)
{
    return check_equal(const_cast<const char *>(lh), const_cast<const char *>(rh));
}

inline bool IsString(const char * str)
{
    return (str && str[0] != '\0');
}

#define CHECK(statement)                                            \
    if (!(statement))                                               \
    {                                                               \
        std::stringstream strm;                                     \
        strm << "Failed test: " << Name() << " (" << __FILE__ << ":" << __LINE__ << "): " << #statement; \
        throw std::runtime_error(strm.str()); \
    }

#define CHECK_EQUAL(lh, rh)                                         \
    if (!check_equal(lh, rh))                                       \
    {                                                               \
        std::stringstream strm;                                     \
        strm << "Failed test: " << Name() << " (" << __FILE__ << ":" << __LINE__ << "): " << #lh << "(" << lh << ")" << " != " << #rh; \
        throw std::runtime_error(strm.str()); \
    }

#define CHECK_STR(statement)                                            \
    if (!IsString(statement))                                               \
    {                                                               \
        std::stringstream strm;                                     \
        strm << "Failed test: " << Name() << " (" << __FILE__ << ":" << __LINE__ << "): " << #statement << " not considered a valid string"; \
        throw std::runtime_error(strm.str()); \
    }

#define TEST(name)                                                  \
    class TestClass_ ##name : Test                                  \
    {                                                               \
    public:                                                         \
        TestClass_ ##name (const std::string & str) : Test(str) {}  \
        void RunTest() const;                                       \
    };                                                              \
    static TestClass_ ##name TestClass_Instance_##name (#name);     \
    void TestClass_ ##name ::RunTest() const

