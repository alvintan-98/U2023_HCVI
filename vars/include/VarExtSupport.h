#pragma once

#include <typeinfo>
#include <string>

// Takes a std::type_info, demangles the name, and returns anything after 'UTL::'
std::string utl_GetTypeName(const std::type_info * type);
