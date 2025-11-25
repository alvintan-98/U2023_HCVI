#pragma once
#include "UnisonVars.h"
#include <cstring>
#include <ctime>
#include <memory>

namespace UTL
{
    // ***************************************************************************** 
    // RITdb classes



    class RITRows;
    // Virtual base class for the RITdb writers.
    class RITWriterBase
    {
    public:
        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        RITWriterBase();
        RITWriterBase(const RITWriterBase& other) = delete;
        RITWriterBase& operator= (const RITWriterBase& other) = delete;
        virtual ~RITWriterBase() = 0;
        #endif


        virtual bool Valid() const = 0;


        virtual int64_t GetNewEntityID() = 0;


        static std::string GetUuid();


        static std::string GetLocalTime(time_t time);
        

        static std::string GetUTCTime(time_t time);


        struct EntityID {
            int64_t m_val = -1;
            bool    m_isNew = false;

            bool IsNew() const { return m_isNew; }


            bool Valid() const { return m_val != -1; }


            operator int64_t() const { return m_val; }
        };


        EntityID GetEntityID(const char * name, int64_t testNumber=-1, bool replace = false);


        EntityID GetEntityID(const char * name, int32_t testNumber, int32_t index, bool replace);


        void ClearEntityIDMemory(); // clear memory of recorded EUID's


        //@{


        void WriteValue2(int64_t entityId, int64_t indexId, const char * name, const char * value2 = nullptr);


        void WriteUUID(int64_t entityId, int64_t indexId, const char * name, const char * value2 = nullptr);


        void WriteLocalTime(int64_t entityId, int64_t indexId, const char * name, time_t time, const char * value2 = nullptr);


        void WriteUTCTime(int64_t entityId, int64_t indexId, const char * name, time_t time, const char * value2 = nullptr);

        // Primitive writes
        // @brief Write an integer value.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, int value, const char * value2 = nullptr);
        // @brief Write an unsigned integer value.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, unsigned value, const char * value2 = nullptr);
        // @brief Write a 64-bit integer value.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, int64_t value, const char * value2 = nullptr);
        // @brief Write a float value.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, float value, const char * value2 = nullptr);
        // @brief Write a double value.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, double value, const char * value2 = nullptr);
        // @brief Write a string value.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, const char * value, const char * value2 = nullptr);
        // @brief Write a string value from std::string.
        
        void Write(int64_t entityId, int64_t indexId, const char * name, const std::string & value, const char * value2 = nullptr);

        // Array writes

        // @brief Write an integer array.
        
        void Write(int64_t entityId, const char * name, std::pair<int const *,int const *> const & value, const char * value2 = nullptr);
        // @brief Write an unsigned integer array.
        
        void Write(int64_t entityId, const char * name, std::pair<unsigned const *,unsigned const *> const & value, const char * value2 = nullptr);
        // @brief Write a 64-bit integer array.
        
        void Write(int64_t entityId, const char * name, std::pair<int64_t const *,int64_t const *> const & value, const char * value2 = nullptr);
        // @brief Write a float array.
        
        void Write(int64_t entityId, const char * name, std::pair<float const *,float const *> const & value, const char * value2 = nullptr);
        // @brief Write a double array.
        
        void Write(int64_t entityId, const char * name, std::pair<double const *,double const *> const & value, const char * value2 = nullptr);

        // SV interface

        // @brief Write an integer value. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const IntS& value, const StringS& value2 = UTL_VOID);
        // @brief Write an unsigned integer value. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const UnsignedS& value, const StringS& value2 = UTL_VOID);
        // Write a floating-point value
        // @brief Write a double value. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const FloatS& value, const StringS& value2 = UTL_VOID);
        // Write a string value
        // @brief Write a string value. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, int64_t indexId, const char * name, const StringS& value, const StringS& value2 = UTL_VOID);
        // Write an integer array
        // @brief Write an integer array. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, const char * name, const IntS1D& value, const StringS& value2 = UTL_VOID);
        // Write an unsigned integer array
        // @brief Write an unsigned integer array. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, const char * name, const UnsignedS1D& value, const StringS& value2 = UTL_VOID);
        // Write a floating-point array
        // @brief Write a double array. UTL_VOID is considered NULL.
        
        void WriteSV(int64_t entityId, const char * name, const FloatS1D& value, const StringS& value2 = UTL_VOID);

        //@}


        virtual void FlushDatabase() {}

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


    class RITDatabaseWriter : public RITWriterBase
    {
    public:

        RITDatabaseWriter();


        ~RITDatabaseWriter();


        RITDatabaseWriter(const StringS & filename, bool dropIfExists = false);

        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        // Copy construction is disabled.
        RITDatabaseWriter(const RITDatabaseWriter& other) = delete;
        
        // Assignment operator is disabled.
        RITDatabaseWriter& operator= (const RITDatabaseWriter& other) = delete;
        #endif


        void Open(const StringS & filename, bool dropIfExists = false);


        void Close();


        bool Valid() const override;


        void FlushDatabase() override;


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


    class RITStreamWriter : public RITWriterBase
    {
    public:

        RITStreamWriter();


        ~RITStreamWriter();


        RITStreamWriter(const StringS & URI, const StringS & clientId = UTL_VOID);

        #ifndef DOXYGEN_SHOULD_SKIP_THIS
        // Copy construction is disabled.
        RITStreamWriter(const RITStreamWriter& other) = delete;

        // Assignment operator is disabled.
        RITStreamWriter& operator= (const RITStreamWriter& other) = delete;
        #endif


        void Subscribe(const StringS & URI, const StringS & clientId = UTL_VOID);


        void Unsubscribe();


        void FlushStream(const std::string & topic) override;


        bool Valid() const override;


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

}
