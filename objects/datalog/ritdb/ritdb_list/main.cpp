#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK("Production", "Development");

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <set>
#include <functional>

#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>
#include <boost/tokenizer.hpp>

#include "SQLiteCpp/Database.h"

namespace fs = boost::filesystem;
namespace po = boost::program_options;

enum class DisplayFormat
{
    CSV,
    Table
};

namespace
{
    struct Context
    {
        // Variable map from boost program_options
        po::variables_map vm;
        // Used for error messages. Set to the current input file:
        fs::path currentFile;
        // Display format chosen by the user
        DisplayFormat displayFmt = DisplayFormat::Table;

        // Columns chosen to be displayed
        std::vector<std::string> columns { "sequence", "entityID", "indexID", "name", "value", "value2" };

        // Vector of where clauses needed to construct the below two queries
        std::vector<std::string> whereClauses;
        // Function pointers used to bind any input values to the query (ie. fill in the '?'s in the queries)
        std::vector<std::function<void(SQLite::Statement &, int &)>> binders;

        // Base query used to get rows
        std::string selectQuery;
        // Query to get max column size for each column across all rows
        std::string lengthQuery;

        // Max length of each column, used for table output - empty otherwise
        std::array<size_t, 6> maxLengths {{}};

        // Where to output to
        std::ostream & ostrm = std::cout;

        // Space between columns in table format mode
        size_t spaceBetweenColumns = 2;
    };

    // Creates the queries from all the user inputs. Sets up the where clauses, etc.
    void createQueriesFromUserInput(Context & ctx);
    // Runs the queries.
    void processFiles(Context & ctx);
    // Displays data
    void displayRows(Context & ctx, SQLite::Statement & stmt);

    struct CommaSeparatedStrings
    {
        std::vector<std::string> values;
    };
    
    void validate(boost::any &v, std::vector<std::string> const &tokens, CommaSeparatedStrings*, int)
    {
        if (v.empty())
            v = boost::any(CommaSeparatedStrings());

        CommaSeparatedStrings *p = boost::any_cast<CommaSeparatedStrings>(&v);
        BOOST_ASSERT(p);
        boost::char_separator<char> sep(",");
        for(std::string const& t: tokens)
        {
            if (t.find(",")) 
            {
                boost::tokenizer<boost::char_separator<char> > tok(t, sep);
                std::copy(tok.begin(), tok.end(), 
                        std::back_inserter(p->values));
            }
            else
                p->values.push_back(t);
        }
    }

    struct CommaSeparatedInt64
    {
        std::vector<int64_t> values;
    };

    int64_t convert(const std::string& str)
    {
        if(!std::all_of(str.begin(), str.end(), ::isdigit))
            throw po::validation_error( boost::program_options::validation_error::invalid_option_value);
        return strtoll(str.c_str(), NULL, 10);
    }
    
    void validate(boost::any &v, std::vector<std::string> const &tokens, CommaSeparatedInt64*, int)
    {
        if (v.empty())
            v = boost::any(CommaSeparatedInt64());

        CommaSeparatedInt64 *p = boost::any_cast<CommaSeparatedInt64>(&v);
        BOOST_ASSERT(p);
        boost::char_separator<char> sep(",");
        for(std::string const& t: tokens)
        {
            if (t.find(","))
            {
                boost::tokenizer<boost::char_separator<char> > tok(t, sep);
                for (const auto &t : tok)
                    p->values.push_back(convert(t));
            }
            else
            {
                p->values.push_back(convert(t));
            }
        }
    }
}

int main(int argc, char * argv[])
{
    // Set up command line parser
    po::options_description desc("Available options");
    po::options_description hidden("Hidden options");
    
    desc.add_options()
        ("help,h", "produce help message")
        ("csv", "output as rows of comma separated values")
        ("remove", po::value<CommaSeparatedStrings>()->composing(), "list of columns not to display (sequence, entityid, indexid, name, value, value2), can be specified multiple times, as well as comma separated arguments")
        ("entityid", po::value<CommaSeparatedInt64>()->composing(), "only shows rows for the provided entity ids, can be specified multiple times, as well as comma separated arguments")
        ("name", po::value<CommaSeparatedStrings>()->composing(), "only shows rows with the provided name, can be specified multiple times, as well as comma separated arguments")
        ("entitytype", po::value<CommaSeparatedStrings>()->composing(), "filters entities by the ENTITY_TYPE value, can be specified multiple times, as well as comma separated arguments");
    hidden.add_options()
        ("input", po::value<fs::path>(), "input ritdb file")
        ("debug", "debug");

    po::positional_options_description p;
    p.add("input", -1);

    po::options_description cmdline_options;
    cmdline_options.add(desc).add(hidden);

    Context ctx {};
    auto & vm = ctx.vm;

    auto usage = [&desc](){
        std::cout << "ritdb_list - lists rows from a ritdb file\n"
                  << "Usage:\n"
                  << "  ritdb_list <options> file\n\n"
                  << desc << "\n"
                  << "Examples:\n"
                  << "  ritdb_list --remove sequence,value2 file.ritdb\n"
                  << "  ritdb_list --name ENTITY_TYPE --entityid 1,2 file.ritdb\n"
                  << "  ritdb_list --remove sequence --remove value2 file.ritdb\n"
                  << "  ritdb_list --name ENTITY_TYPE --entityid 1 --entityid 2 file.ritdb\n\n";

        };

    try
    {
        po::store(po::command_line_parser(argc, argv).options(cmdline_options).positional(p).run(), vm);
        po::notify(vm);

        if (vm.count("help"))
        {
            usage();
            return 0;
        }

        if (!vm.count("input"))
            throw po::error("No input file specified");

        if (vm.count("csv"))
            ctx.displayFmt = DisplayFormat::CSV;

        createQueriesFromUserInput(ctx);

        processFiles(ctx);
        return 0;
    }
    catch(po::multiple_occurrences & e)
    {
        usage();

        if (e.get_option_name() != "--input")
        {
            std::cerr << "Error: " << e.what() << "\n\n";
            return 1;
        }
        std::cerr << "Error: only one ritdb file may be specified\n\n";
    }
    catch (std::exception & e)
    {
        usage();
        std::cerr << "Error";
        if (!ctx.currentFile.empty())
            std::cerr << " while processing input file " << ctx.currentFile << ": ";
        else
            std::cerr << ": ";
        std::cerr << e.what() << "\n\n";
        return 1;
    }

    return 0;
}


// Implementation
namespace
{
    // Displays in CSV format
    // Escapes comma and double quotes
    // First line is the column names
    void displayCSV(Context & ctx, SQLite::Statement & stmt)
    {
        auto & ostrm = ctx.ostrm;
        auto & columns = ctx.columns;

        // First line, column names
        {
            bool first = true;
            for(auto & col : columns)
            {
                if (!first)
                    ostrm << ",";
                ostrm << boost::io::quoted(col);
                first = false;
            }
            ostrm << "\n";
        }
        // Rows
        while(stmt.executeStep())
        {
            for(int it = 0; it < stmt.getColumnCount(); ++it)
            {
                if (it != 0)
                    ostrm << ",";
                auto col = stmt.getColumn(it);

                if(col.isFloat())
                    ostrm << static_cast<double>(col.getDouble());
                ostrm << boost::io::quoted(col.getString());
            }
            ostrm << "\n";
        }
    }
    
    // Displays as a table
    // Calculated column widths earlier with a query (maxLengths / lengthQuery)
    void displayTable(Context & ctx, SQLite::Statement & stmt)
    {
        auto & ostrm = ctx.ostrm;
        auto & maxLengths = ctx.maxLengths;
        auto & columns = ctx.columns;

        size_t colCount = ctx.columns.size();
        size_t maxLineLen = 0;
        // Display header
        for(size_t it = 0; it < colCount; ++it)
        {
            size_t len = maxLengths[it]+ctx.spaceBetweenColumns;
            ostrm << std::setw(len) << std::left << columns[it];
            maxLineLen += len + ctx.spaceBetweenColumns;
        }
        // Header separator
        ostrm << "\n" << std::string(maxLineLen, '=') << "\n";
        // Rows
        while(stmt.executeStep())
        {
            for(int it = 0; it < stmt.getColumnCount(); ++it)
            {
                size_t len = maxLengths[it]+ctx.spaceBetweenColumns;
                auto col = stmt.getColumn(it);
                ostrm << std::setw(len) << std::left << col.getString();
            }
            ostrm << "\n";
        }
    }

    void displayRows(Context & ctx, SQLite::Statement & stmt)
    {
        switch(ctx.displayFmt)
        {
            case DisplayFormat::CSV: return displayCSV(ctx, stmt);
            case DisplayFormat::Table: return displayTable(ctx, stmt);
        }
    }
    void processFiles(Context & ctx)
    {
        auto & vm = ctx.vm;
        auto & selectQuery = ctx.selectQuery;
        auto & lengthQuery = ctx.lengthQuery;
        auto & binders = ctx.binders;
        auto & maxLengths = ctx.maxLengths;
        auto & currentFile = ctx.currentFile;
        auto & columns = ctx.columns;

        // If we want to support multiple files:
        //for(auto & file : vm["input"].as<std::vector<fs::path>>())
        auto & file = vm["input"].as<fs::path>();
        {
            currentFile = file;
            SQLite::Database db {file.string(), SQLite::OPEN_READONLY};

            if (!lengthQuery.empty())
            {
                SQLite::Statement stmt {db, lengthQuery};
                int index = 1;
                for(auto & binder : binders)
                    binder(stmt, index);

                if (stmt.executeStep())
                {
                    for(int it = 0; it < stmt.getColumnCount(); ++it)
                    {
                        maxLengths[it] = std::max(
                            static_cast<size_t>(stmt.getColumn(it).getInt64()),
                            columns[it].size());
                    }
                }
            }

            {
                SQLite::Statement stmt {db, selectQuery};
                
                int index = 1;
                for(auto & binder : binders)
                    binder(stmt, index);

                displayRows(ctx, stmt);
            }
        }
    }
    void createQueriesFromUserInput(Context & ctx)
    {
        auto & vm = ctx.vm;
        auto & columns = ctx.columns;
        auto & selectQuery = ctx.selectQuery;
        auto & lengthQuery = ctx.lengthQuery;
        auto & whereClauses = ctx.whereClauses;
        auto & binders = ctx.binders;

        selectQuery += "SELECT ";

        // If the user specified columns not to list, remove them from the columns vector above.
        if (vm.count("remove"))
        {
            auto & removeVec = vm["remove"].as<CommaSeparatedStrings>().values;
            std::set<std::string> columnsToRemove;
            // Transform all user input arguments to lower case:
            std::transform(removeVec.begin(), removeVec.end(), std::inserter(columnsToRemove, columnsToRemove.begin()), [](std::string str) {
                    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
                    return str;
                });

            columns.erase(std::remove_if(columns.begin(), columns.end(), [&columnsToRemove](std::string str){
                std::transform(str.begin(), str.end(), str.begin(), ::tolower);
                return columnsToRemove.count(str);
            }), columns.end());
        }

        // Add the columns to the select statement:
        {
            bool first = true;
            for(auto & col : columns)
            {
                if (!first)
                    selectQuery += ',';
                selectQuery += col;
                first = false;
            }
        }
        selectQuery += " FROM ritdb1";

        // Adds count ?'s to the passed in string, separated by ','
        auto addBindMarks = [](size_t count, std::string & str){
            for(size_t it = 0; it < count; ++it)
            {
                if (it != 0)
                    str += ",";
                str += "?";
            }
        };

        // If an entity id filter was specified:
        if (vm.count("entityid"))
        {
            std::string entityIdWhere;
            entityIdWhere = "entityID in (";
            auto count = vm["entityid"].as<CommaSeparatedInt64>().values.size();
            addBindMarks(count, entityIdWhere);
            entityIdWhere += ')';

            // Set up the lambda to bind the names in
            binders.emplace_back([&vm](SQLite::Statement & stmt, int & index){
                auto & eids = vm["entityid"].as<CommaSeparatedInt64>().values;
                for(int64_t eid : eids)
                    stmt.bind(index++, eid);
            });

            whereClauses.emplace_back(std::move(entityIdWhere));
        }

        // If a name filter was specified:
        if (vm.count("name"))
        {
            std::string nameWhere;
            nameWhere += "name in (";
            auto count = vm["name"].as<CommaSeparatedStrings>().values.size();
            addBindMarks(count, nameWhere);
            nameWhere += ')';

            // Set up the lambda to bind the names in
            binders.emplace_back([&vm](SQLite::Statement & stmt, int & index){
                auto & names = vm["name"].as<CommaSeparatedStrings>().values;
                for(auto & name : names)
                    stmt.bindNoCopy(index++, name);
            });

            whereClauses.emplace_back(std::move(nameWhere));
        }

        // If an entitytype filter is specified:
        if (vm.count("entitytype"))
        {
            std::string entityTypeQuery;
            entityTypeQuery = "entityid in (SELECT entityid FROM ritdb1 WHERE name='ENTITY_TYPE' and value in (";
            auto count = vm["entitytype"].as<CommaSeparatedStrings>().values.size();
            addBindMarks(count, entityTypeQuery);
            entityTypeQuery += "))";

            // Set up the lambda to bind the entity types in
            binders.emplace_back([&vm](SQLite::Statement & stmt, int & index){
                auto & types = vm["entitytype"].as<CommaSeparatedStrings>().values;
                for(auto & type : types)
                    stmt.bindNoCopy(index++, type);
            });

            whereClauses.emplace_back(std::move(entityTypeQuery));
        }

        if (!whereClauses.empty())
        {
            selectQuery += " WHERE ";
            bool first = true;
            for(auto & clause : whereClauses)
            {
                if (!first)
                    selectQuery += " AND ";
                selectQuery += clause;
                first = false;
            }
        }
        selectQuery += " ORDER BY sequence";

        // If we're not CSV, create the query for getting the max lengths of each column
        if (!vm.count("csv"))
        {
            lengthQuery = "SELECT ";
            {
                bool first = true;
                for (auto & col : columns)
                {
                    if (!first)
                        lengthQuery += ",";
                    lengthQuery += "MAX(LENGTH(";
                    lengthQuery += col;
                    lengthQuery += "))";
                    first = false; 
                }
            }
            lengthQuery += " FROM ritdb1";
            if (!whereClauses.empty())
            {
                lengthQuery += " WHERE ";
                bool first = true;
                for(auto & clause : whereClauses)
                {
                    if (!first)
                        lengthQuery += " AND ";
                    lengthQuery += clause;
                    first = false;
                }
            }
        }
    }
}
