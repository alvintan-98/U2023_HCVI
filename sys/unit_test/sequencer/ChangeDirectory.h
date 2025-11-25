//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include <string>


class ChangeDirectory
{
public:
	ChangeDirectory(const std::string &newDir);
	~ChangeDirectory();

private:
	char *oldDir;
};

