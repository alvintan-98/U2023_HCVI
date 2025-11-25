#include "Merge.h"

#include <memory>
#include <utility>
#include <boost/ptr_container/ptr_list.hpp>
#include <boost/multi_index_container.hpp>
#include <boost/multi_index/random_access_index.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/algorithm/string/predicate.hpp>
#include <boost/lexical_cast.hpp>

unsigned Calculate1024Site(unsigned site, unsigned head)
{
    static const size_t MaxSite = 255, HeadSkip = 16;

    return (head/HeadSkip * MaxSite) + site;
}

template<class T>
unsigned Calculate1024Site(T const & ot)
{
    return Calculate1024Site(ot.SITE_NUM, ot.HEAD_NUM);
}

struct PT_FT_MPR_compare
{
    bool operator () (const stdf::Reader::record_ptr_type & lh, const stdf::Reader::record_ptr_type & rh) const
    {
        if ( lh && rh )
        {
            stdf::Record::TYPES lhType = lh->Type(), rhType = rh->Type();
            unsigned lhSite = 0, rhSite = 0;
            unsigned lhTest = 0, rhTest = 0;

            switch ( lhType )
            {
            case stdf::Record::PTR:
                {
                    auto & lhObj = lh->Get<stdf::PTR_struct>();
                    lhSite = Calculate1024Site(lhObj);
                    lhTest = lhObj.TEST_NUM;
                    break;
                }
            case stdf::Record::FTR:
                {
                    auto & lhObj = lh->Get<stdf::FTR_struct>();
                    lhSite = Calculate1024Site(lhObj);
                    lhTest = lhObj.TEST_NUM;
                    break;
                }
            case stdf::Record::MPR:
                {
                    auto & lhObj = lh->Get<stdf::MPR_struct>();
                    lhSite = Calculate1024Site(lhObj);
                    lhTest = lhObj.TEST_NUM;
                    break;
                }
            case stdf::Record::STR:
                {
                    auto & lhObj = lh->Get<stdf::STR_struct>();
                    lhSite = Calculate1024Site(lhObj);
                    lhTest = lhObj.TEST_NUM;
                    break;
                }
            default: break;
            }

            switch ( rhType )
            {
            case stdf::Record::PTR:
                {
                    auto & rhObj = rh->Get<stdf::PTR_struct>();
                    rhSite = Calculate1024Site(rhObj);
                    rhTest = rhObj.TEST_NUM;
                    break;
                }
            case stdf::Record::FTR:
                {
                    auto & rhObj = rh->Get<stdf::FTR_struct>();
                    rhSite = Calculate1024Site(rhObj);
                    rhTest = rhObj.TEST_NUM;
                    break;
                }
            case stdf::Record::MPR:
                {
                    auto & rhObj = rh->Get<stdf::MPR_struct>();
                    rhSite = Calculate1024Site(rhObj);
                    rhTest = rhObj.TEST_NUM;
                    break;
                }
            case stdf::Record::STR:
                {
                    auto & rhObj = rh->Get<stdf::STR_struct>();
                    rhSite = Calculate1024Site(rhObj);
                    rhTest = rhObj.TEST_NUM;
                    break;
                }
            default: break;
            }

            // Sort by record type, then test number first, then by site number
            // stlist expects STRs to be grouped together for display
            return std::tie(lhType, lhTest, lhSite) < std::tie(rhType, rhTest, rhSite);
        }
        return false;
    }
};

// Provide comparison operators for these types when comparing the GDR vector data
// b0 is the NULL byte, and is always equal
namespace LTXC { namespace STDFv4 {
    bool operator<(const _n1 & lh, const _n1 & rh)
    {
        return lh._byte < rh._byte;
    }

    bool operator<(_b0, _b0)
    {
        return false;
    }
} }

struct DTR_GDR_compare
{
    bool operator()(const stdf::Reader::record_ptr_type & lh, const stdf::Reader::record_ptr_type & rh) const
    {
        if ( lh && rh )
        {
            stdf::Record::TYPES lhType = lh->Type(), rhType = rh->Type();
            if ( lhType != rhType )
                return lhType < rhType;

            if ( lhType == stdf::Record::DTR )
            {
                return (lh->Get<stdf::DTR_struct>().TEXT_DAT.compare(rh->Get<stdf::DTR_struct>().TEXT_DAT) < 0);
            }
            else if ( lhType == stdf::Record::GDR )
            {
                size_t lhCnt = lh->Get<stdf::GDR_struct>().FLD_CNT;
                size_t rhCnt = rh->Get<stdf::GDR_struct>().FLD_CNT;
                if (lhCnt == rhCnt)
                {
                    return lh->Get<stdf::GDR_struct>().GEN_DATA < rh->Get<stdf::GDR_struct>().GEN_DATA;
                }
                else
                    return lhCnt < rhCnt;
            }
        }
        return false;

    }
};

/*
 
Touchdowns are defined as groups of records within PIR/PRR pairs 
for those records that have ascending device IDs and site numbers. 
 
Each module (file) will have pieces of these touchdowns in chunks. 
Each piece should belong to a single touchdown. 
For example, module 1 can have sites 1, 5, 8, module 2 has 2, 4, 6, 
and module 3 has 3, 7, 9. 
 
When put in order of Test ID, the sites should be ascending. 
If a site is lower than a previous site when in this order, 
it belongs to a different touchdown.
 
*/

struct PSRContext
{
    PSRContext() : psrCounter(0) {}
    std::map<stdf::_u2, std::string> psrIdToName;
    std::map<std::string, std::pair<std::shared_ptr<stdf::PSR_struct>, bool>> psrNameToRecord;
    size_t psrCounter;

    void indexPsr(stdf::Reader::record_ptr_type const & rec)
    {
        auto & psr = rec->Get<stdf::PSR_struct>();
        // We need to be able to correct STR records later to point to the correct index
        std::string name = psr.PSR_NAME;
        psrIdToName[psr.PSR_INDX] = name;
        
        // If we haven't seen this pattern name yet, insert it with a new ID:
        auto it = psrNameToRecord.lower_bound(name);
        if (it == psrNameToRecord.end() || psrNameToRecord.key_comp()(name, it->first))
        {
            auto newRec = std::make_shared<stdf::PSR_struct>(psr);
            newRec->PSR_INDX = psrCounter++;
            psrNameToRecord.insert(it, std::make_pair(name, std::make_pair(newRec, false)));
        }
    }

    void writePsrs(stdf::Writer & writer)
    {
        for(auto && pair : psrNameToRecord)
        {
            // Skip any already written
            if (pair.second.second)
                continue;
            writer.Write(*pair.second.first);
            pair.second.second = true;
        }
    }

    stdf::_u2 getPsrIndex(stdf::_u2 index) const
    {
        auto it = psrIdToName.find(index);
        if (it == psrIdToName.end())
            throw std::runtime_error("STR requested PSR index of " + boost::lexical_cast<std::string>(index) + " but no PSR exists by that id.");
        auto nameIt = psrNameToRecord.find(it->second);
        if (nameIt == psrNameToRecord.end())
            throw std::runtime_error("STR requested PSR index of " + boost::lexical_cast<std::string>(index) + " but no PSR exists by that id.");
        return nameIt->second.first->PSR_INDX;
    }

    void clear()
    {
        psrIdToName.clear();
        psrNameToRecord.clear();
    }
};

typedef boost::multi_index_container<
  stdf::Reader::record_ptr_type,
  boost::multi_index::indexed_by<
    boost::multi_index::random_access<>,  // keep insertion order
    boost::multi_index::ordered_unique<boost::multi_index::identity<stdf::Reader::record_ptr_type>, DTR_GDR_compare>
  >
> dtr_gdr_vector_type;

struct TouchdownPiece
{
    // Store the max number of tests seen per touchdown for reserve()
    static size_t MaxTestsCount;

    TouchdownPiece(file_context & ctx) : 
        fileContext(ctx),lowHighSites(), lowHighIDs(), initialized(false,false), files(), pir_prr_bySite(),
        otherRecordsBuffer(), otherRecordsMap()
    {
        files.insert(&fileContext);
        otherRecordsMap.reserve(MaxTestsCount);
    }
    file_context & fileContext;
    std::pair<unsigned,unsigned> lowHighSites, lowHighIDs;
    std::pair<bool,bool> initialized;
    std::set<file_context*> files;

    // list of PIRs - sorted ascending site
    // list of data records (DTR, FTR, etc) - sorting doesn't matter
    // list of PRRs - sorted ascending site

    // map of the PIR/PRR pairs for each site
    typedef std::pair<stdf::Reader::record_ptr_type,stdf::Reader::record_ptr_type> record_pair_type;
    std::map<unsigned, record_pair_type> pir_prr_bySite;

    std::vector<stdf::Reader::record_ptr_type> otherRecordsBuffer;


    struct DataStruct
    {
        unsigned testNumKey;
        // data records (FTR, PTR, MPR) are sorted by site and type:
        std::set<stdf::Reader::record_ptr_type, PT_FT_MPR_compare> data_records;
        // DTRs/GDRs sorted by order seen, with duplicates removed:
        dtr_gdr_vector_type generic_records;

        void Write(LTXC::STDFv4::Writer & writer) const
        {
            // Write DTR/GDRs first
            for(const stdf::Reader::record_ptr_type & rec : generic_records)
            {
                writer.Write(*rec);
            }

            // Write FTR/PTR/MPRs next
            for(const stdf::Reader::record_ptr_type & rec : data_records)
            {
                writer.Write(*rec);
            }
        }
    };

    // Appends a single FTR/MPR/PTR and associated DTR/GDRs to the map
    struct AppendToDataStruct
    {
        AppendToDataStruct(stdf::Reader::record_ptr_type rec, const std::vector<stdf::Reader::record_ptr_type> & other) :
            rec(rec), other(other)
        {
        }

        void operator()(DataStruct & data) const
        {
            data.data_records.insert(rec); // insert the data record
            std::copy(other.begin(), other.end(), std::back_inserter(data.generic_records)); // append the GDR/DTRs, duplicates automatically removed
        }

        stdf::Reader::record_ptr_type rec;
        const std::vector<stdf::Reader::record_ptr_type> & other;
    };

    // Append multiple FTR/MPR/PTRs and associated DTR/GDRs to the map
    struct AppendToDataStructData
    {
        AppendToDataStructData(const DataStruct & odata) :
            odata(odata)
        {
        }

        void operator()(DataStruct & data) const
        {
            data.data_records.insert(odata.data_records.begin(), odata.data_records.end());
            std::copy(odata.generic_records.begin(), odata.generic_records.end(), std::back_inserter(data.generic_records)); // inserts using .push_back
        }

        const DataStruct & odata;
    };

    struct test_num_key {};
    // Multi index structure - keeps order of insertion, but acts like a set
    typedef boost::multi_index_container<
      DataStruct,
      boost::multi_index::indexed_by<
        boost::multi_index::random_access<>,  // keep insertion order - like a std::vector
        // keyed by test_number, like a map, one per key - using above AppendTo* structs to add do the data
        boost::multi_index::ordered_unique<boost::multi_index::tag<test_num_key>, BOOST_MULTI_INDEX_MEMBER(DataStruct, unsigned, testNumKey) >
      >
    > other_record_map_type;
    typedef other_record_map_type::index<test_num_key>::type::iterator orm_test_num_iterator;

    // Map to store non-PIR/PRR records grouped by test_num, sorted by order parsed
    other_record_map_type otherRecordsMap;

    // prereq: rec is a PIR
    void pushPIR(stdf::Reader::record_ptr_type rec)
    {
        unsigned site = Calculate1024Site(rec->Get<stdf::PIR_struct>());
        pir_prr_bySite[site].first = rec;

        if ( site < lowHighSites.first || !initialized.first)
            lowHighSites.first = site;
        if ( site > lowHighSites.second || !initialized.first)
            lowHighSites.second = site;
        // keep track of the fact we set the low/high values for SITEs
        initialized.first = true;
    }

    // prereq: rec is not a PIR/PRR
    // can be: DTR, PTR, FTR, STR, MPR, GDR
    void push(PSRContext & psrCtx, stdf::Reader::record_ptr_type recPtr)
    {
        stdf::Record::TYPES type = recPtr->Type();
        unsigned test_num = 0;
        switch ( type )
        {
        case stdf::Record::DTR:
        case stdf::Record::GDR:
            otherRecordsBuffer.push_back(recPtr);
            return;
        
        case stdf::Record::PTR:
            test_num = recPtr->Get<stdf::PTR_struct>().TEST_NUM;
            break;
        case stdf::Record::FTR:
            test_num = recPtr->Get<stdf::FTR_struct>().TEST_NUM;
            break;
        case stdf::Record::MPR:
            test_num = recPtr->Get<stdf::MPR_struct>().TEST_NUM;
            break;
        case stdf::Record::STR:
            test_num = recPtr->Get<stdf::STR_struct>().TEST_NUM;
            break;

        case stdf::Record::PSR:
            psrCtx.indexPsr(recPtr);
            return;

        default:
            throw std::runtime_error(std::string("Expected PTR, FTR, MPR, PSR, STR, DTR, or GDR, saw ") + RecordTypeName(recPtr->Type()));
        }

        orm_test_num_iterator it = otherRecordsMap.get<test_num_key>().find(test_num);
        if (it == otherRecordsMap.get<test_num_key>().end())
        { 
            DataStruct data;
            data.testNumKey = test_num;
            data.data_records.insert(recPtr);
            std::copy(otherRecordsBuffer.begin(), otherRecordsBuffer.end(), std::back_inserter(data.generic_records));
            otherRecordsMap.push_back(data);

            size_t count = otherRecordsMap.size();
            if ( count > MaxTestsCount )
                MaxTestsCount = count;
        }
        else
        {
            otherRecordsMap.get<test_num_key>().modify(it, AppendToDataStruct(recPtr, otherRecordsBuffer));
        }
        otherRecordsBuffer.clear();
    }

    void push(const DataStruct & data)
    {
        orm_test_num_iterator it = otherRecordsMap.get<test_num_key>().find(data.testNumKey);
        if (it == otherRecordsMap.get<test_num_key>().end())
        { 
            otherRecordsMap.push_back(data);

            size_t count = otherRecordsMap.size();
            if ( count > MaxTestsCount )
                MaxTestsCount = count;
        }
        else
        {
            otherRecordsMap.get<test_num_key>().modify(it, AppendToDataStructData(data));
        }
        otherRecordsBuffer.clear();
    }

    // prereq: rec is a PRR
    void pushPRR(stdf::Reader::record_ptr_type recPtr)
    {
        const stdf::PRR_struct & rec = recPtr->Get<stdf::PRR_struct>();
        unsigned site = Calculate1024Site(rec);
        pir_prr_bySite[site].second = recPtr;

        // PART_ID is always an integer when output from unison, and should, for the sake
        // of merging touchdowns, be in ascending order.
        std::string part_id_str = rec.PART_ID;
        unsigned part_id = 0;
        std::stringstream(part_id_str) >> part_id;
        if ( part_id < lowHighIDs.first || !initialized.second)
            lowHighIDs.first = part_id;
        if ( part_id > lowHighIDs.second || !initialized.second)
            lowHighIDs.second = part_id;
        // keep track of the fact we set the low/high values for IDs
        initialized.second = true;
    }

    // Insert records from ot into this
    void merge(const TouchdownPiece & ot)
    {
        for(const auto& key : ot.pir_prr_bySite)
        {
            pushPIR(key.second.first); // PIR
            pushPRR(key.second.second); // PRR
        }
        for(const DataStruct & data : ot.otherRecordsMap)
        {
            push(data);
        }
        files.insert(&ot.fileContext);
    }

    bool intersect(const TouchdownPiece & ot) const
    {
        // this.lowID < ot.lowID < this.highID OR
        // ot.lowID < this.lowID < ot.highID
        return ((   lowHighIDs.first < ot.lowHighIDs.first &&
                 ot.lowHighIDs.first <    lowHighIDs.second) ||
                (ot.lowHighIDs.first <    lowHighIDs.first &&
                    lowHighIDs.first < ot.lowHighIDs.second));
    }

    bool followed_by(const TouchdownPiece & ot) const
    {
        if ( files.find(&ot.fileContext) == files.end() )
        {
            return ((lowHighIDs.second == ot.lowHighIDs.first - 1) && 
                    (lowHighSites.second < ot.lowHighSites.first));
        }
        return false;
    }

    // Write the PIRs, followed by the other records, followed by the PRRs
    // PIR and PRR's are sorted by site
    // The other records are ordered as they came in.
    // However, since the PART IDs and SITEs are ascending in each piece,
    // these will also be ordered by site.
    void write_to(PSRContext & psrCtx, LTXC::STDFv4::Writer & writer) const
    {
        // Write out any PSRs that were seen for this touchdown
        psrCtx.writePsrs(writer);

        for(auto const & key : pir_prr_bySite)
        {
            writer.Write(*key.second.first);
        }
        for(const DataStruct & data : otherRecordsMap)
        {
            data.Write(writer);
        }
        // output any leftover DTR/GDRs found at the end, omitting duplicates
        typedef std::set<stdf::Reader::record_ptr_type, DTR_GDR_compare> seen_set_type;
        seen_set_type seen;
        for(const stdf::Reader::record_ptr_type & rec : otherRecordsBuffer)
        {
            auto seenPair = seen.insert(rec);
            if (seenPair.second)
                writer.Write(*rec);
        }
        for(auto const & key : pir_prr_bySite)
        {
            writer.Write(*key.second.second);
        }
    }

    bool operator<(const TouchdownPiece & ot) const
    {
        return lowHighIDs.first < ot.lowHighIDs.first;
    }
};

size_t TouchdownPiece::MaxTestsCount = 1;

typedef std::shared_ptr<TouchdownPiece> touchdown_piece_ptr;
struct Touchdown_compare
{
    bool operator()( const touchdown_piece_ptr & lh, const touchdown_piece_ptr & rh ) const
    {
        if ( lh && rh )
            return *lh < *rh;
        return false;
    }
};

// This needs to be a STL set for now instead of a flat set because
// the logic that iterates over it is assuming the iterators will remain valid
// when entries are removed from it.
typedef std::set<touchdown_piece_ptr, Touchdown_compare> pieces_set;

struct MergeData
{
    MergeData(const po::variables_map & _options) 
        : options(_options)
        , writer()
        , files()
        , reference()
        , sites()
        , seenFirstPartId(false)
    {
    }
    po::variables_map options;
    stdf::Writer writer;
    boost::ptr_list<file_context> files;
    boost::ptr_list<file_context>::iterator reference;
    std::set<unsigned> sites;
    pieces_set pieces;
    PSRContext psrContext;
    bool seenFirstPartId;

    void clearPieces()
    {
        pieces.clear();
        psrContext.clear();
    }
};
typedef std::pair<boost::unordered_set<stdf::_u1>::iterator,bool> site_set_pair;

template<> void Merge::parse<stdf::Record::FAR>();
template<> void Merge::parse<stdf::Record::ATR>();
template<> void Merge::parse<stdf::Record::VUR>();
template<> void Merge::parse<stdf::Record::MIR>();
template<> void Merge::parse<stdf::Record::RDR>();
template<> void Merge::parse<stdf::Record::SDR>();
template<> void Merge::parse<stdf::Record::DTR>();
template<> void Merge::parse<stdf::Record::WCR>();

Merge::Merge(const po::variables_map & options) : _data()
{
    _data = std::make_shared<MergeData>(options);
}

Merge::~Merge()
{

}

MergeData & Merge::data()
{
    return *_data;
}

static void mergeInvalidMissingCount(stdf::_u4 & lh, stdf::_u4 rh)
{
    // If the new value is missing, keep the reference value
    if (rh == std::numeric_limits<stdf::_u4>::max())
        return;
    // If the reference value is missing, but the new isn't, replace it
    if (lh == std::numeric_limits<stdf::_u4>::max())
        lh = rh;
    // Otherwise, merge them
    else
        lh += rh;
}

void Merge::execute()
{
    if ( !data().options.count("input") )
        throw po::error("No input files specified");

    if ( !data().options.count("output") )
        throw po::error("No output file specified");

    fs::path outputFilename = fs::absolute(data().options["output"].as<string>());

    if ( !data().options.count("force") && fs::exists(outputFilename) )
        throw po::error("Output file already exists. --force to force.");
    if ( !fs::exists(outputFilename.parent_path()) || !fs::is_directory(outputFilename.parent_path()) )
        throw po::error("Output directory path does not exist: '" + outputFilename.parent_path().string() + "'");

    const vector<fs::path> & vec = data().options["input"].as< vector<fs::path> >();
    if ( vec.size() < 2 )
        throw po::error("Need at least two input files for merge");

    // Validate file list input
    boost::unordered_set<string> fileSet;
    fileSet.insert(outputFilename.string());
    typedef std::pair<boost::unordered_set<string>::iterator,bool> insert_ret_type;

    vector<fs::path>::const_iterator it = vec.begin(), end = vec.end();
    for ( ; it != end; ++it )
    {
        insert_ret_type inSet = fileSet.insert((*it).string());
        if ( !inSet.second )
        {
            if ( (*it) == outputFilename )
                throw po::error("Output filename matches an input filename: '" + (*it).string() + "'");
            else
                throw po::error("File listed more than once: '" + (*it).string() + "'");
        }
        try
        {
            data().files.push_back(new file_context(*it));
        }
        catch ( std::exception & e )
        {
            throw po::error(e.what() + string(": '") + (*it).string() + "'");
        }
    }
    data().writer.OpenStream(outputFilename.string());
    initialization();

    {
        boost::ptr_list<file_context>::iterator begin = data().files.begin(), end = data().files.end();
        if ( begin->peek()->Type() == stdf::Record::WIR)
        {
            // Expecting:
            // WIR -> execution -> WRR

            boost::ptr_list<file_context>::iterator refFile = begin, it;
            ++begin;

            stdf::Reader::record_ptr_type cur, refCur;
            while ( (refCur = refFile->peek()) && refCur->Type() == stdf::Record::WIR )
            {
                const stdf::WIR_struct & refWIR = refCur->Get<stdf::WIR_struct>();
                refFile->read();
                // Read in the matching WIR from the other files
                for (it = begin; it != end; ++it)
                {
                    cur = it->peek();
                    if ( cur->Type() != stdf::Record::WIR )
                        throw std::runtime_error(std::string("Expected WIR, saw ") + RecordTypeName(cur->Type()));

                    const stdf::WIR_struct & otherWIR = cur->Get<stdf::WIR_struct>();

                    // Verify that the data matches (except for the time)
                    if (otherWIR.HEAD_NUM != refWIR.HEAD_NUM ||
                        otherWIR.SITE_GRP != refWIR.SITE_GRP ||
                        otherWIR.WAFER_ID != refWIR.WAFER_ID )
                        throw std::runtime_error("WIR records do not match across files");

                    it->read();
                }

                // Write the WIR from the reference file
                data().writer.Write(refWIR);

                // Read records in between
                execution();

                // Expecting ending WRRs

                if ( (refCur = refFile->peek()) && refCur->Type() == stdf::Record::WRR )
                {
                    stdf::WRR_struct refWRR = refCur->Get<stdf::WRR_struct>();
                    refFile->read();

                    // Read in the matching WRR from the other files
                    for (it = begin; it != end; ++it)
                    {
                        cur = it->peek();
                        if ( cur->Type() != stdf::Record::WRR )
                            throw std::runtime_error(std::string("Expected WRR, saw ") + RecordTypeName(cur->Type()));

                        const stdf::WRR_struct & otherWRR = cur->Get<stdf::WRR_struct>();

                        // Verify the data matches, except for the counts/times
                        if (otherWRR.HEAD_NUM != refWRR.HEAD_NUM ||
                            otherWRR.SITE_GRP != refWRR.SITE_GRP ||
                            otherWRR.WAFER_ID != refWRR.WAFER_ID ||
                            otherWRR.FABWF_ID != refWRR.FABWF_ID ||
                            otherWRR.FRAME_ID != refWRR.FRAME_ID ||
                            otherWRR.MASK_ID  != refWRR.MASK_ID  ||
                            otherWRR.USR_DESC != refWRR.USR_DESC ||
                            otherWRR.EXC_DESC != refWRR.EXC_DESC )
                            throw std::runtime_error("WRR records do not match across files");

                        // Add counts to the reference counts
                        refWRR.PART_CNT += otherWRR.PART_CNT;
                        mergeInvalidMissingCount(refWRR.RTST_CNT, otherWRR.RTST_CNT);
                        mergeInvalidMissingCount(refWRR.ABRT_CNT, otherWRR.ABRT_CNT);
                        mergeInvalidMissingCount(refWRR.GOOD_CNT, otherWRR.GOOD_CNT);
                        mergeInvalidMissingCount(refWRR.FUNC_CNT, otherWRR.FUNC_CNT);

                        it->read();
                    }
                    // Write the WRR from the reference file with the count modifications
                    data().writer.Write(refWRR);

                }
                else
                    throw std::runtime_error(std::string("Expected WRR, saw ") + RecordTypeName(cur->Type()));
            }
            
        }
        else
            execution();
    }

    summary();
    cout << "Merge complete." << endl;
}

// Everything up to first PIR/WIR per file
void Merge::initialization()
{
    parse<stdf::Record::FAR>();
    parse<stdf::Record::ATR>();
    parse<stdf::Record::VUR>();
    parse<stdf::Record::MIR>();
    parse<stdf::Record::RDR>();
    parse<stdf::Record::SDR>();
    parse<stdf::Record::DTR>();

    // Read in all up to the first PIR or WIR
    {
        std::vector<stdf::Reader::record_ptr_type> PMR_list, PGR_list, others;

        {
            stdf::Reader::record_ptr_type cur;
            boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();

            typedef boost::unordered_set<unsigned> sites_type;
            sites_type sites;

            // Ignore duplicate DTR/GDRs during initialization
            typedef std::set<stdf::Reader::record_ptr_type, DTR_GDR_compare> seen_set_type;
            seen_set_type seen;

            for ( ; it != end; ++it )
            {
                file_context & ctx = *it;

                while ( (cur = ctx.peek()) &&
                    cur->Type() != stdf::Record::PIR && 
                    cur->Type() != stdf::Record::WIR && 
                    cur->Type() != stdf::Record::WCR )
                {
                    switch(cur->Type())
                    {
                    case stdf::Record::PMR:
                    {
                        unsigned site = Calculate1024Site(cur->Get<stdf::PMR_struct>());
                        ctx.sites().insert(site);
                        PMR_list.push_back(cur);
                        break;
                    }
                    case stdf::Record::PGR:
                    {
                        if ( it == data().reference )
                            PGR_list.push_back(cur);
                        break;
                    }
                    case stdf::Record::DTR:
                    case stdf::Record::GDR:
                    {
                        auto seenPair = seen.insert(cur);
                        if (seenPair.second)
                            others.push_back(cur);
                        break;
                    }
                    default:
                        std::stringstream strm; strm << "Unknown record of type " << cur->Type();
                        throw std::runtime_error(strm.str());
                    }

                    ctx.read();
                }

                // Verify that these sites are unique to this file
                {
                    sites_type::iterator it = ctx.sites().begin(), end = ctx.sites().end();
                    for ( ; it != end; ++it )
                    {
                        if ( sites.count(*it) != 0 )
                        {
                            std::stringstream strm;
                            strm << "Found multiple instances of site " << *it << " while parsing file " << ctx.path();
                            throw std::runtime_error(strm.str());
                        }
                    }

                    sites.insert(ctx.sites().begin(),end);
                }
            }
        }

        for (auto & rec : PMR_list)
            data().writer.Write(*rec);
        
        for (auto & rec : PGR_list)
            data().writer.Write(*rec);
        
        for (auto & rec : others)
            data().writer.Write(*rec);
    }
    parse<stdf::Record::WCR>();
}

// Logic:
// There are groups of records. They start with a set of PIR's and end with a matching set of PRRs
// Each of these groups is a 'TouchdownPiece' and belongs to an overall touchdown which may be multiple
// pieces from multiple modules.
bool Merge::ParseFileParts(file_context & ctx)
{
    bool done = true;
    auto & pieces = data().pieces;
    bool & seenFirstId = data().seenFirstPartId;
    auto & psrCtx = data().psrContext;

    touchdown_piece_ptr piecePtr = std::make_shared<TouchdownPiece>(boost::ref(ctx));
    TouchdownPiece & piece = *piecePtr;

    stdf::Reader::record_ptr_type cur;

    // Read in the PIRs, stuff them into the piece
    while ( (cur = ctx.peek()) && cur->Type() == stdf::Record::PIR )
    {
        done = false;
        piece.pushPIR(cur);
        ctx.read();
    }
    // If we saw no PIRs, we're done
    if (done)
        return done;

    // Read in the records up to the PRR/WRR
    while ( (cur = ctx.peek()) && cur->Type() != stdf::Record::PRR && cur->Type() != stdf::Record::WRR )
    {
        // Read and process the Pattern Sequence Record here
        switch(cur->Type())
        {
            case stdf::Record::PSR:
                psrCtx.indexPsr(cur);
                break;
            case stdf::Record::STR:
            {
                auto & str = cur->Get<stdf::STR_struct>();
                stdf::_u2 psrIndex = str.PSR_REF;
                stdf::_u2 newPsrIndex = psrCtx.getPsrIndex(psrIndex);
                auto ptr = std::make_shared<stdf::STR_struct>(str);
                ptr->PSR_REF = newPsrIndex;
                cur = ptr;
                piece.push(psrCtx, cur);
            }
            break;
            default:
                piece.push(psrCtx, cur);
                break;
        }
        ctx.read();
    }

    // Read in the PRRs
    while ( (cur = ctx.peek()) && cur->Type() == stdf::Record::PRR )
    {
        piece.pushPRR(cur);
        ctx.read();
    }
    // We've seen the first part ID, so report as much so the piece processor can work
    if ( !seenFirstId && piece.lowHighIDs.first == 1 )
        seenFirstId = true;

    // Insert the piece into the set, which sorts them by PART_ID
    pieces.insert(piecePtr);

    return done;
}

// Takes the pieces parsed above and combines any that:
//  Are ascending PART_ID and ascending SITE
// Requires that part IDs be contiguous in order to work. 
// The logic can not know what touchdowns things probably belong to if the part IDs are not contiguous

// Further, if multiple touchdowns are next to each other but the sites and part IDs ARE ascending,
// this code can not tell that they were separate touchdowns and will combine them
bool ProcessPieces(MergeData & data, LTXC::STDFv4::Writer & writer)
{
    auto & pieces = data.pieces;
    touchdown_piece_ptr cur;

    pieces_set::iterator it = pieces.begin(), end = pieces.end(), nextIt, curIt;
    curIt = end;
    for (; it != end; )
    {
        // Keep track of the next iterator so we can erase 'it' from the set when merging pieces
        nextIt = it;
        ++nextIt;
        touchdown_piece_ptr ptr = *it;
        TouchdownPiece & piece = *ptr;

        // Keep track of the current touchdown starting with the first
        if ( !cur )
        {
            curIt = it;
            cur = ptr;
        }
        else
        {
            // If the part IDs of the next record intersect with the record being processed (cur)
            // OR the sites continue to ascend between the pieces & the part IDs have no gap
            // merge the records

            if ( cur->intersect(piece) || cur->followed_by(piece) )
            {
                cur->merge(piece);
                pieces.erase(it);
            }
            // Otherwise, if the part IDs are contiguous but the sites are not ascending,
            // change the currently processed piece to the next
            else if ( cur->lowHighIDs.second == (piece.lowHighIDs.first - 1) )
            {
                // cur is done, go to the next touchdown
                cur->write_to(data.psrContext, writer);
                pieces.erase(curIt);
                curIt = it;
                cur = ptr;
            }
            // Otherwise, if the IDs were not contiguous, we need to wait for more pieces
            else
                return false;
        }
        it = nextIt;
    }
    // We hit the end of our pieces without running into non-contiguous IDs
    return true;
}

void Merge::execution()
{
    stdf::Reader::record_ptr_type cur;
    boost::ptr_list<file_context>::iterator it, begin = data().files.begin(), end = data().files.end();

    bool done = false;

    auto & ctx = data();
    auto & psrCtx = ctx.psrContext;
    bool & seenFirstId = ctx.seenFirstPartId;

    while (!done)
    {
        done = true;

        // Read in a piece from each module
        for(it = begin; it != end; ++it)
        {
            if (!ParseFileParts(*it))
            {
                done = false;
            }
        }
        // If ParseFileParts has seen ID 1, process
        if ( seenFirstId )
            ProcessPieces(ctx, ctx.writer);
        // Otherwise...
        // If we haven't seen ID 1 after the first round of reading
        // pieces from the modules, we won't see it
        // Either a module was not provided as one of the arguments, or something
        // went wrong in Unison
        else
            seenFirstId = true;
    }

    // Process anything left over.
    // If there are multiple pieces left after this, 
    // either a module was left out, or something went wrong.
    // We'll just output the rest of the pieces we see anyway.
    ProcessPieces(ctx, data().writer);

    for(const touchdown_piece_ptr & ptr : ctx.pieces)
    {
        ptr->write_to(psrCtx, data().writer);
    }
    ctx.clearPieces();
}

struct TSR_compare
{
    bool operator () (const stdf::Reader::record_ptr_type & lh, const stdf::Reader::record_ptr_type & rh) const
    {
        if ( lh && rh )
        {
            const stdf::TSR_struct & lhTsr = lh->Get<stdf::TSR_struct>();
            const stdf::TSR_struct & rhTsr = rh->Get<stdf::TSR_struct>();

            unsigned lhTest = lhTsr.TEST_NUM;
            unsigned rhTest = rhTsr.TEST_NUM;

            if ( lhTest == rhTest )
            {
                unsigned lhHead = lhTsr.HEAD_NUM;
                unsigned rhHead = rhTsr.HEAD_NUM;
                
                // This comparison should work Ok with 1024 sites
                // as the 1024 sites uses the head num then site 
                // num to calculate the site
                if (lhHead == rhHead)
                    return lhTsr.SITE_NUM < rhTsr.SITE_NUM;
                else
                    return lhHead < rhHead;
            }
            else
                return lhTest < rhTest;
        }
        return false;
    }
};

typedef std::pair<unsigned,stdf::Reader::record_ptr_type> rec_order_pair_type;

struct HBR_compare
{
    bool operator () (const rec_order_pair_type & lhp, const rec_order_pair_type & rhp) const
    {
        const stdf::Reader::record_ptr_type & lh = lhp.second;
        const stdf::Reader::record_ptr_type & rh = rhp.second;

        if ( lh && rh )
        {
            const stdf::HBR_struct & lhHbr = lh->Get<stdf::HBR_struct>();
            const stdf::HBR_struct & rhHbr = rh->Get<stdf::HBR_struct>();
            
            unsigned lhHead = lhHbr.HEAD_NUM;
            unsigned rhHead = rhHbr.HEAD_NUM;

            if ( lhHead == rhHead)
            {
                unsigned lhSite = lhHbr.SITE_NUM;
                unsigned rhSite = rhHbr.SITE_NUM;
                
                // This comparison should work Ok with 1024 sites
                // as the 1024 sites uses the head num then site 
                // num to calculate the site
                if (lhSite == rhSite)
                    return lhp.first < rhp.first;
                else
                    return lhSite < rhSite;
            }
            else
                return lhHead < rhHead;
        }
        return false;
    }
};

struct SBR_compare
{
    bool operator () (const rec_order_pair_type & lhp, const rec_order_pair_type & rhp) const
    {
        const stdf::Reader::record_ptr_type & lh = lhp.second;
        const stdf::Reader::record_ptr_type & rh = rhp.second;

        if ( lh && rh )
        {
            const stdf::SBR_struct & lhSbr = lh->Get<stdf::SBR_struct>();
            const stdf::SBR_struct & rhSbr = rh->Get<stdf::SBR_struct>();
            
            unsigned lhHead = lhSbr.HEAD_NUM;
            unsigned rhHead = rhSbr.HEAD_NUM;

            if ( lhHead == rhHead)
            {
                unsigned lhSite = lhSbr.SITE_NUM;
                unsigned rhSite = rhSbr.SITE_NUM;
                
                // This comparison should work Ok with 1024 sites
                // as the 1024 sites uses the head num then site 
                // num to calculate the site
                if (lhSite == rhSite)
                    return lhp.first < rhp.first;
                else
                    return lhSite < rhSite;
            }
            else
                return lhHead < rhHead;
        }
        return false;
    }
};

struct PCR_compare
{
    bool operator () (const stdf::Reader::record_ptr_type & lh, const stdf::Reader::record_ptr_type & rh) const
    {
        if ( lh && rh )
        {
            const stdf::PCR_struct & lhTsr = lh->Get<stdf::PCR_struct>();
            const stdf::PCR_struct & rhTsr = rh->Get<stdf::PCR_struct>();
            
            unsigned lhHead = lhTsr.HEAD_NUM;
            unsigned rhHead = rhTsr.HEAD_NUM;

            // This comparison should work Ok with 1024 sites
            // as the 1024 sites uses the head num then site 
            // num to calculate the site
            if ( lhHead == rhHead)
                return lhTsr.SITE_NUM < rhTsr.SITE_NUM;
            else
                return lhHead < rhHead;
        }
        return false;
    }
};


void Merge::summary()
{
    typedef std::map<unsigned,stdf::TSR_struct, std::less<unsigned> > TSR_summaries_type;
    typedef std::map<unsigned,stdf::HBR_struct, std::less<unsigned> > HBR_summaries_type;
    typedef std::map<std::string,stdf::SBR_struct> SBR_summaries_type;

    // Used to keep the order of the hardware/software bins from the reference file
    std::map<unsigned,unsigned> hbr_order;
    std::map<std::string,unsigned> sbr_order;

    std::vector<unsigned> hbr_summary_order;
    std::vector<std::string> sbr_summary_order;
    
    typedef std::set<stdf::Reader::record_ptr_type, TSR_compare> TSR_list_type;

    typedef std::set<rec_order_pair_type, HBR_compare> HBR_list_type;
    typedef std::set<rec_order_pair_type, SBR_compare> SBR_list_type;

    typedef std::set<stdf::Reader::record_ptr_type, PCR_compare> PCR_list_type;

    TSR_list_type tsr_records;
    HBR_list_type hbr_records;
    SBR_list_type sbr_records;
    PCR_list_type pcr_records;

    TSR_summaries_type tsr_summaries;
    HBR_summaries_type hbr_summaries;
    SBR_summaries_type sbr_summaries;

    stdf::PCR_struct pcr_summary;
    pcr_summary.SITE_NUM = pcr_summary.HEAD_NUM = 255;
    pcr_summary.RTST_CNT = std::numeric_limits<unsigned>::max();
    pcr_summary.ABRT_CNT = std::numeric_limits<unsigned>::max();
    pcr_summary.GOOD_CNT = std::numeric_limits<unsigned>::max();
    pcr_summary.FUNC_CNT = std::numeric_limits<unsigned>::max();
    
    std::pair<TSR_list_type::iterator,bool> tsr_ret;
    std::pair<HBR_list_type::iterator,bool> hbr_ret;
    std::pair<SBR_list_type::iterator,bool> sbr_ret;
    std::pair<PCR_list_type::iterator,bool> pcr_ret;

    stdf::Reader::record_ptr_type cur;
    boost::ptr_list<file_context>::iterator it, end = data().files.end();

    it = data().files.begin();
    for ( ; it != end; ++it )
    {
        unsigned order = 0;
        file_context & ctx = *it;
        while ( (cur = ctx.peek()) && cur->Type() != stdf::Record::MRR )
        {
            switch ( cur->Type() )
            {
            case stdf::Record::TSR:
                {
                    stdf::TSR_struct & ctsr = cur->Get<stdf::TSR_struct>();
                    unsigned test_num = ctsr.TEST_NUM;

                    TSR_summaries_type::iterator sumIt = tsr_summaries.lower_bound(test_num);

                    stdf::TSR_struct & sum = tsr_summaries[test_num];

                    tsr_ret = tsr_records.insert(cur);
                
                    if (sumIt == tsr_summaries.end() || tsr_summaries.key_comp()(test_num,sumIt->first))
                    {
                        sum = ctsr;
                        sum.SITE_NUM = sum.HEAD_NUM = 255;
                    }
                    else
                    {
                        if (!tsr_ret.second)
                        {
                            stdf::TSR_struct & stsr = (*tsr_ret.first)->Get<stdf::TSR_struct>();
                            
                            if (ctsr.EXEC_CNT != std::numeric_limits<unsigned>::max())
                            {
                                if (stsr.EXEC_CNT == std::numeric_limits<unsigned>::max())
                                    stsr.EXEC_CNT = ctsr.EXEC_CNT;
                                else
                                    stsr.EXEC_CNT += ctsr.EXEC_CNT;
                            }
                            if (ctsr.FAIL_CNT != std::numeric_limits<unsigned>::max())
                            {
                                if (stsr.FAIL_CNT == std::numeric_limits<unsigned>::max())
                                    stsr.FAIL_CNT = ctsr.FAIL_CNT;
                                else
                                    stsr.FAIL_CNT += ctsr.FAIL_CNT;
                            }
                            if (ctsr.ALRM_CNT != std::numeric_limits<unsigned>::max())
                            {
                                if (stsr.ALRM_CNT == std::numeric_limits<unsigned>::max())
                                    stsr.ALRM_CNT = ctsr.ALRM_CNT;
                                else
                                    stsr.ALRM_CNT += ctsr.ALRM_CNT;
                            }
    
                            if (!ctsr.OPT_FLAG.test(2))
                            {
                                if (!stsr.OPT_FLAG.test(2))
                                    stsr.TEST_TIM = (stsr.TEST_TIM + ctsr.TEST_TIM) / 2.0;
                                else
                                {
                                    stsr.OPT_FLAG.reset(2);
                                    stsr.TEST_TIM = ctsr.TEST_TIM;
                                }
                            }
    
                            if (!ctsr.OPT_FLAG.test(0))
                            {
                                if (!stsr.OPT_FLAG.test(0))
                                    stsr.TEST_MIN = std::min(stsr.TEST_MIN, ctsr.TEST_MIN);
                                else
                                {
                                    stsr.OPT_FLAG.reset(0);
                                    stsr.TEST_MIN = ctsr.TEST_MIN;
                                }
                            }
                            
                            if (!ctsr.OPT_FLAG.test(1))
                            {
                                if (!stsr.OPT_FLAG.test(1))
                                    stsr.TEST_MAX = std::min(stsr.TEST_MAX, ctsr.TEST_MAX);
                                else
                                {
                                    stsr.OPT_FLAG.reset(1);
                                    stsr.TEST_MAX = ctsr.TEST_MAX;
                                }
                            }
                            
                            if (!ctsr.OPT_FLAG.test(4))
                            {
                                if (!stsr.OPT_FLAG.test(4))
                                    stsr.TST_SUMS += ctsr.TST_SUMS;
                                else
                                {
                                    stsr.OPT_FLAG.reset(4);
                                    stsr.TST_SUMS = ctsr.TST_SUMS;
                                }
                            }
                            if (!ctsr.OPT_FLAG.test(5))
                            {
                                if (!stsr.OPT_FLAG.test(5))
                                    stsr.TST_SQRS += ctsr.TST_SQRS;
                                else
                                {
                                    stsr.OPT_FLAG.reset(5);
                                    stsr.TST_SQRS = ctsr.TST_SQRS;
                                }
                            }
                        }
                        // Summary
                        
                        if (ctsr.EXEC_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (sum.EXEC_CNT == std::numeric_limits<unsigned>::max())
                                sum.EXEC_CNT = ctsr.EXEC_CNT;
                            else
                                sum.EXEC_CNT += ctsr.EXEC_CNT;
                        }
                        if (ctsr.FAIL_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (sum.FAIL_CNT == std::numeric_limits<unsigned>::max())
                                sum.FAIL_CNT = ctsr.FAIL_CNT;
                            else
                                sum.FAIL_CNT += ctsr.FAIL_CNT;
                        }
                        if (ctsr.ALRM_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (sum.ALRM_CNT == std::numeric_limits<unsigned>::max())
                                sum.ALRM_CNT = ctsr.ALRM_CNT;
                            else
                                sum.ALRM_CNT += ctsr.ALRM_CNT;
                        }

                        if (!ctsr.OPT_FLAG.test(2))
                        {
                            if (!sum.OPT_FLAG.test(2))
                                sum.TEST_TIM = (sum.TEST_TIM + ctsr.TEST_TIM) / 2.0;
                            else
                            {
                                sum.OPT_FLAG.reset(2);
                                sum.TEST_TIM = ctsr.TEST_TIM;
                            }
                        }

                        if (!ctsr.OPT_FLAG.test(0))
                        {
                            if (!sum.OPT_FLAG.test(0))
                                sum.TEST_MIN = std::min(sum.TEST_MIN, ctsr.TEST_MIN);
                            else
                            {
                                sum.OPT_FLAG.reset(0);
                                sum.TEST_MIN = ctsr.TEST_MIN;
                            }
                        }
                        
                        if (!ctsr.OPT_FLAG.test(1))
                        {
                            if (!sum.OPT_FLAG.test(1))
                                sum.TEST_MAX = std::min(sum.TEST_MAX, ctsr.TEST_MAX);
                            else
                            {
                                sum.OPT_FLAG.reset(1);
                                sum.TEST_MAX = ctsr.TEST_MAX;
                            }
                        }
                        
                        if (!ctsr.OPT_FLAG.test(4))
                        {
                            if (!sum.OPT_FLAG.test(4))
                                sum.TST_SUMS += ctsr.TST_SUMS;
                            else
                            {
                                sum.OPT_FLAG.reset(4);
                                sum.TST_SUMS = ctsr.TST_SUMS;
                            }
                        }
                        if (!ctsr.OPT_FLAG.test(5))
                        {
                            if (!sum.OPT_FLAG.test(5))
                                sum.TST_SQRS += ctsr.TST_SQRS;
                            else
                            {
                                sum.OPT_FLAG.reset(5);
                                sum.TST_SQRS = ctsr.TST_SQRS;
                            }
                        }
                    }
                }
                break;
            case stdf::Record::HBR:
                {
                    stdf::HBR_struct & chbr = cur->Get<stdf::HBR_struct>();
                    unsigned bin_num = chbr.HBIN_NUM;

                    HBR_summaries_type::iterator sumIt = hbr_summaries.lower_bound(bin_num);

                    std::map<unsigned,unsigned>::iterator odr = hbr_order.find(bin_num);

                    unsigned tmpOrder = order;
                    if (odr != hbr_order.end())
                        tmpOrder = odr->second;
                    else
                        hbr_order[bin_num] = order;
                    
                    hbr_ret = hbr_records.insert(std::make_pair(tmpOrder,cur));
                    order++;

                    if (sumIt == hbr_summaries.end() || hbr_summaries.key_comp()(bin_num,sumIt->first))
                    {
                        hbr_summary_order.push_back(bin_num);
                        stdf::HBR_struct sum = chbr;
                        sum.SITE_NUM = sum.HEAD_NUM = 255;
                        hbr_summaries.insert(sumIt, HBR_summaries_type::value_type(bin_num,sum));
                    }
                    else
                    {
                        stdf::HBR_struct & sum = sumIt->second;
                        if (!hbr_ret.second)
                        {
                            stdf::HBR_struct & shbr = (*hbr_ret.first).second->Get<stdf::HBR_struct>();
                            shbr.HBIN_CNT += chbr.HBIN_CNT;
                        }
                        sum.HBIN_CNT += chbr.HBIN_CNT;
                    }
                }
                break;
            case stdf::Record::SBR:
                {
                    stdf::SBR_struct & csbr = cur->Get<stdf::SBR_struct>();
                    auto sbin_nam = csbr.SBIN_NAM;

                    SBR_summaries_type::iterator sumIt = sbr_summaries.lower_bound(sbin_nam);

                    auto odr = sbr_order.find(sbin_nam);

                    unsigned tmpOrder = order;
                    if (odr != sbr_order.end())
                        tmpOrder = odr->second;
                    else
                        sbr_order[sbin_nam] = order;
                    
                    sbr_ret = sbr_records.insert(std::make_pair(tmpOrder,cur));
                    order++;

                    if (sumIt == sbr_summaries.end() || sbr_summaries.key_comp()(sbin_nam,sumIt->first))
                    {
                        sbr_summary_order.push_back(sbin_nam);
                        stdf::SBR_struct sum = csbr;
                        sum.SITE_NUM = sum.HEAD_NUM = 255;
                        sbr_summaries.insert(sumIt, SBR_summaries_type::value_type(sbin_nam,sum));
                    }
                    else
                    {
                        stdf::SBR_struct & sum = sumIt->second;
                        if (!sbr_ret.second)
                        {
                            stdf::SBR_struct & ssbr = (*sbr_ret.first).second->Get<stdf::SBR_struct>();
                            ssbr.SBIN_CNT += csbr.SBIN_CNT;
                        }
                        sum.SBIN_CNT += csbr.SBIN_CNT;
                    }
                }
                break;
            case stdf::Record::PCR:
                {
                    stdf::PCR_struct & cpcr = cur->Get<stdf::PCR_struct>();
                
                    pcr_ret = pcr_records.insert(cur);
                
                    if (!pcr_ret.second)
                    {
                        stdf::PCR_struct & spcr = (*pcr_ret.first)->Get<stdf::PCR_struct>();
                        
                        spcr.PART_CNT += cpcr.PART_CNT;
                        
                        if (cpcr.RTST_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (spcr.RTST_CNT != std::numeric_limits<unsigned>::max())
                                spcr.RTST_CNT += cpcr.RTST_CNT;
                            else
                                spcr.RTST_CNT = cpcr.RTST_CNT;
                        }
                        if (cpcr.ABRT_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (spcr.ABRT_CNT != std::numeric_limits<unsigned>::max())
                                spcr.ABRT_CNT += cpcr.ABRT_CNT;
                            else
                                spcr.ABRT_CNT = cpcr.ABRT_CNT;
                        }
                        if (cpcr.GOOD_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (spcr.GOOD_CNT != std::numeric_limits<unsigned>::max())
                                spcr.GOOD_CNT += cpcr.GOOD_CNT;
                            else
                                spcr.GOOD_CNT = cpcr.GOOD_CNT;
                        }
                        if (cpcr.FUNC_CNT != std::numeric_limits<unsigned>::max())
                        {
                            if (spcr.FUNC_CNT != std::numeric_limits<unsigned>::max())
                                spcr.FUNC_CNT += cpcr.FUNC_CNT;
                            else
                                spcr.FUNC_CNT = cpcr.FUNC_CNT;
                        }

                    }

                    pcr_summary.PART_CNT += cpcr.PART_CNT;
                    
                    if (cpcr.RTST_CNT != std::numeric_limits<unsigned>::max())
                    {
                        if (pcr_summary.RTST_CNT != std::numeric_limits<unsigned>::max())
                            pcr_summary.RTST_CNT += cpcr.RTST_CNT;
                        else
                            pcr_summary.RTST_CNT = cpcr.RTST_CNT;
                    }
                    if (cpcr.ABRT_CNT != std::numeric_limits<unsigned>::max())
                    {
                        if (pcr_summary.ABRT_CNT != std::numeric_limits<unsigned>::max())
                            pcr_summary.ABRT_CNT += cpcr.ABRT_CNT;
                        else
                            pcr_summary.ABRT_CNT = cpcr.ABRT_CNT;
                    }
                    if (cpcr.GOOD_CNT != std::numeric_limits<unsigned>::max())
                    {
                        if (pcr_summary.GOOD_CNT != std::numeric_limits<unsigned>::max())
                            pcr_summary.GOOD_CNT += cpcr.GOOD_CNT;
                        else
                            pcr_summary.GOOD_CNT = cpcr.GOOD_CNT;
                    }
                    if (cpcr.FUNC_CNT != std::numeric_limits<unsigned>::max())
                    {
                        if (pcr_summary.FUNC_CNT != std::numeric_limits<unsigned>::max())
                            pcr_summary.FUNC_CNT += cpcr.FUNC_CNT;
                        else
                            pcr_summary.FUNC_CNT = cpcr.FUNC_CNT;
                    }
                }
                break;
            default:
                throw std::runtime_error(std::string("Expected TSR, HBR, SBR, or PCR, saw ") + RecordTypeName(cur->Type()));
            }

            ctx.read();
        }
    }

    {
        {
            TSR_list_type::iterator it = tsr_records.begin(), end = tsr_records.end();
            for(; it != end; ++it)
            {
                stdf::Reader::record_ptr_type rec = *it;
                stdf::TSR_struct & cur = rec.get()->Get<stdf::TSR_struct>();
                // If we see a summary record from the file that were processed normally,
                // replace the generated summary record, especially if there was no
                // generated summary record due to only having summaries
                if ( cur.HEAD_NUM == 255 )
                    tsr_summaries[cur.TEST_NUM] = cur;
                else
                    data().writer.Write(cur);
            }
        }

        {
            TSR_summaries_type::iterator it = tsr_summaries.begin(), end = tsr_summaries.end();
            for(; it != end; ++it)
                data().writer.Write(it->second);
        }
    }

    {
        {
            HBR_list_type::iterator it = hbr_records.begin(), end = hbr_records.end();
            for(; it != end; ++it)
            {
                stdf::Reader::record_ptr_type rec = it->second;
                stdf::HBR_struct & cur = rec.get()->Get<stdf::HBR_struct>();
                // If we see a summary record from the file that were processed normally,
                // replace the generated summary record, especially if there was no
                // generated summary record due to only having summaries
                if ( cur.HEAD_NUM == 255 )
                    hbr_summaries[cur.HBIN_NUM] = cur;
                else
                    data().writer.Write(cur);
            }
        }

        {
            std::vector<unsigned>::iterator it = hbr_summary_order.begin(), end = hbr_summary_order.end();
            for(; it != end; ++it)
                data().writer.Write(hbr_summaries[*it]);
        }
    }

    {
        {
            SBR_list_type::iterator it = sbr_records.begin(), end = sbr_records.end();
            for(; it != end; ++it)
            {
                stdf::Reader::record_ptr_type rec = it->second;
                stdf::SBR_struct & cur = rec.get()->Get<stdf::SBR_struct>();
                // If we see a summary record from the file that were processed normally,
                // replace the generated summary record, especially if there was no
                // generated summary record due to only having summaries
                if ( cur.HEAD_NUM == 255 )
                    sbr_summaries[cur.SBIN_NAM] = cur;
                else
                    data().writer.Write(cur);
            }
        }

        {
            std::vector<std::string>::iterator it = sbr_summary_order.begin(), end = sbr_summary_order.end();
            for(; it != end; ++it)
                data().writer.Write(sbr_summaries[*it]);
        }
    }

    {
        {
            PCR_list_type::iterator it = pcr_records.begin(), end = pcr_records.end();
            for(; it != end; ++it)
            {
                stdf::Reader::record_ptr_type rec = *it;
                stdf::PCR_struct & cur = rec.get()->Get<stdf::PCR_struct>();
                // If we see a summary record from the file that were processed normally,
                // replace the generated summary record, especially if there was no
                // generated summary record due to only having summaries
                if ( cur.HEAD_NUM == 255 )
                    pcr_summary = cur;
                else
                    data().writer.Write(cur);
            }
        }

        data().writer.Write(pcr_summary);
    }
    
    {
        unsigned finish_t = 0;
        stdf::Reader::record_ptr_type latest;

        it = data().files.begin();
        for ( ; it != end; ++it )
        {
            file_context & ctx = *it;
            if ( (cur = ctx.peek()) && cur->Type() == stdf::Record::MRR )
            {
                unsigned cur_finish_t = cur->Get<stdf::MRR_struct>().FINISH_T;
                if ( !latest || cur_finish_t > finish_t )
                {
                    latest = cur;
                    finish_t = cur_finish_t;
                }
                ctx.read();
            }
        }
        if ( latest )
            data().writer.Write(*latest);
        else
            throw std::runtime_error("Expected MRR got none");
    }

    it = data().files.begin();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;
        if ( !ctx.eof() )
            throw std::runtime_error("Unexpected records after MRR");
    }
}

template<>
void Merge::parse<stdf::Record::FAR>()
{
    stdf::FAR_struct far;
    data().writer.Write(far);
}

template<>
void Merge::parse<stdf::Record::ATR>()
{
    stdf::Reader::record_ptr_type cur;

    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;

        while ( (cur = ctx.peek()) && cur->Type() == stdf::Record::ATR )
        {
            data().writer.Write(*cur);
            ctx.read();
        }
    }
}

// Read all VUR records if there are any, write out the first one seen, ignore the rest.
template<>
void Merge::parse<stdf::Record::VUR>()
{
    stdf::Reader::record_ptr_type cur;

    bool writeOnce = true;
    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;

        while ( (cur = ctx.peek()) && cur->Type() == stdf::Record::VUR )
        {
            if (writeOnce)
                data().writer.Write(*cur);
            ctx.read();
            writeOnce = false;
        }
    }
}


bool compare_MIR(const stdf::MIR_struct & ref, const stdf::MIR_struct & mir)
{
    return(
        ref.STAT_NUM == mir.STAT_NUM &&
        ref.MODE_COD == mir.MODE_COD &&
        ref.RTST_COD == mir.RTST_COD &&
        ref.PROT_COD == mir.PROT_COD &&
        ref.BURN_TIM == mir.BURN_TIM &&
        ref.CMOD_COD == mir.CMOD_COD &&
        ref.LOT_ID  .compare(mir.LOT_ID  ) == 0 &&
        ref.PART_TYP.compare(mir.PART_TYP) == 0 &&
        //ref.NODE_NAM.compare(mir.NODE_NAM) == 0 && // Node name will be different between IMA systems
        ref.TSTR_TYP.compare(mir.TSTR_TYP) == 0 &&
        ref.JOB_NAM .compare(mir.JOB_NAM ) == 0 &&
        ref.JOB_REV .compare(mir.JOB_REV ) == 0 &&
        ref.SBLOT_ID.compare(mir.SBLOT_ID) == 0 &&
        ref.OPER_NAM.compare(mir.OPER_NAM) == 0 &&
        ref.EXEC_TYP.compare(mir.EXEC_TYP) == 0 &&
        ref.EXEC_VER.compare(mir.EXEC_VER) == 0 &&
        ref.TEST_COD.compare(mir.TEST_COD) == 0 &&
        ref.TST_TEMP.compare(mir.TST_TEMP) == 0 &&
        ref.USER_TXT.compare(mir.USER_TXT) == 0 &&
        ref.AUX_FILE.compare(mir.AUX_FILE) == 0 &&
        ref.PKG_TYP .compare(mir.PKG_TYP ) == 0 &&
        ref.FAMLY_ID.compare(mir.FAMLY_ID) == 0 &&
        ref.DATE_COD.compare(mir.DATE_COD) == 0 &&
        ref.FACIL_ID.compare(mir.FACIL_ID) == 0 &&
        ref.FLOOR_ID.compare(mir.FLOOR_ID) == 0 &&
        ref.PROC_ID .compare(mir.PROC_ID ) == 0 &&
        ref.OPER_FRQ.compare(mir.OPER_FRQ) == 0 &&
        ref.SPEC_NAM.compare(mir.SPEC_NAM) == 0 &&
        ref.SPEC_VER.compare(mir.SPEC_VER) == 0 &&
        ref.FLOW_ID .compare(mir.FLOW_ID ) == 0 &&
        ref.SETUP_ID.compare(mir.SETUP_ID) == 0 &&
        ref.DSGN_REV.compare(mir.DSGN_REV) == 0 &&
        ref.ENG_ID  .compare(mir.ENG_ID  ) == 0 &&
        ref.ROM_COD .compare(mir.ROM_COD ) == 0 &&
        ref.SERL_NUM.compare(mir.SERL_NUM) == 0 &&
        ref.SUPR_NAM.compare(mir.SUPR_NAM) == 0
        );

}

template<>
void Merge::parse<stdf::Record::MIR>()
{
    stdf::Reader::record_ptr_type cur;

    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();

    stdf::Reader::record_ptr_type _refmir;

    bool init = false;
    stdf::_u4 start_t_min = 0,start_t_max = 0;
    stdf::_u4 setup_t_min = 0,setup_t_max = 0;

    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;

        if ( (cur = ctx.peek()) && cur->Type() == stdf::Record::MIR )
        {
            stdf::MIR_struct & cm = cur->Get<stdf::MIR_struct>();
            stdf::_u4 start_t = cm.START_T;
            stdf::_u4 setup_t = cm.SETUP_T;

            if ( !init )
            {
                start_t_min = start_t_max = start_t;
                setup_t_min = setup_t_max = setup_t;
                data().reference = it;
                _refmir = cur;
                init = true;
            }
            else
            {
                if ( start_t < start_t_min )
                {
                    data().reference = it;
                    _refmir = cur;
                    start_t_min = start_t;
                }
                else if ( start_t > start_t_max )
                    start_t_max = start_t;

                if ( setup_t < setup_t_min )
                    setup_t_min = setup_t;
                else if ( setup_t > setup_t_max )
                    setup_t_max = setup_t;
            }

            if ( _refmir && !compare_MIR(_refmir->Get<stdf::MIR_struct>(),cm) )
            {
                cerr << "MIRs differ between " << (*data().reference).path() << " and " << (*it).path() << endl;
            }

            ctx.read();
        }
        else if ( cur )
            throw std::runtime_error("In file " + (*it).path().string() + ": expected MIR record but got " + RecordTypeName(cur->Type()));
        else
            throw std::runtime_error("In file " + (*it).path().string() + ": expected MIR record but got eof");
    }

    if (_refmir)
        data().writer.Write(*_refmir);

    {
        // Put the reference file at the front of the list
        // This is for the summary records so the first one in the set is the reference version
        boost::ptr_list<file_context>::auto_type tmp = data().files.release(data().reference);
        data().files.push_front(tmp.release());
        data().reference = data().files.begin();
    }
    
}

template<>
void Merge::parse<stdf::Record::RDR>()
{
    stdf::Reader::record_ptr_type cur;

    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;
        if ( it == data().reference )
        {
            if ( (cur = ctx.peek()) && cur->Type() == stdf::Record::RDR )
            {
                data().writer.Write(*cur);
                ctx.read();
            }
        }
        else if ( !ctx.eof() )
        {
            ctx.skip(stdf::Record::RDR);
        }
    }
}

template<>
void Merge::parse<stdf::Record::WCR>()
{
    stdf::Reader::record_ptr_type cur;

    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;
        if ( it == data().reference )
        {
            if ( (cur = ctx.peek()) && cur->Type() == stdf::Record::WCR )
            {
                data().writer.Write(*cur);
                ctx.read();
            }
        }
        else if ( !ctx.eof() )
        {
            ctx.skip(stdf::Record::WCR);
        }
    }
}

template<>
void Merge::parse<stdf::Record::SDR>()
{
    stdf::Reader::record_ptr_type cur;

    typedef std::set<unsigned>::iterator set_iter;
    std::pair<set_iter,bool> ret;

    stdf::SDR_struct outSDR;

    boost::ptr_list<file_context>::iterator it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;

        if ( (cur = ctx.peek()) && cur->Type() == stdf::Record::SDR )
        {
            stdf::SDR_struct & cm = cur->Get<stdf::SDR_struct>();
            if ( it == data().reference )
            {
                outSDR.HEAD_NUM = cm.HEAD_NUM;
                outSDR.SITE_GRP = cm.SITE_GRP;
                outSDR.HAND_TYP = cm.HAND_TYP;
                outSDR.HAND_ID  = cm.HAND_ID;
                outSDR.CARD_TYP = cm.CARD_TYP;
                outSDR.CARD_ID  = cm.CARD_ID;
                outSDR.LOAD_TYP = cm.LOAD_TYP;
                outSDR.LOAD_ID  = cm.LOAD_ID;
                outSDR.DIB_TYP  = cm.DIB_TYP;
                outSDR.DIB_ID   = cm.DIB_ID;
                outSDR.CABL_TYP = cm.CABL_TYP;
                outSDR.CABL_ID  = cm.CABL_ID;
                outSDR.CONT_TYP = cm.CONT_TYP;
                outSDR.CONT_ID  = cm.CONT_ID;
                outSDR.LASR_TYP = cm.LASR_TYP;
                outSDR.LASR_ID  = cm.LASR_ID;
                outSDR.EXTR_TYP = cm.EXTR_TYP;
                outSDR.EXTR_ID  = cm.EXTR_ID;
            }

            stdf::_kxu1 & arr = cm.SITE_NUM;
            stdf::_kxu1::iterator sit = arr.begin(), end = arr.end();
            for ( ; sit != end; ++sit )
            {
                ret = data().sites.insert(*sit);
                // Was the site already added to the set? If so, fail
                if ( ret.second == false )
                {
                    std::stringstream strm;
                    strm << "Found multiple instances of site " << unsigned(*sit) << " while parsing file " << ctx.path();
                    throw std::runtime_error(strm.str());
                }
            }

            ctx.read();
        }
    }

    // Output SDR if we had fewer than 255 sites & max site was <= 255
    auto & sites = data().sites;
    if (sites.size() > 255)
        return;

    auto maxSite = std::max_element(sites.begin(), sites.end());
    if (maxSite == sites.end() || *maxSite > 255)
        return;

    outSDR.SITE_CNT = data().sites.size();

    set_iter site_it = sites.begin(), site_end = sites.end();
    outSDR.SITE_NUM.resize(sites.size());

    std::copy(site_it,site_end,outSDR.SITE_NUM.begin());

    data().writer.Write(outSDR);
}

// 1024 site support
// If DTRs seen matching the format:
// "{'TYPE':'ESC','HEAD_NUM':33,'SITE_OFFSET':512}"
// Grab unique ones, sort, and output
template<>
void Merge::parse<stdf::Record::DTR>()
{
    stdf::Reader::record_ptr_type cur;
    dtr_gdr_vector_type records;

    auto it = data().files.begin(), end = data().files.end();
    for ( ; it != end; ++it )
    {
        file_context & ctx = *it;

        while ( (cur = ctx.peek()) && (cur->Type() == stdf::Record::DTR || cur->Type() == stdf::Record::GDR) )
        {
            records.push_back(cur);
            ctx.read();
        }
    }

    for(const stdf::Reader::record_ptr_type & rec : records)
    {
        data().writer.Write(*rec);
    }
}
