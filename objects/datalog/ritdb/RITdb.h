#pragma once

#include <mutex>
#include <memory>
#include <ctime>
#include <type_traits>

#include <boost/optional.hpp> // use std::optional when available
#include <boost/utility/string_view.hpp>

#include "SQLiteCpp/Database.h"
#include "SQLiteCpp/Statement.h"
#include "SQLiteCpp/Transaction.h"

namespace LTXC { namespace RITdb {

    struct SequenceNumberGenerator
    {
        int64_t m_lastSequenceNumber {0};

        int64_t next()
        {
            auto ctime = time(0) * 1000000;
            if (m_lastSequenceNumber < ctime)
                m_lastSequenceNumber = ctime;
            else
                ++m_lastSequenceNumber;
            return m_lastSequenceNumber;
        }
    };

    class Writer
    {
        struct Database : SQLite::Database
        {
            Database(const char * filename, bool dropIfExists)
                : SQLite::Database{filename ? : ":memory:", SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE}
            {
                // If specified, we'll drop the existing table
                if (dropIfExists)
                    exec("DROP TABLE IF EXISTS ritdb1; VACUUM");

                // RITdb is specified as a single table with 6 columns
                // The value and value2 columns are optional
                exec(R"table(
                    CREATE TABLE IF NOT EXISTS ritdb1 (
                        sequence        INTEGER PRIMARY KEY,
                        entityID        INTEGER NOT NULL,
                        indexID         INTEGER NOT NULL,
                        name            TEXT NOT NULL,
                        value,
                        value2          TEXT
                    ))table");
                // See http://www.sqlite.org/pragma.html for a description of these
                exec("PRAGMA journal_mode=WAL");
                exec("PRAGMA locking_mode=EXCLUSIVE");
                exec("PRAGMA synchronous=NORMAL");
            }
        };
    public:
        Writer(const char * filename, bool dropIfExists = false)
            : m_db{filename, dropIfExists}
            , m_stmt{m_db, "INSERT INTO ritdb1 VALUES (?,?,?,?,?,?)" }
        {
            // If there was already a table, check for an existing sequence and eitity ID
            SQLite::Statement stmt { m_db, "select COUNT(*),MAX(sequence),MAX(entityID) from ritdb1"};
            
            if (stmt.executeStep() && stmt.getColumn(0).getInt64() != 0)
            {
                m_sequenceNumberGenerator.m_lastSequenceNumber = stmt.getColumn(1).getInt64();
                m_lastEntityID = stmt.getColumn(2).getInt64() + 1;
            }
        }

        // Commit when the writer goes away
        ~Writer() { if (m_tx) m_tx->commit(); }

        // Starts a transaction if there isn't one, inserts row
        // value null, value2 not null
        void writeValue2(int64_t entityId,
                   int64_t indexId,
                   boost::string_view const & name,
                   boost::string_view const & value2)
        {
            std::lock_guard<std::mutex> lock { m_mtx };
            if (!m_tx)
                m_tx.reset(new SQLite::Transaction{m_db});

            int64_t seq = m_sequenceNumberGenerator.next();
            m_stmt.reset();
            m_stmt.bind(1, seq);
            m_stmt.bind(2, entityId);
            m_stmt.bind(3, indexId);
            m_stmt.bindNoCopy(4, name.data(), name.length());

            m_stmt.bind(5);

            bind(6, value2);

            m_stmt.exec();
            m_stmt.reset();
        }

        // Starts a transaction if there isn't one, inserts row
        // value not null, value2 may be null
        template<class T>
        void write(int64_t entityId,
                   int64_t indexId,
                   boost::string_view const & name,
                   T && value,
                   boost::optional<boost::string_view> const & value2)
        {
            std::lock_guard<std::mutex> lock { m_mtx };
            if (!m_tx)
                m_tx.reset(new SQLite::Transaction{m_db});

            int64_t seq = m_sequenceNumberGenerator.next();
            m_stmt.reset();
            m_stmt.bind(1, seq);
            m_stmt.bind(2, entityId);
            m_stmt.bind(3, indexId);
            m_stmt.bindNoCopy(4, name.data(), name.length());

            bind(5, value);

            if (value2)
                bind(6, *value2);
            else
                m_stmt.bind(6);

            m_stmt.exec();
            m_stmt.reset();
        }

        // Completes a transaction if there is one
        void commit()
        {
            std::lock_guard<std::mutex> lock { m_mtx };
            if (m_tx)
                m_tx->commit();
            m_tx.reset();
        }

        int64_t getLastEntityId() const { return m_lastEntityID; }
    private:
        std::mutex m_mtx;
        Database m_db;
        SQLite::Statement m_stmt;
        std::unique_ptr<SQLite::Transaction> m_tx;
        SequenceNumberGenerator m_sequenceNumberGenerator;
        int64_t m_lastEntityID {1};

        template< bool B, class T = void >
        using enable_if_t = typename std::enable_if<B,T>::type;

        template<class T>
        void bind(size_t idx, T && val)
        {
            m_stmt.bind(idx, val);
        }
        void bind(size_t idx, std::string const & val)
        {
            m_stmt.bindNoCopy(idx, val);
        }
        void bind(size_t idx, const char * val)
        {
            m_stmt.bindNoCopy(idx, val);
        }
        void bind(size_t idx, boost::string_view val)
        {
            m_stmt.bindNoCopy(idx, val.data(), val.length());
        }
    };

}}
