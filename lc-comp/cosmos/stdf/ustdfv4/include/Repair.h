#pragma once

#include <boost/program_options.hpp>
namespace po = boost::program_options;

struct RepairDataParent {};
struct RepairData;

class Repair
{
public:
    Repair(const po::variables_map &);
    void execute();
private:
	std::shared_ptr<RepairDataParent> _data;
    RepairData & data();
};

