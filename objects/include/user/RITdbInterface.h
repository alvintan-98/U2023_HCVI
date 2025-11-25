#pragma once
#include "DatalogData.h"
#include "RITdbWriters.h"
#include <cstring>
#include <ctime>
#include <memory>
#include <mutex>
#include <type_traits>

namespace UTL
{
    // ***************************************************************************** 
    // RITdb classes

    /** @defgroup RITdbDatalogMethodAPIs RITdb Datalog Method APIs
    @ingroup DatalogSystem
        RITdb - Rich Interactive Test Database
    @{

    */

    /// Container of RITdb rows for use with {@link RITInterface::Write(const RITRows &)}
    class RITRows : public DatalogBaseUserData
    {
    public:
        /// Constructs an empty RITRows object.
        RITRows();
        /**
         * @brief Copy constructor. Implements Copy On Write.
         * @details 
         * The copy constructor implements copy-on-write so that the copy made during {@link RITInterface::Write}
         * does not need to allocate additional memory unless additional writes are made to the RITRows object.
         */
        RITRows(const RITRows &);
        /// Destructor.
        ~RITRows();

        /**
         * @brief Representation of an EntityID for RITRows.
         * @details
         * This class acts as a deferred reference to a RITdb entityID.
         * 
         * At the time that a RITRows object is written to a specific RITdb writer,
         * all Entity and EntityOrIndex objects are evaluated to lookup or create
         * an entityID in the writer entity map. The entityID values are then used
         * in place of the Entity and EntityOrIndex objects when the row is written.
         * 
         * This interface allows application code to contribute to any unlocked
         * RITdb datalog slot, formatted either by File or by Stream. When a RITRows
         * object is written, it is placed in each unlocked RITdb datalog queue at
         * the point of execution and thus will be formatted according to the proper
         * location in the run time execution. There are some optional fields in the
         * RITdb Entities that do not get implemented by the datalog method because
         * that information is not readily availble. An examples is the ECID attribute
         * of the PART_RESULT_EVENT Entity which will typically be read from the
         * substrate unter test.
         *
         * This interface can also be used to introduce new attributes of existing
         * Entities and new Entities that are custom to the manufacturer of the
         * substrate. Caution should be used when naming a custom Entity to insure
         * there are no collisions with the RITdb standard Entity definitions.
         *
         * Unison ships with a default datalog method that supports RITdb: @ref UnisonRITdbDescription "UnisonRITdb Datalog Method".
         * This datalog method uses the built in RITdb Writer classes which contain a
         * feature for managing, caching, and lookup by name of the Entity classes. 
         * The Entity class within RITRows utilizes the lookup of the UnisonRITdb
         * datalog method instance of any open and enabled datalog slot using the
         * UnisonRITdb method. The lookup name and optional parameters used by the
         * UnisonRITdb method can be found @ref RITDatalogEntityUsage "here".
         * Caution should be taken when designing your interface. Some of the 
         * Entities are transient and are replaced with new instances at intervals 
         * within the Lot such as each touchdown and each wafer or strip.
         *
         * Also see {@link RITWriterBase::GetEntityID}.
         */
        class Entity
        {
        public:
            #ifndef DOXYGEN_SHOULD_SKIP_THIS
            Entity() : m_hash(-1), m_testNumber(-1) {};
            #endif
            /**
             * @brief Constructs an Entity from a string and optional int64_t value.
             * @details
             * The arguments are equivalent to {@link RITWriterBase::GetEntityID}.
             * The Entity represents an instance of an ENTITY_TYPE within the RITdb
             * structure and is the RITdb equivalent to an instance of a class. The
             * UnisonRITdb default datalog method is constructed using a version of
             * this interface to insure proper linkage with each datalog slot.
             * 
             */
            Entity(const char * name, int64_t testNumber = -1);
            /**
             * @brief Constructs an Entity from a string and optional int64_t value.
             * @details
             * StringS version of {@link Entity(const char *,int64_t)}.
             * 
             * The arguments are equivalent to {@link RITWriterBase::GetEntityID}.
             * 
             * @param name The Entity name, or other string used as a part of the map lookup key.
             * @param testNumber A 64-bit integer value used as part of the map lookup key.
             */
            Entity(const StringS & name, int64_t testNumber = -1);
            /**
             * @brief Constructs an Entity from a string and two 32-bit values.
             * @details
             * The arguments are equivalent to {@link RITWriterBase::GetEntityID}.
             * 
             * @param name The Entity name, or other string used as a part of the map lookup key.
             * @param testNumber A 32-bit integer value used as part of the map lookup key.
             * @param index A 32-bit integer value used as part of the map lookup key.
             */
            Entity(const char * name, int32_t testNumber, int32_t index);
            /**
             * @brief Constructs an Entity from a string and optional int64_t value.
             * @details
             * StringS version of {@link Entity(const char *,int64_t)}.
             * 
             * The arguments are equivalent to {@link RITWriterBase::GetEntityID}.
             * 
             * @param name The Entity name, or other string used as a part of the map lookup key.
             * @param testNumber A 32-bit integer value used as part of the map lookup key.
             * @param index A 32-bit integer value used as part of the map lookup key.
             */
            Entity(const StringS & name, int32_t testNumber, int32_t index);
            /// Copy constructor.
            Entity(const Entity & ot) : m_hash(ot.m_hash), m_testNumber(ot.m_testNumber) {}

            #ifndef DOXYGEN_SHOULD_SKIP_THIS
            int64_t GetHash() const { return m_hash; }
            int64_t GetTestNumber() const { return m_testNumber; }
            #endif
        private:
            int64_t m_hash;
            int64_t m_testNumber;
        };

        /**
         * @brief Representation of an EntityID or an index for RITRows.
         * @details 
         * This class is much like Entity except it can also be constructed with an integral value
         * such as an int64_t to refer to an indexID instead of an entityID when writing the row.
         * 
         * -1 can be used as a default when no index or entity ID is required.
         * 
         * EntityOfIndex inherits the constructors from Entity and may be constructed as an Entity
         * using those signatures.
         * 
         * See {@link Entity} for additional details.
         */
        class EntityOrIndex : public Entity
        {
        public:
            /**
             * @brief Constructs an Index from an integral value.
             * @details
             * This constructor is enabled only when the argument passed in is an integral
             * value (such as an int, int64_t, unsigned, etc). This constructs an Index
             * instead of an Entity. Use -1 when no index or entity is required.
             * 
             * This is implemented using a template to prevent ambiguity errors with the 
             * Entity constructor. The unnamed second argument should not be filled in
             * with any value. It is used solely to disable this constructor when @e index
             * is not an integral value.
             * 
             * @param index The indexID value.
             */
            template<class T>
            EntityOrIndex(T index, typename std::enable_if<std::is_integral<T>::value,decltype(nullptr)>::type = nullptr) : Entity(), m_index(index) {}
            
            /// Copy constructor.
            EntityOrIndex(const EntityOrIndex & ot);
            /// Construct from an Entity object.
            EntityOrIndex(const Entity & ot);

            using Entity::Entity;

            #ifndef DOXYGEN_SHOULD_SKIP_THIS
            int64_t GetIndex() const { return m_index; }
            #endif
        private:
            int64_t m_index = -1;
        };

        /**
         * @anchor RITRowsWriteMethodDocumentation
         * @name Appends a new row to the container.
         * 
         * @details
         * These methods write rows to the container. These rows are processed
         * by {@link RITInterface} and written to writers such as {@link RITDatabaseWriter}
         * or {@link RITStreamWriter}. These rows will be written out using the same
         * mechanism that other datalog events use.
         * 
         * Because each writer maintains an entity ID map, these methods use 
         * {@link Entity} and {@link EntityOrIndex} as values in place of explicit
         * entity IDs. These classes defer the entity lookup until the data is
         * processed by the writer.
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
         * @param entity The entityID column value. It is a key for searching the writer
         * for an entity ID later. This is a deferred wrapper around
         * {@link RITWriterBase::GetEntityID(const char *,int64_t,bool)}.
         * 
         * @param index The indexID column value. This column may contain 3 potential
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
            RITRows rows;
            using Entity = RITRows::Entity;
            using EntityOrIndex = RITRows::EntityOrIndex;

            // Write an integer value:
            rows.Write("SUBSTRATE_EVENT", 0, "SLOT_NUMBER", 1);

            // Write an entityID value:
            rows.Write("Entity1", "Entity2", "EXAMPLE_REFERENCE", Entity("Entity3"), "Value2");
            // "Entity1" for an Entity is equivalent to Entity("Entity1", -1) which will
            // be a different EntityID than Entity("Entity1", 1) because of the second 
            // argument being 1 instead of -1:
            rows.Write(Entity("Entity1", 1), EntityOrIndex("Entity2"), "EXAMPLE_REFERENCE", Entity("Entity3"), "Value2");

            // Write the current local and UTC times:
            rows.WriteLocalTime("Entity1", -1, "LOCAL_TIME", time(nullptr));
            rows.WriteUTCTime("Entity1", -1, "UTC_TIME", time(nullptr));

            // Write only value2:
            rows.Write("Entity1", -1, "VALUE2", nullptr, "Value2's value");
            rows.WriteValue2("Entity1", -1, "VALUE2", "Value2's value");

            // Write a UUID:
            rows.WriteUUID("Entity1", -1, "UUID");

            // Write an SV:
            FloatS fs(0.125);
            rows.WriteSV("Entity1", -1, "FloatS1D", fs);
            // Arrays will autogenerate the index column:
            FloatS1D fs1d(10, 1.125);
            rows.WriteSV("Entity1", "FloatS1D", fs1d);

            // Write an array using pointers to the start and end of the array:
            // Vector of size 4 with the values 1, 2, 3, and 4:
            std::vector<int> vec { 1, 2, 3, 4 }; 
            rows.Write("Entity1", "Vector", std::make_pair(vec.data(), vec.data()+vec.size()));

            RITInterface::Write(rows);
         * @endcode
         * \n
         */
        //@{

        /**
         * @brief Writes only @p value2 and sets value as null for the row.
         * @details 
         * This method is an alternative to passing in @e nullptr for @e value in
         * {@link Write(const Entity&,const EntityOrIndex&,const char *,const char *,const char *)}.
         * 
         * See @ref RITRowsWriteMethodDocumentation "here" for additional details.
         */
        void WriteValue2(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value2 = nullptr);

        /**
         * @brief Writes a UUID for @e value.
         * @details 
         * This method is an alternative to passing in {@link RITWriterBase::GetUuid()} for @e value in
         * {@link Write(const Entity&,const EntityOrIndex&,const char *,const std::string &,const char *)}.
         * 
         * See @ref RITRowsWriteMethodDocumentation "here" for additional details.
         */
        void WriteUUID(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value2 = nullptr);

        /**
         * @brief Writes a time string in localtime from @p time for @e value.
         * @details 
         * This method is an alternative to passing in {@link RITWriterBase::GetLocalTime(time_t)} for @e value in
         * {@link Write(const Entity&,const EntityOrIndex&,const char *,const std::string &,const char *)}.
         * 
         * See @ref RITRowsWriteMethodDocumentation "here" for additional details.
         */
        void WriteLocalTime(const Entity & entity, const EntityOrIndex & index, const char * name, time_t time, const char * value2 = nullptr);

        /**
         * @brief Writes a time string in UTC from @p time for @e value.
         * @details 
         * This method is an alternative to passing in {@link RITWriterBase::GetUTCTime(time_t)} for @e value in
         * {@link Write(const Entity&,const EntityOrIndex&,const char *,const std::string &,const char *)}.
         * 
         * See @ref RITRowsWriteMethodDocumentation "here" for additional details.
         */
        void WriteUTCTime(const Entity & entity, const EntityOrIndex & index, const char * name, time_t time, const char * value2 = nullptr);
        
        /// @brief Write an Entity.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, const Entity & value, const char * value2 = nullptr);

        // Primitive writes
        /// @brief Write an integer value.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, int value, const char * value2 = nullptr);
        /// @brief Write an unsigned integer value.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, unsigned value, const char * value2 = nullptr);
        /// @brief Write a 64-bit integer value.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, int64_t value, const char * value2 = nullptr);
        /// @brief Write a float value.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, float value, const char * value2 = nullptr);
        /// @brief Write a double value.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, double value, const char * value2 = nullptr);
        /// @brief Write a string value.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value, const char * value2 = nullptr);
        /// @brief Write a string value from a std::string.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, const std::string & value, const char * value2 = nullptr);

        // Array writes
        /// @brief Write an integer array.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const char * name, std::pair<int const *,int const *> const & value, const char * value2 = nullptr);
        /// @brief Write an unsigned integer array.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const char * name, std::pair<unsigned const *,unsigned const *> const & value, const char * value2 = nullptr);
        /// @brief Write a 64-bit integer array.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const char * name, std::pair<int64_t const *,int64_t const *> const & value, const char * value2 = nullptr);
        /// @brief Write a float array.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const char * name, std::pair<float const *,float const *> const & value, const char * value2 = nullptr);
        /// @brief Write a double array.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const char * name, std::pair<double const *,double const *> const & value, const char * value2 = nullptr);
        /// @brief Write an array of Entity objects.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void Write(const Entity & entity, const char * name, std::pair<Entity const *, Entity const *> const & value, const char * value2 = nullptr);

        // SV interface

        /// @brief Write an integer value. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::IntS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        /// @brief Write an unsigned integer value. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::UnsignedS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        /// @brief Write a double value. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::FloatS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        /// @brief Write a string value. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::StringS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        /// @brief Write an integer array. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const char * name, const UTL::IntS1D& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        /// @brief Write an unsigned integer array. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const char * name, const UTL::UnsignedS1D& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        /// @brief Write a double array. UTL_VOID is considered NULL.
        /// @details See @ref RITRowsWriteMethodDocumentation "here" for details.
        void WriteSV(const Entity & entity, const char * name, const UTL::FloatS1D& value, const UTL::StringS& value2 = UTL::UTL_VOID);

        //@}
    private:
        using StringRef = RITWriterBase::StringRef;
    public:
        // Implementation data
        struct Impl;
    private:
        std::shared_ptr<Impl> m_data;
        mutable std::mutex m_mtx;
        friend class RITWriterBase;
        friend class Impl;
    };

    /**
     * @brief Defines RITdb Datalog interface APIs
     * 
     * @details
     * This class is supplied to the end user to allow additions to any open 
     * and unlocked RITdb streams. The datalog methods that create the streams
     * have the ability to lock out this feature upon creation of the stream.
     * 
     * A stream is set as locked if @e true was passed to the 
     * {@link DatalogMethod::GetRITDatabaseWriter} or {@link DatalogMethod::GetRITStreamWriter}
     * methods when first used in a datalog method.
     */
    class RITInterface {
    public:
        /**
         * @brief Returns the current number of RITdb streams.
         * @details
         * Returns the number of initialized RITdb streams, regardless
         * of whether they are locked or not.
         */
        static int GetNumStreams();

        /**
         * @brief Returns the current number of unlocked (writable) RITdb streams.
         * @details
         * Returns the count of initialized and unlocked streams. 
        */
        static int GetNumWriteableStreams();

        /**
         * @brief Writes a {@link RITRows} container out to all unlocked RITdb datalogs.
         * @details
         * See {@link RITRows} for for to construct the container of rows. This method
         * queues the write of the rows into the datalog system. The rows are processed
         * similar to other datalog data in regards to buffered vs immediate.
         */
        static void Write(const RITRows & rows);
    };
    /** @} */
}


