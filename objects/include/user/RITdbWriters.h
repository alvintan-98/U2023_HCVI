#pragma once
#include "UnisonVars.h"
#include <cstring>
#include <ctime>
#include <memory>

namespace UTL
{
    // ***************************************************************************** 
    // RITdb classes

    /** @defgroup RITdbDatalogMethodAPIs RITdb Datalog Method APIs
    @ingroup DatalogSystem
        RITdb - Rich Interactive Test Database
    @{

    */

    class RITRows;
    /// Virtual base class for the RITdb writers.
    class RITWriterBase
    {
    public:
        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        RITWriterBase();
        RITWriterBase(const RITWriterBase& other) = delete;
        RITWriterBase& operator= (const RITWriterBase& other) = delete;
        virtual ~RITWriterBase() = 0;
        #endif

        /**
         * @brief Check the validity of the RITdb writer.
         * @details See documentation for the specific writers Valid function for details.
         * @return True if the writer is initialized and able to write RITdb data, false otherwise.
         */
        virtual bool Valid() const = 0;

        /**
         * @brief Returns the next available Entity ID for the writer.
         * @details
         * Each RITdb row contains an Entity ID column used to identify and organize the data.
         * This method provides a per-writer method of generating these entity ids.
         * @return -1 if !Valid(), an incrementing integer starting at 1 otherwise.
         */
        virtual int64_t GetNewEntityID() = 0;

        /**
         * @brief Generates and returns a universally unique identifier. 
         * @details
         * This method is built on top of boost::uuid.
         * A string will be returned similar to: 049eebfc-f44f-4351-98f6-937b23faad57
         */
        static std::string GetUuid();

        /**
         * @brief Returns a stringified version of the time using the local timezone.
         * @details
         * This method generates a string of the form "YYYY-MM-DDTHH:MM:SS"
         * The time is converted to localtime using the localtime_r system call.
         */
        static std::string GetLocalTime(time_t time);
        
        /**
         * @brief Returns a stringified version of the time using the UTC timezone.
         * @details
         * This method generates a string of the form "YYYY-MM-DDTHH:MM:SS"
         * The time is converted to localtime using the gmtime_r system call.
         */
        static std::string GetUTCTime(time_t time);

        /**
         * @brief A representation of a RITdb EntityID.
         * @details
         * This struct is used as the return type for GetEntityID.
         * It contains the Entity ID from method and a flag indicating
         * whether the Entity already existed with the passed in set of keys or not.
         */
        struct EntityID {
            int64_t m_val = -1;
            bool    m_isNew = false;
            /**
             * @return True if the Entity ID was newly allocated, false if the Entity ID already existed.
             */
            bool IsNew() const { return m_isNew; }

            /**
             * @return True if the Entity ID is valid and useable, false otherwise.
             */
            bool Valid() const { return m_val != -1; }

            /**
             * @brief Conversion operator from EntityID to int64_t.
             * @details
             * This operator allows for implicit conversion to int64_t which is the type used
             * by the Write* methods for writing a row to that entity.
             * @return The 64-bit integer value representing the Entity ID.
             */
            operator int64_t() const { return m_val; }
        };

        /**
         * @brief Maps a string and optional int64 value to a RITdb Entity ID.
         * @details 
         * This method searches a map for a @p name and optional int64 value (@p testNumber).
         * - If found, the Entity ID created for that name and value are returned.
         * The EntityID.IsNew() method will return false on the returned EntityID.
         * - If not found, a new EntityID is generated with the next available id value and
         * EntityID.IsNew() will return true on the returned EntityID.This EntityID is placed into
         * the map with the provided @p name and @p testNumber keys.
         * 
         * The behavior above can be modified if the @p replace parameter is set to true instead
         * of the default value of false. When @p replace is true, the map lookup is skipped and
         * a new EntityID is always generated and any existing EntityID in the map for the @p name
         * and @p testNumber provided.
         * 
         * The testNumber value is not intended to represent only a test number. It can represent
         * any additional modifier needed to identify a unique instance of an Entity such as a
         * test number, a site number, a pin index, etc.
         * 
         * @param name The Entity name, or other string used as a part of the map lookup key.
         * @param testNumber A 64-bit integer value used as part of the map lookup key.
         * @param replace If true, a new EntityID is always generated.
         */
        EntityID GetEntityID(const char * name, int64_t testNumber=-1, bool replace = false);

        /**
         * @brief Maps a string and two int32 values to a RITdb Entity ID.
         * @details 
         * This method searches a map for a @p name and two int32 values (@p testNumber).
         * - If found, the Entity ID created for that name and values are returned.
         * The EntityID.IsNew() method will return false on the returned EntityID.
         * - If not found, a new EntityID is generated with the next available id value and
         * EntityID.IsNew() will return true on the returned EntityID.This EntityID is placed into
         * the map with the provided @p name and @p testNumber keys.
         * 
         * The behavior above can be modified if the @p replace parameter is set to true instead
         * of the default value of false. When @p replace is true, the map lookup is skipped and
         * a new EntityID is always generated and any existing EntityID in the map for the @p name
         * and @p testNumber provided.
         * 
         * The testNumber and index values are not intended to represent only a test number and
         * or inde. They can represent any additional modifiers needed to identify a unique 
         * instance of an Entity such as a test number, an array index index, a site number, 
         * a pin index, etc.
         * 
         * @param name The Entity name, or other string used as a part of the map lookup key.
         * @param testNumber A 32-bit integer value used as part of the map lookup key.
         * @param index A 32-bit integer value used as part of the map lookup key.
         * @param replace If true, a new EntityID is always generated.
         */
        EntityID GetEntityID(const char * name, int32_t testNumber, int32_t index, bool replace);

        /**
         * @brief Resets the map used by {@link GetEntityID}
         * @details
         * This method will clear any key/value pairs in the Entity ID map used by {@link GetEntityID}.
         * It does not reset the value returned by {@link GetNewEntityID}.
         */
        void ClearEntityIDMemory(); // clear memory of recorded EUID's

        /**
         * @anchor RITWriterBaseWriteMethodDocumentation
         * @name Write methods for writing rows to the writer.
         * 
         * @details
         * These methods write rows to the writer, such as {@link RITDatabaseWriter}
         * or {@link RITStreamWriter}.
         * 
         * The parameters to these Write methods refer to the different columns in the RITdb
         * data. The @e sequence column is autogenerated by the writer.
         * 
         * Arrays are written by making a std::pair of the begin and end pointers of the data.
         * The array is read and processed by incrementing the pair.first until it is equal to
         * pair.second, meaning the 'end' pointer should be 1 past the end of the array.
         * 
         * WriteSV methods are provided for converting the Int, Unsigned, and Float S and S1D
         * types to rows as well.
         * 
         * @param entityId The entityID column value. It is a key for searching the writer
         * for an entity ID later. This value can be generated from
         * {@link GetEntityID} or {@link GetNewEntityID}.
         * 
         * @param indexId The indexID column value. This column may contain 3 potential
         * values: -1 if not used, 1+ for an array index, and an entity ID to refer
         * to another entity.
         * 
         * @param name The name column value. This column must have a value.
         * 
         * @param value The value column value. This column is a variant over many types.
         * Either value or value2 must have a value for a valid RITdb row.
         * 
         * @param value2 The value2 column value. This column is a string.
         * Either value or value2 must have a value for a valid RITdb row.
         * 
         * Example code:
         * @code

            RITWriterBase & writer = GetRITDatabaseWriter();
            // Or: RITWriterBase & writer = GetRITStreamWriter();
            using EntityID = RITWriterBase::EntityID;

            EntityID eid = writer.GetEntityID("Entity1");
            // If the ID already exists, don't write any new rows for it:
            if (!eid.IsNew())
                return;

            // Write an integer value:
            writer.Write(eid, 0, "SLOT_NUMBER", 1);

            // Write the current local and UTC times:
            writer.WriteLocalTime(eid, -1, "LOCAL_TIME", time(nullptr));
            writer.WriteUTCTime(eid, -1, "UTC_TIME", time(nullptr));

            // Write only value2:
            writer.Write(eid, -1, "VALUE2", nullptr, "Value2's value");
            writer.WriteValue2(eid, -1, "VALUE2", "Value2's value");

            // Write a UUID:
            writer.WriteUUID(eid, -1, "UUID");

            // Write an SV:
            FloatS fs(0.125);
            writer.WriteSV(eid, -1, "FloatS1D", fs);
            // Arrays will autogenerate the index column:
            FloatS1D fs1d(10, 1.125);
            writer.WriteSV(eid, "FloatS1D", fs1d);

            // Write an array using pointers to the start and end of the array:
            // Vector of size 4 with the values 1, 2, 3, and 4:
            std::vector<int> vec { 1, 2, 3, 4 }; 
            writer.Write(eid, "Vector", std::make_pair(vec.data(), vec.data()+vec.size()));
            
            writer.FlushDatabase();
            // Or writer.FlushStream("Topic"); if the writer came from GetRITStreamWriter()
         * @endcode
         * \n
         */
        //@{

        /**
         * @brief Writes only @p value2 and sets value as null for the row.
         * @details 
         * This method is an alternative to passing in @e nullptr for @e value in
         * {@link Write(int64_t,int64_t,const char *,const char *,const char *)}.
         * 
         * See @ref RITWriterBaseWriteMethodDocumentation "here" for additional details.
         */
        void WriteValue2(int64_t entityId, int64_t indexId, const char * name, const char * value2 = nullptr);

        /**
         * @brief Writes a UUID for @e value.
         * @details 
         * This method is an alternative to passing in {@link GetUuid()} for @e value in
         * {@link Write(int64_t,int64_t,const char *,const std::string &,const char *)}.
         * 
         * See @ref RITWriterBaseWriteMethodDocumentation "here" for additional details.
         */
        void WriteUUID(int64_t entityId, int64_t indexId, const char * name, const char * value2 = nullptr);

        /**
         * @brief Writes a time string in localtime from @p time for @e value.
         * @details 
         * This method is an alternative to passing in {@link GetLocalTime(time_t)} for @e value in
         * {@link Write(int64_t,int64_t,const char *,const std::string &,const char *)}.
         * 
         * See @ref RITWriterBaseWriteMethodDocumentation "here" for additional details.
         */
        void WriteLocalTime(int64_t entityId, int64_t indexId, const char * name, time_t time, const char * value2 = nullptr);

        /**
         * @brief Writes a time string in UTC from @p time for @e value.
         * @details 
         * This method is an alternative to passing in {@link GetUTCTime(time_t)} for @e value in
         * {@link Write(int64_t,int64_t,const char *,const std::string &,const char *)}.
         * 
         * See @ref RITWriterBaseWriteMethodDocumentation "here" for additional details.
         */
        void WriteUTCTime(int64_t entityId, int64_t indexId, const char * name, time_t time, const char * value2 = nullptr);

        // Primitive writes
        /// @brief Write an integer value.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, int value, const char * value2 = nullptr);
        /// @brief Write an unsigned integer value.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, unsigned value, const char * value2 = nullptr);
        /// @brief Write a 64-bit integer value.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, int64_t value, const char * value2 = nullptr);
        /// @brief Write a float value.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, float value, const char * value2 = nullptr);
        /// @brief Write a double value.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, double value, const char * value2 = nullptr);
        /// @brief Write a string value.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, const char * value, const char * value2 = nullptr);
        /// @brief Write a string value from std::string.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, int64_t indexId, const char * name, const std::string & value, const char * value2 = nullptr);

        // Array writes

        /// @brief Write an integer array.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, const char * name, std::pair<int const *,int const *> const & value, const char * value2 = nullptr);
        /// @brief Write an unsigned integer array.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, const char * name, std::pair<unsigned const *,unsigned const *> const & value, const char * value2 = nullptr);
        /// @brief Write a 64-bit integer array.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, const char * name, std::pair<int64_t const *,int64_t const *> const & value, const char * value2 = nullptr);
        /// @brief Write a float array.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, const char * name, std::pair<float const *,float const *> const & value, const char * value2 = nullptr);
        /// @brief Write a double array.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void Write(int64_t entityId, const char * name, std::pair<double const *,double const *> const & value, const char * value2 = nullptr);

        // SV interface

        /// @brief Write an integer value. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const IntS& value, const StringS& value2 = UTL_VOID);
        /// @brief Write an unsigned integer value. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const UnsignedS& value, const StringS& value2 = UTL_VOID);
        /// Write a floating-point value
        /// @brief Write a double value. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const FloatS& value, const StringS& value2 = UTL_VOID);
        /// Write a string value
        /// @brief Write a string value. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const StringS& value, const StringS& value2 = UTL_VOID);
        /// Write an integer array
        /// @brief Write an integer array. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, const char * name, const IntS1D& value, const StringS& value2 = UTL_VOID);
        /// Write an unsigned integer array
        /// @brief Write an unsigned integer array. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, const char * name, const UnsignedS1D& value, const StringS& value2 = UTL_VOID);
        /// Write a floating-point array
        /// @brief Write a double array. UTL_VOID is considered NULL.
        /// @details See @ref RITWriterBaseWriteMethodDocumentation "here" for details.
        void WriteSV(int64_t entityId, const char * name, const FloatS1D& value, const StringS& value2 = UTL_VOID);

        //@}

        /**
         * @brief For file based writers. Flushes all records to the database file.
         */
        virtual void FlushDatabase() {}
        /**
         * @brief For stream based writers. Sends all queued records to the stream under the provided {@p topic}.
         */
        virtual void FlushStream(const std::string & topic) {}

        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        // Internal method used by RITInterface::Write. Should not be documented.
        void Write(const RITRows & rows);
        #endif
    protected:
        friend class RITRows;
        struct StringRef;

        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        virtual void WriteValue2Impl(int64_t entityId, int64_t indexId, StringRef const & name, StringRef const & value2) = 0;

        virtual void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, int value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, unsigned value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, int64_t value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, float value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, double value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, StringRef const & value, StringRef const & value2) = 0;

        virtual void WriteImpl(int64_t entityId, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2) = 0;
        virtual void WriteImpl(int64_t entityId, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2) = 0;

        EntityID GetEntityIDHash(int64_t hash, int64_t testNumber);
        #endif
    public:
        struct Impl;
    private:
        std::unique_ptr<Impl> m_data;
        struct RITRowImpl;
    };

    /**
     * @brief This is a RITdb SQLite writer implementation of {@link RITWriterBase}.
     * @details
     * See {@link RITWriterBase} for the @e Write method signatures.
     * 
     * An instance of this class will be automatically created when calling 
     * {@link DatalogMethod::GetRITDatabaseWriter} for the first time
     * from inside a Datalog Method.
     */
    class RITDatabaseWriter : public RITWriterBase
    {
    public:
        /**
         * @brief Default constructor. Does not open a file.
         * @details
         * Valid() will return false until a file is opened with {@link RITDatabaseWriter::Open}.
         */
        RITDatabaseWriter();

        /**
         * @brief Closes the file after committing any open transactions.
         */
        ~RITDatabaseWriter();

        /**
         * @brief Constructor that opens the provided file.
         * @details
         * See {@link RITDatabaseWriter::Open} for details.
         */
        RITDatabaseWriter(const StringS & filename, bool dropIfExists = false);

        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        /// Copy construction is disabled.
        RITDatabaseWriter(const RITDatabaseWriter& other) = delete;
        
        /// Assignment operator is disabled.
        RITDatabaseWriter& operator= (const RITDatabaseWriter& other) = delete;
        #endif

        /**
         * @brief Opens the file specified by @p filename.
         * @details
         * If the opened file has a ritdb1 table already and @p dropIfEixsts is false,
         * the last EntityID in the file will be used to initialize the first EntityID
         * returned by {@link RITWriterBase::GetNewEntityID}.
         * 
         * Will throw exceptions for errors that prevent the file being opened or the
         * table being created.
         * 
         * @param filename The file to open.
         * @param dropIfExists If true, the ritdb1 table is dropped then recreated.
         */
        void Open(const StringS & filename, bool dropIfExists = false);

        /**
         * @brief Commits any current transaction and closes the file.
         */
        void Close();

        /**
         * @brief Checks the validity of the writer.
         * @return True if the writer is valid and can write.
         */
        bool Valid() const override;

        /**
         * @brief Commits the current transaction.
         * @details
         * Transactions are started automatically if there is no current transaction
         * active at the time a @e Write method is called.
         * Transactions help to improve write performance to SQLite.
         */
        void FlushDatabase() override;

        /**
         * @brief See {@link RITWriterBase::GetNewEntityID} for details.
         */
        int64_t GetNewEntityID() override;

    public:
        struct Impl;
    private:
        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        void WriteValue2Impl(int64_t entityId, int64_t indexId, StringRef const & name, StringRef const & value2) override;

        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, int value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, unsigned value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, int64_t value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, float value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, double value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, StringRef const & value, StringRef const & value2) override;

        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2) override;
        #endif
        std::unique_ptr<Impl> m_data;
    };

    /**
     * @brief This is a RITdb MQTT writer implementation of {@link RITWriterBase}.
     * @details
     * See {@link RITWriterBase} for the @e Write method signatures.
     * 
     * An instance of this class will be automatically created when calling 
     * {@link DatalogMethod::GetRITStreamWriter} for the first time
     * from inside a Datalog Method. The @e URI used is <em>tcp://localhost:1883/</em>
     * and the @e clientId is auto-generated using {@link RITWriterBase::GetUuid}.
     */
    class RITStreamWriter : public RITWriterBase
    {
    public:
        /**
         * @brief Default constructor. Does not open the stream.
         * @details
         * Valid() will return false until a file is opened with {@link RITDatabaseWriter::Open}.
         */
        RITStreamWriter();

        /**
         * @brief Closes the stream. Does not commit any unsent records.
         */
        ~RITStreamWriter();

        /**
         * @brief Constructor that opens a stream to the specified @e URI.
         * @details
         * See {@link RITStreamWriter::Subscribe} for details.
         */
        RITStreamWriter(const StringS & URI, const StringS & clientId = UTL_VOID);

        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        /// Copy construction is disabled.
        RITStreamWriter(const RITStreamWriter& other) = delete;

        /// Assignment operator is disabled.
        RITStreamWriter& operator= (const RITStreamWriter& other) = delete;
        #endif

        /**
         * @brief Subscribes to the specified server.
         * @details
         * Connects to @e URI, which must be a valid MQTT broker.
         * The specified @e clientId is used if not UTL_VOID, otherwise
         * a generated UUID from {@link RITWriterBase::GetUuid} is used.
         * 
         * @param URI The server to connect to. For example, <em>tcp://localhost:1883/</em>
         * @param clientId The MQTT client id. Defaults to a UUID.
         */
        void Subscribe(const StringS & URI, const StringS & clientId = UTL_VOID);

        /**
         * @brief Disconnects from the current MQTT broker.
         */
        void Unsubscribe();

        /**
         * @brief Sends all queued rows with the specified @e topic.
         * @details
         * RITStreamWriter queues up all Write's as CBOR encoded data until FlushStream 
         * is called. The @e topic value will be used as the MQTT topic for this batch of rows.
         * 
         * @param topic The MQTT topic.
         */
        void FlushStream(const std::string & topic) override;

        /**
         * @brief Checks the validity of the writer.
         * @return True if the writer is valid and can write.
         */
        bool Valid() const override;

        /**
         * @brief See {@link RITWriterBase::GetNewEntityID} for details.
         */
        int64_t GetNewEntityID() override;
    public:
        struct Impl;
    private:
        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        void WriteValue2Impl(int64_t entityId, int64_t indexId, StringRef const & name, StringRef const & value2) override;

        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, int value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, unsigned value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, int64_t value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, float value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, double value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, int64_t indexId, StringRef const & name, StringRef const & value, StringRef const & value2) override;

        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2) override;
        void WriteImpl(int64_t entityId, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2) override;
        #endif

        std::unique_ptr<Impl> m_data;
    };

    /** @} */
}
