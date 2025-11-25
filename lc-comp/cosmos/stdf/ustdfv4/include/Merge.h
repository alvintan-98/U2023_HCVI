#pragma once

#include <STDFv4Reader.h>

#include <set>
#include <boost/unordered_set.hpp>

#include <boost/filesystem.hpp>
#include <boost/any.hpp>

namespace stdf = LTXC::STDFv4;
namespace fs = boost::filesystem;

using namespace std;
namespace boost_unison { namespace program_options {
    void validate(boost::any & v, const vector<string> & values, fs::path *, int);
} }

#include <boost/program_options.hpp>
namespace po = boost::program_options;

using namespace std;
namespace boost_unison { namespace program_options {
    inline void validate(boost::any & v, const vector<string> & values, fs::path *, int)
    {
        po::validators::check_first_occurrence(v);
        const string& s = validators::get_single_string(values);

        fs::path path = fs::absolute(s);

        if (fs::exists(path) && fs::is_regular_file(path))
            v = boost::any(path);
        else
            throw po::error("File not found: '" + s + "'");
    }
} }

struct StringInt_compare
{
    bool operator () (const stdf::_cn & lh, const stdf::_cn & rh) const
    {
        size_t lsize = lh.size();
        size_t rsize = rh.size();
        if (lsize < rsize)
            return true;
        else if (lsize > rsize)
            return false;
        else
            return lh.compare(rh) < 0;
    }
};

typedef std::pair<unsigned,stdf::Reader::record_ptr_type> ordered_rec_pair;

struct OrderedPair_compare
{
    bool operator () (const ordered_rec_pair & lh, const ordered_rec_pair & rh)
    {
        return lh.first < rh.first;
    }
};

typedef std::set<ordered_rec_pair,OrderedPair_compare> rec_list_type;
typedef std::map<stdf::_cn, rec_list_type, StringInt_compare> parts_map_type;
typedef std::map<unsigned,rec_list_type> recs_map_type;

class file_context
{
public:
    file_context(const fs::path & path) : _path(path), _reader(path.string()), _next_record(), _sites() {}

    fs::path path() const { return _path; }

    stdf::Reader & reader() { return _reader; }
    const stdf::Reader & reader() const { return _reader; }

    boost::unordered_set<unsigned> & sites() { return _sites; }
    const boost::unordered_set<unsigned> & sites() const { return _sites; }
    
    parts_map_type & parts() { return _parts; }
    const parts_map_type & parts() const { return _parts; }

    bool eof() const
    {
        return _reader.eof();
    }

    stdf::Reader::record_ptr_type peek()
    {
        if (!_next_record)
            _next_record = _reader.NextRecord();
        return _next_record;
    }

    stdf::Reader::record_ptr_type read()
    {
		if (_next_record)
		{
			stdf::Reader::record_ptr_type tmp = _next_record;
			_next_record.reset();
			return tmp;
		}
		else
			return _reader.NextRecord();
    }

    stdf::Record::TYPES read_debug()
    {
		if (_next_record)
			return stdf::Record::NO_TYPE;
		else
			return _reader.NextRecordDebug();
    }

    int skip(stdf::Record::TYPES TYPE)
    {
        int count = 0;
        if (_next_record)
        {
            if (_next_record->Type() == TYPE)
            {
                ++count;
                _next_record.reset();
            }
            return count;
        }
        else
        {
            return _reader.SkipRecords(TYPE);
        }
    }

private:
    fs::path _path;
    stdf::Reader _reader;
    stdf::Reader::record_ptr_type _next_record;
    boost::unordered_set<unsigned> _sites;
    parts_map_type _parts;
};


struct MergeData;

class Merge
{
public:
    Merge(const po::variables_map &);
    ~Merge();
    void execute();
private:
	std::shared_ptr<MergeData> _data;
    MergeData & data();

	void initialization();
	void execution();
	void summary();

    bool ParseFileParts(file_context & ctx);
    bool ProcessFileParts(file_context & ctx);

    template<stdf::Record::TYPES TYPE> void parse();
};
