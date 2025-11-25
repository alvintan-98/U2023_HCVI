#pragma once
#include <vector>
#include <string>
#include "ObjectHelpers.h"
#include "Field.h"

namespace stgcore { namespace ProgramData {
    class TestProgram_IOStream;
    class TestProgram_Mode;
    class TestGroup;
    class TestGroup_Exec;
    class Expression;


    // Additional hand written initialization code
    template <class T>
    void additionalInitialization(T& object) {}
    template <>
    std::vector<Field<Expression>> from_string<std::vector<Field<Expression>>>(const std::string& inputString);
    template <>
    std::vector<Field<TestProgram_IOStream>> from_string<std::vector<Field<TestProgram_IOStream>>>(const std::string& inputString);
    template <>
    TestProgram_Mode from_string<TestProgram_Mode>(const std::string& inputString);
    template <>
    std::vector<Field<std::string>> from_string<std::vector<Field<std::string>>>(const std::string& inputString);
    template <>
    TestGroup_Exec from_string<TestGroup_Exec>(const std::string& inputString);
    template <>
    void additionalInitialization(TestGroup& object);
    
}}