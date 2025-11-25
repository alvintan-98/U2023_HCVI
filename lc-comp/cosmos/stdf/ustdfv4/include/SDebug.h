#pragma once
#include <Merge.h>

struct DebugDataParent {};
struct DebugData;

class SDebug
{
public:
    SDebug(const po::variables_map &);
    void execute();
private:
	std::shared_ptr<DebugDataParent> _data;
    DebugData & data();
};
