#include <unistd.h>
#include <boost/filesystem.hpp>
#include <boost/xpressive/xpressive.hpp>
#include "cosmlib/process/ProcessInfo.h"
#include "ChangeDirectory.h"


using namespace std;
using namespace LTXC::Cosmos;
namespace bfs = boost::filesystem;
namespace xpr = boost::xpressive;


ChangeDirectory::ChangeDirectory(const string &newDir)
{
	oldDir = 0;

	if (!newDir.empty())
	{
		oldDir = get_current_dir_name();
		chdir(newDir.c_str());
	}
}


ChangeDirectory::~ChangeDirectory()
{
	if (oldDir)
	{
		chdir(oldDir);
		free(oldDir);
	}
}

