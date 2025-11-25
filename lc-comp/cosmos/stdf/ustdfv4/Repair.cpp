#include "Repair.h"

#include <STDFv4Reader.h>
#include <boost/filesystem.hpp>
#include <memory>
#include <string>

namespace stdf = LTXC::STDFv4;
namespace fs = boost::filesystem;

struct RepairData : public RepairDataParent
{
    RepairData(const po::variables_map & _options) : options(_options)
    {
    }
    po::variables_map options;
};

Repair::Repair(const po::variables_map & options) : _data()
{
    _data = std::make_shared<RepairData>(options);
}

RepairData & Repair::data()
{
    return *static_cast<RepairData*>(_data.get());
}

void Repair::execute()
{
    if ( !data().options.count("input") )
        throw po::error("No input file specified");

    if ( !data().options.count("output") )
        throw po::error("No output file specified");

    fs::path outputFilename = fs::absolute(data().options["output"].as<std::string>());

    if ( !data().options.count("force") && fs::exists(outputFilename) )
        throw po::error("Output file already exists. --force to force.");
    if ( !fs::exists(outputFilename.parent_path()) || !fs::is_directory(outputFilename.parent_path()) )
        throw po::error("Output directory path does not exist: '" + outputFilename.parent_path().string() + "'");

    const std::vector<fs::path> & vec = data().options["input"].as< std::vector<fs::path> >();
    if ( vec.size() != 1 )
        throw po::error("Expecting only 1 file to repair");

    if ( vec.front() == outputFilename )
        throw po::error("Input and output files must be different");


    try
    {
        stdf::Reader reader(vec.front().string());
        stdf::Writer writer(outputFilename.string());
        stdf::FAR_struct far;
        writer.Write(far);

        while ( !reader.eof() )
        {
            writer.Write(*reader.NextRecord());
        }
    }
    catch ( std::exception & e )
    {
        throw po::error(e.what() + std::string(": '") + vec.front().string() + "'");
    }

    std::cout << "Repair complete." << std::endl;
}

