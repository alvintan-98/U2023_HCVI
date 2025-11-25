#pragma once

#include "boost/filesystem/path.hpp"

namespace ToolManagerHelpers
{
    boost::filesystem::path GetTesterSubdirPath(std::string const & subdir, bool create = true);
}