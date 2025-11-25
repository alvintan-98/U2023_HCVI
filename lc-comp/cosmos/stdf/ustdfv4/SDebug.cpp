#include "SDebug.h"

#include <set>
#include <memory>
#include <boost/foreach.hpp>
#include <boost/ptr_container/ptr_list.hpp>

struct DebugData : public DebugDataParent
{
    DebugData(const po::variables_map & _options) : options(_options), files(), reference(), sites()
    {
    }
    po::variables_map options;
    boost::ptr_list<file_context> files;
    boost::ptr_list<file_context>::iterator reference;
    std::set<stdf::_u1> sites;
};

typedef std::pair<boost::unordered_set<stdf::_u1>::iterator,bool> site_set_pair;


SDebug::SDebug(const po::variables_map & options) : _data()
{
    _data = std::make_shared<DebugData>(options);
}

DebugData & SDebug::data()
{
    return *static_cast<DebugData*>(_data.get());
}

void SDebug::execute()
{
    if ( !data().options.count("input") )
        throw po::error("No input files specified");

    const vector<fs::path> & vec = data().options["input"].as< vector<fs::path> >();
    if ( vec.size() != 1 )
        throw po::error("Expecting only 1 file to debug");

    try
    {
        data().files.push_back(new file_context(vec.front()));
    }
    catch ( std::exception & e )
    {
        throw po::error(e.what() + string(": '") + vec.front().string() + "'");
    }


    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;
        cout << ctx.path() << endl;
        /*while ( !ctx.eof() )
            ctx.read_debug();

        continue;*/
        stdf::Reader::record_ptr_type cur;


        stdf::Writer writer;
        writer.OpenStream("blah.std");
        stdf::FAR_struct far;
        writer.Write(far);

        while ( !ctx.eof() && (cur = ctx.read()) )
        {
            writer.Write(*cur);
        }
        writer.FlushStream();
        writer.ResetStream();
    }
}
