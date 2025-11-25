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



    // Container of RITdb rows for use with {@link RITInterface::Write(const RITRows &)}
    class RITRows : public DatalogBaseUserData
    {
    public:
        // Constructs an empty RITRows object.
        RITRows();

        RITRows(const RITRows &);
        // Destructor.
        ~RITRows();


        class Entity
        {
        public:
            #ifndef DOXYGEN_SHOULD_SKIP_THIS
            Entity() : m_hash(-1), m_testNumber(-1) {};
            #endif

            Entity(const char * name, int64_t testNumber = -1);

            Entity(const StringS & name, int64_t testNumber = -1);

            Entity(const char * name, int32_t testNumber, int32_t index);

            Entity(const StringS & name, int32_t testNumber, int32_t index);
            // Copy constructor.
            Entity(const Entity & ot) : m_hash(ot.m_hash), m_testNumber(ot.m_testNumber) {}

            #ifndef DOXYGEN_SHOULD_SKIP_THIS
            int64_t GetHash() const { return m_hash; }
            int64_t GetTestNumber() const { return m_testNumber; }
            #endif
        private:
            int64_t m_hash;
            int64_t m_testNumber;
        };


        class EntityOrIndex : public Entity
        {
        public:

            template<class T>
            EntityOrIndex(T index, typename std::enable_if<std::is_integral<T>::value,decltype(nullptr)>::type = nullptr) : Entity(), m_index(index) {}
            
            // Copy constructor.
            EntityOrIndex(const EntityOrIndex & ot);
            // Construct from an Entity object.
            EntityOrIndex(const Entity & ot);

            using Entity::Entity;

            #ifndef DOXYGEN_SHOULD_SKIP_THIS
            int64_t GetIndex() const { return m_index; }
            #endif
        private:
            int64_t m_index = -1;
        };


        //@{


        void WriteValue2(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value2 = nullptr);


        void WriteUUID(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value2 = nullptr);


        void WriteLocalTime(const Entity & entity, const EntityOrIndex & index, const char * name, time_t time, const char * value2 = nullptr);


        void WriteUTCTime(const Entity & entity, const EntityOrIndex & index, const char * name, time_t time, const char * value2 = nullptr);
        
        // @brief Write an Entity.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, const Entity & value, const char * value2 = nullptr);

        // Primitive writes
        // @brief Write an integer value.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, int value, const char * value2 = nullptr);
        // @brief Write an unsigned integer value.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, unsigned value, const char * value2 = nullptr);
        // @brief Write a 64-bit integer value.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, int64_t value, const char * value2 = nullptr);
        // @brief Write a float value.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, float value, const char * value2 = nullptr);
        // @brief Write a double value.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, double value, const char * value2 = nullptr);
        // @brief Write a string value.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value, const char * value2 = nullptr);
        // @brief Write a string value from a std::string.
        
        void Write(const Entity & entity, const EntityOrIndex & index, const char * name, const std::string & value, const char * value2 = nullptr);

        // Array writes
        // @brief Write an integer array.
        
        void Write(const Entity & entity, const char * name, std::pair<int const *,int const *> const & value, const char * value2 = nullptr);
        // @brief Write an unsigned integer array.
        
        void Write(const Entity & entity, const char * name, std::pair<unsigned const *,unsigned const *> const & value, const char * value2 = nullptr);
        // @brief Write a 64-bit integer array.
        
        void Write(const Entity & entity, const char * name, std::pair<int64_t const *,int64_t const *> const & value, const char * value2 = nullptr);
        // @brief Write a float array.
        
        void Write(const Entity & entity, const char * name, std::pair<float const *,float const *> const & value, const char * value2 = nullptr);
        // @brief Write a double array.
        
        void Write(const Entity & entity, const char * name, std::pair<double const *,double const *> const & value, const char * value2 = nullptr);
        // @brief Write an array of Entity objects.
        
        void Write(const Entity & entity, const char * name, std::pair<Entity const *, Entity const *> const & value, const char * value2 = nullptr);

        // SV interface

        // @brief Write an integer value. UTL_VOID is considered NULL.
        
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::IntS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        // @brief Write an unsigned integer value. UTL_VOID is considered NULL.
        
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::UnsignedS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        // @brief Write a double value. UTL_VOID is considered NULL.
        
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::FloatS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        // @brief Write a string value. UTL_VOID is considered NULL.
        
        void WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::StringS& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        // @brief Write an integer array. UTL_VOID is considered NULL.
        
        void WriteSV(const Entity & entity, const char * name, const UTL::IntS1D& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        // @brief Write an unsigned integer array. UTL_VOID is considered NULL.
        
        void WriteSV(const Entity & entity, const char * name, const UTL::UnsignedS1D& value, const UTL::StringS& value2 = UTL::UTL_VOID);
        // @brief Write a double array. UTL_VOID is considered NULL.
        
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


    class RITInterface {
    public:

        static int GetNumStreams();


        static int GetNumWriteableStreams();


        static void Write(const RITRows & rows);
    };
}


