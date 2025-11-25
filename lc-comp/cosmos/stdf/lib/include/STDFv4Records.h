#pragma once
#include "STDFv4.h"

#include <memory>
#include <boost/intrusive_ptr.hpp>
#include <boost/tuple/tuple.hpp>

namespace LTXC
{
    namespace STDFv4
    {

        // Class predeclarations
        class Record;
        class Writer;
        typedef boost::tuple<const Record &, Writer &> serialize_context;

        class PCR_struct;
        class ATR_struct;
        class PGR_struct;
        class PRR_struct;
        class PMR_struct;
        class PIR_struct;
        class TSR_struct;
        class WIR_struct;
        class EPS_struct;
        class MIR_struct;
        class SDR_struct;
        class DTR_struct;
        class MRR_struct;
        class SBR_struct;
        class MPR_struct;
        class HBR_struct;
        class PTR_struct;
        class PLR_struct;
        class RDR_struct;
        class WRR_struct;
        class FAR_struct;
        class FTR_struct;
        class WCR_struct;
        class GDR_struct;
        class BPS_struct;
        class VUR_struct;
        class PSR_struct;
        class STR_struct;

        class Record
        {
        public:
            // Value from RecordType<type,subtype> creates a value equal to the byte structure of the type/subtype in the file itself
            // used for speed of finding out what type a read record is
            enum TYPES
            {
                NO_TYPE = 0,
                CUSTOM_TYPE,
                PCR = RecordType<1,30>::value,
                ATR = RecordType<0,20>::value,
                PGR = RecordType<1,62>::value,
                PRR = RecordType<5,20>::value,
                PMR = RecordType<1,60>::value,
                PIR = RecordType<5,10>::value,
                TSR = RecordType<10,30>::value,
                WIR = RecordType<2,10>::value,
                EPS = RecordType<20,20>::value,
                MIR = RecordType<1,10>::value,
                SDR = RecordType<1,80>::value,
                DTR = RecordType<50,30>::value,
                MRR = RecordType<1,20>::value,
                SBR = RecordType<1,50>::value,
                MPR = RecordType<15,15>::value,
                HBR = RecordType<1,40>::value,
                PTR = RecordType<15,10>::value,
                PLR = RecordType<1,63>::value,
                RDR = RecordType<1,70>::value,
                WRR = RecordType<2,20>::value,
                FAR = RecordType<0,10>::value,
                FTR = RecordType<15,20>::value,
                WCR = RecordType<2,30>::value,
                GDR = RecordType<50,10>::value,
                BPS = RecordType<20,10>::value,
                VUR = RecordType<0,30>::value,
                PSR = RecordType<1,90>::value,
                STR = RecordType<15,30>::value
            } __attribute__((packed));

            virtual ~Record() {}

            TYPES Type() const
            {
                return type;
            }

            template<class T>
            T & Get()
            {
                if (T::TYPE == type)
                    return static_cast<T&>(*this);
                throw record_bad_cast(typeid(T), typeid(this));
            }

            template<class T>
            const T & Get() const
            {
                if (T::TYPE == type)
                    return static_cast<const T&>(*this);
                throw record_bad_cast(typeid(T), typeid(this));
            }

            bool IsContinued() const;
            void Append(const std::shared_ptr<LTXC::STDFv4::Record> &);

            virtual std::ostream & serialize_custom(std::ostream & strm, Writer &) const { return strm; }

            // Diff two records, returns true if the same
            // If not the same, returns false and outputs what fields are different
            // to the provided stream.
            bool Diff(Record const & ot, std::ostream &) const;

            template<class Func>
            void Dispatch(Func func);

            template<class Func>
            void Dispatch(Func func) const;

        protected:
            // If the record type is CUSTOM_TYPE, this virtual method will be called:
            Record(TYPES type) : type(type) {}
        private:
            TYPES type;

            // friends
            friend class PCR_struct;
            friend class ATR_struct;
            friend class PGR_struct;
            friend class PRR_struct;
            friend class PMR_struct;
            friend class PIR_struct;
            friend class TSR_struct;
            friend class WIR_struct;
            friend class EPS_struct;
            friend class MIR_struct;
            friend class SDR_struct;
            friend class DTR_struct;
            friend class MRR_struct;
            friend class SBR_struct;
            friend class MPR_struct;
            friend class HBR_struct;
            friend class PTR_struct;
            friend class PLR_struct;
            friend class RDR_struct;
            friend class WRR_struct;
            friend class FAR_struct;
            friend class FTR_struct;
            friend class WCR_struct;
            friend class GDR_struct;
            friend class BPS_struct;
            friend class VUR_struct;
            friend class PSR_struct;
            friend class STR_struct;
        };

        // Converts the above enum into a string
        const char * RecordTypeName(Record::TYPES type);
        // Same as above, but for use with streams like cout
        std::ostream & operator<<(std::ostream & strm, Record::TYPES type);

        // Below is the external interface for all record types
        class PCR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PCR;
            PCR_struct() 
                : Record(Record::PCR)
            {}
            PCR_struct(const PCR_struct & ot) : Record(Record::PCR) { *this = ot; }
            PCR_struct & operator=(const PCR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PCR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_NUM {};
            _u4 PART_CNT {};
            _u4 RTST_CNT {};
            _u4 ABRT_CNT {};
            _u4 GOOD_CNT {};
            _u4 FUNC_CNT {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class ATR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::ATR;
            ATR_struct() 
                : Record(Record::ATR)
            {}
            ATR_struct(const ATR_struct & ot) : Record(Record::ATR) { *this = ot; }
            ATR_struct & operator=(const ATR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::ATR;
            }

            // Data
            _u4 MOD_TIM {};
            _cn CMD_LINE {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PGR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PGR;
            PGR_struct() 
                : Record(Record::PGR)
            {}
            PGR_struct(const PGR_struct & ot) : Record(Record::PGR) { *this = ot; }
            PGR_struct & operator=(const PGR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PGR;
            }

            // Data
            _u2     GRP_INDX {};
            _cn     GRP_NAM {};
            _u2     INDX_CNT {};
            _kxu2   PMR_INDX {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PRR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PRR;
            PRR_struct()
                : Record(Record::PRR)
            {}
            PRR_struct(const PRR_struct & ot) : Record(Record::PRR) { *this = ot; }
            PRR_struct & operator=(const PRR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PRR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_NUM {};
            _b1 PART_FLG {};
            _u2 NUM_TEST {};
            _u2 HARD_BIN {};
            _u2 SOFT_BIN {};
            _i2 X_COORD {};
            _i2 Y_COORD {};
            _u4 TEST_T {};
            _cn PART_ID {};
            _cn PART_TXT {};
            _bn PART_FIX {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PMR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PMR;
            PMR_struct()
                : Record(Record::PMR)
            {}
            PMR_struct(const PMR_struct & ot) : Record(Record::PMR) { *this = ot; }
            PMR_struct & operator=(const PMR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PMR;
            }

            // Data
            _u2 PMR_INDX {};
            _u2 CHAN_TYP {};
            _cn CHAN_NAM {};
            _cn PHY_NAM {};
            _cn LOG_NAM {};
            _u1 HEAD_NUM {};
            _u1 SITE_NUM {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PIR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PIR;
            PIR_struct()
                : Record(Record::PIR)
            {}
            PIR_struct(const PIR_struct & ot) : Record(Record::PIR) { *this = ot; }
            PIR_struct & operator=(const PIR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PIR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_NUM {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class TSR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::TSR;
            TSR_struct()
                : Record(Record::TSR)
            {}
            TSR_struct(const TSR_struct & ot) : Record(Record::TSR) { *this = ot; }
            TSR_struct & operator=(const TSR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::TSR;
            }

            // Data
            _u1         HEAD_NUM {};
            _u1         SITE_NUM {};
            _c1         TEST_TYP {};
            _u4         TEST_NUM {};
            _u4         EXEC_CNT {};
            _u4         FAIL_CNT {};
            _u4         ALRM_CNT {};
            _cn         TEST_NAM {};
            _cn         SEQ_NAME {};
            _cn         TEST_LBL {};
            _cbitset    OPT_FLAG {};
            _r4         TEST_TIM {};
            _r4         TEST_MIN {};
            _r4         TEST_MAX {};
            _r4         TST_SUMS {};
            _r4         TST_SQRS {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class WIR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::WIR;
            WIR_struct()
                : Record(Record::WIR)
            {}
            WIR_struct(const WIR_struct & ot) : Record(Record::WIR) { *this = ot; }
            WIR_struct & operator=(const WIR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::WIR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_GRP {};
            _u4 START_T {};
            _cn WAFER_ID {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class EPS_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::EPS;
            EPS_struct() : Record(Record::EPS) {}
            EPS_struct(const EPS_struct & ot) : Record(Record::EPS) { *this = ot; }
            EPS_struct & operator=(const EPS_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::EPS;
            }

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class MIR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::MIR;
            MIR_struct()
                : Record(Record::MIR)
            {}
            MIR_struct(const MIR_struct & ot) : Record(Record::MIR) { *this = ot; }
            MIR_struct & operator=(const MIR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::MIR;
            }

            // Data
            _u4 SETUP_T {};
            _u4 START_T {};
            _u1 STAT_NUM {};
            _c1 MODE_COD {};
            _c1 RTST_COD {};
            _c1 PROT_COD {};
            _u2 BURN_TIM {};
            _c1 CMOD_COD {};
            _cn LOT_ID {};
            _cn PART_TYP {};
            _cn NODE_NAM {};
            _cn TSTR_TYP {};
            _cn JOB_NAM {};
            _cn JOB_REV {};
            _cn SBLOT_ID {};
            _cn OPER_NAM {};
            _cn EXEC_TYP {};
            _cn EXEC_VER {};
            _cn TEST_COD {};
            _cn TST_TEMP {};
            _cn USER_TXT {};
            _cn AUX_FILE {};
            _cn PKG_TYP {};
            _cn FAMLY_ID {};
            _cn DATE_COD {};
            _cn FACIL_ID {};
            _cn FLOOR_ID {};
            _cn PROC_ID {};
            _cn OPER_FRQ {};
            _cn SPEC_NAM {};
            _cn SPEC_VER {};
            _cn FLOW_ID {};
            _cn SETUP_ID {};
            _cn DSGN_REV {};
            _cn ENG_ID {};
            _cn ROM_COD {};
            _cn SERL_NUM {};
            _cn SUPR_NAM {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class SDR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::SDR;
            SDR_struct()
                : Record(Record::SDR)
            {}
            SDR_struct(const SDR_struct & ot) : Record(Record::SDR) { *this = ot; }
            SDR_struct & operator=(const SDR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::SDR;
            }

            // Data
            _u1     HEAD_NUM {};
            _u1     SITE_GRP {};
            _u1     SITE_CNT {};
            _kxu1   SITE_NUM {};
            _cn     HAND_TYP {};
            _cn     HAND_ID {};
            _cn     CARD_TYP {};
            _cn     CARD_ID {};
            _cn     LOAD_TYP {};
            _cn     LOAD_ID {};
            _cn     DIB_TYP {};
            _cn     DIB_ID {};
            _cn     CABL_TYP {};
            _cn     CABL_ID {};
            _cn     CONT_TYP {};
            _cn     CONT_ID {};
            _cn     LASR_TYP {};
            _cn     LASR_ID {};
            _cn     EXTR_TYP {};
            _cn     EXTR_ID {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class DTR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::DTR;
            DTR_struct()
                : Record(Record::DTR)
            {}
            DTR_struct(const DTR_struct & ot) : Record(Record::DTR) { *this = ot; }
            DTR_struct & operator=(const DTR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::DTR;
            }

            // Data
            _cn TEXT_DAT {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class MRR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::MRR;
            MRR_struct()
                : Record(Record::MRR)
            {}
            MRR_struct(const MRR_struct & ot) : Record(Record::MRR) { *this = ot; }
            MRR_struct & operator=(const MRR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::MRR;
            }

            // Data
            _u4 FINISH_T {};
            _c1 DISP_COD {};
            _cn USR_DESC {};
            _cn EXC_DESC {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class SBR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::SBR;
            SBR_struct()
                : Record(Record::SBR)
            {}
            SBR_struct(const SBR_struct & ot) : Record(Record::SBR) { *this = ot; }
            SBR_struct & operator=(const SBR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::SBR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_NUM {};
            _u2 SBIN_NUM {};
            _u4 SBIN_CNT {};
            _c1 SBIN_PF {};
            _cn SBIN_NAM {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class MPR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::MPR;
            MPR_struct()
                : Record(Record::MPR)
            {}
            MPR_struct(const MPR_struct & ot) : Record(Record::MPR) { *this = ot; }
            MPR_struct & operator=(const MPR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::MPR;
            }

            // Data
            _u4         TEST_NUM {};
            _u1         HEAD_NUM {};
            _u1         SITE_NUM {};
            _b1         TEST_FLG {};
            _b1         PARM_FLG {};
            _u2         RTN_ICNT {};
            _u2         RSLT_CNT {};
            _kxn1       RTN_STAT {};
            _kxr4       RTN_RSLT {};
            _cn         TEST_TXT {};
            _cn         ALARM_ID {};
            _cbitset    OPT_FLAG {};
            _i1         RES_SCAL {};
            _i1         LLM_SCAL {};
            _i1         HLM_SCAL {};
            _r4         LO_LIMIT {};
            _r4         HI_LIMIT {};
            _r4         START_IN {};
            _r4         INCR_IN {};
            _kxu2       RTN_INDX {};
            _cn         UNITS {};
            _cn         UNITS_IN {};
            _cn         C_RESFMT {};
            _cn         C_LLMFMT {};
            _cn         C_HLMFMT {};
            _r4         LO_SPEC {};
            _r4         HI_SPEC {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class HBR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::HBR;
            HBR_struct()
                : Record(Record::HBR)
            {}
            HBR_struct(const HBR_struct & ot) : Record(Record::HBR) { *this = ot; }
            HBR_struct & operator=(const HBR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::HBR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_NUM {};
            _u2 HBIN_NUM {};
            _u4 HBIN_CNT {};
            _c1 HBIN_PF {};
            _cn HBIN_NAM {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PTR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PTR;
            PTR_struct()
                : Record(Record::PTR)
            {}
            PTR_struct(const PTR_struct & ot) : Record(Record::PTR) { *this = ot; }
            PTR_struct & operator=(const PTR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PTR;
            }

            // Data
            _u4         TEST_NUM {};
            _u1         HEAD_NUM {};
            _u1         SITE_NUM {};
            _b1         TEST_FLG {};
            _b1         PARM_FLG {};
            _r4         RESULT {};
            _cn         TEST_TXT {};
            _cn         ALARM_ID {};
            _cbitset    OPT_FLAG {};
            _i1         RES_SCAL {};
            _i1         LLM_SCAL {};
            _i1         HLM_SCAL {};
            _r4         LO_LIMIT {};
            _r4         HI_LIMIT {};
            _cn         UNITS {};
            _cn         C_RESFMT {};
            _cn         C_LLMFMT {};
            _cn         C_HLMFMT {};
            _r4         LO_SPEC {};
            _r4         HI_SPEC {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PLR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PLR;
            PLR_struct()
                : Record(Record::PLR)
            {}
            PLR_struct(const PLR_struct & ot) : Record(Record::PLR) { *this = ot; }
            PLR_struct & operator=(const PLR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PLR;
            }

            // Data
            _u2     GRP_CNT {};
            _kxu2   GRP_INDX {};
            _kxu2   GRP_MODE {};
            _kxu1   GRP_RADX {};
            _kxcn   PGM_CHAR {};
            _kxcn   RTN_CHAR {};
            _kxcn   PGM_CHAL {};
            _kxcn   RTN_CHAL {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class RDR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::RDR;
            RDR_struct()
                : Record(Record::RDR)
            {}
            RDR_struct(const RDR_struct & ot) : Record(Record::RDR) { *this = ot; }
            RDR_struct & operator=(const RDR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::RDR;
            }

            // Data
            _u2     NUM_BINS {};
            _kxu2   RTST_BIN {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class WRR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::WRR;
            WRR_struct()
                : Record(Record::WRR)
            {}
            WRR_struct(const WRR_struct & ot) : Record(Record::WRR) { *this = ot; }
            WRR_struct & operator=(const WRR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::WRR;
            }

            // Data
            _u1 HEAD_NUM {};
            _u1 SITE_GRP {};
            _u4 FINISH_T {};
            _u4 PART_CNT {};
            _u4 RTST_CNT {};
            _u4 ABRT_CNT {};
            _u4 GOOD_CNT {};
            _u4 FUNC_CNT {};
            _cn WAFER_ID {};
            _cn FABWF_ID {};
            _cn FRAME_ID {};
            _cn MASK_ID {};
            _cn USR_DESC {};
            _cn EXC_DESC {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class FAR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::FAR;
            FAR_struct()
                : Record(Record::FAR)
            {}
            FAR_struct(const FAR_struct & ot) : Record(Record::FAR) { *this = ot; }
            FAR_struct & operator=(const FAR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::FAR;
            }

            // Data
            _u1 CPU_TYPE = 2;
            _u1 STDF_VER = 4;

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class VUR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::VUR;
            VUR_struct()
                : Record(Record::VUR)
            {}
            VUR_struct(const VUR_struct & ot) : Record(Record::VUR) { *this = ot; }
            VUR_struct & operator=(const VUR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::VUR;
            }

            // Data
            _u1     UPD_CNT {};
           _kxcn    UPD_NAM {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class FTR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::FTR;
            FTR_struct()
                : Record(Record::FTR)
            {}
            FTR_struct(const FTR_struct & ot) : Record(Record::FTR) { *this = ot; }
            FTR_struct & operator=(const FTR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::FTR;
            }

            // Data
            _u4         TEST_NUM {};
            _u1         HEAD_NUM {};
            _u1         SITE_NUM {};
            _b1         TEST_FLG {};
            _cbitset    OPT_FLAG {};
            _u4         CYCL_CNT {};
            _u4         REL_VADR {};
            _u4         REPT_CNT {};
            _u4         NUM_FAIL {};
            _i4         XFAIL_AD {};
            _i4         YFAIL_AD {};
            _i2         VECT_OFF {};
            _u2         RTN_ICNT {};
            _u2         PGM_ICNT {};
            _kxu2       RTN_INDX {};
            _kxn1       RTN_STAT {};
            _kxu2       PGM_INDX {};
            _kxn1       PGM_STAT {};
            _dn         FAIL_PIN {};
            _cn         VECT_NAM {};
            _cn         TIME_SET {};
            _cn         OP_CODE {};
            _cn         TEST_TXT {};
            _cn         ALARM_ID {};
            _cn         PROG_TXT {};
            _cn         RSLT_TXT {};
            _u1         PATG_NUM {};
            _dn         SPIN_MAP {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class PSR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::PSR;
            PSR_struct()
                : Record(Record::PSR)
            {}
            PSR_struct(const PSR_struct & ot) : Record(Record::PSR) { *this = ot; }
            PSR_struct & operator=(const PSR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::PSR;
            }

            // Data
            _b1     CONT_FLG {};
            _u2     PSR_INDX {};
            _cn     PSR_NAME {};
            _b1     OPT_FLG {};
            _u2     TOTP_CNT {};
            _u2     LOCP_CNT {};
            _kxu8   PAT_BGN {};
            _kxu8   PAT_END {};
            _kxcn   PAT_FILE {};
            _kxcn   PAT_LBL {};
            _kxcn   FILE_UID {};
            _kxcn   ATPG_DSC {};
            _kxcn   SRC_ID {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class STR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::STR;
            STR_struct()
                : Record(Record::STR)
            {}
            STR_struct(const STR_struct & ot) : Record(Record::STR) { *this = ot; }
            STR_struct & operator=(const STR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::STR;
            }

            // Data
            _b1     CONT_FLG {};
            _u4     TEST_NUM {};
            _u1     HEAD_NUM {};
            _u1     SITE_NUM {};
            _u2     PSR_REF {};
            _b1     TEST_FLG {};
            _cn     LOG_TYP {};
            _cn     TEST_TXT {};
            _cn     ALARM_ID {};
            _cn     PROG_TXT {};
            _cn     RSLT_TXT {};
            _u1     Z_VAL {};
            _b1     FMU_FLG {};
            _dn     MASK_MAP {};
            _dn     FAL_MAP {};
            _u8     CYC_CNT {};
            _u4     TOTF_CNT {};
            _u4     TOTL_CNT {};
            _u8     CYC_BASE {};
            _u4     BIT_BASE {};
            _u2     COND_CNT {};
            _u2     LIM_CNT {};
            _u1     CYC_SIZE {};
            _u1     PMR_SIZE {};
            _u1     CHN_SIZE {};
            _u1     PAT_SIZE {};
            _u1     BIT_SIZE {};
            _u1     U1_SIZE {};
            _u1     U2_SIZE {};
            _u1     U3_SIZE {};
            _u1     UTX_SIZE {};
            _u2     CAP_BGN {};
            _kxu2   LIM_INDX {};
            _kxu4   LIM_SPEC {};
            _kxcn   COND_LST {};
            _u4     CYCO_CNT {};
            _kxu8   CYC_OFST {};
            _u4     PMR_CNT {};
            _kxu2   PMR_INDX {};
            _u4     CHN_CNT {};
            _kxu4   CHN_NUM {};
            _u4     EXP_CNT {};
            _kxu1   EXP_DATA {};
            _u4     CAP_CNT {};
            _kxu1   CAP_DATA {};
            _u4     NEW_CNT {};
            _kxu1   NEW_DATA {};
            _u4     PAT_CNT {};
            _kxu2   PAT_NUM {};
            _u4     BPOS_CNT {};
            _kxu4   BIT_POS {};
            _u2     USR1_CNT {};
            _kxu4   USR1 {};
            _u2     USR2_CNT {};
            _kxu2   USR2 {};
            _u2     USR3_CNT {};
            _kxu1   USR3 {};
            _u2     TXT_CNT {};
            _kxcn   USER_TXT {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class WCR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::WCR;
            WCR_struct()
                : Record(Record::WCR)
            {}
            WCR_struct(const WCR_struct & ot) : Record(Record::WCR) { *this = ot; }
            WCR_struct & operator=(const WCR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::WCR;
            }

            // Data
            _r4 WAFR_SIZ {};
            _r4 DIE_HT {};
            _r4 DIE_WID {};
            _u1 WF_UNITS {};
            _c1 WF_FLAT {};
            _i2 CENTER_X {};
            _i2 CENTER_Y {};
            _c1 POS_X {};
            _c1 POS_Y {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class GDR_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::GDR;
            GDR_struct()
                : Record(Record::GDR)
            {}
            GDR_struct(const GDR_struct & ot) : Record(Record::GDR) { *this = ot; }
            GDR_struct & operator=(const GDR_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::GDR;
            }

            // Data
            _u2         FLD_CNT {};
            _vn_vector  GEN_DATA {};

            // Returns the size in bytes of the GDR record, not including the header size
            // We default aligned to false here to pretend we're misaligned to be conservative about our max size
            // We also return the final count in the GDR FLC_CNT after writing b0's as well.
            struct GDR_size
            {
                size_t bytes;
                size_t count;
            };
            GDR_size size(bool aligned = false) const;
        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        class BPS_struct : public Record
        {
        public:
            static const Record::TYPES TYPE = Record::BPS;
            BPS_struct()
                : Record(Record::BPS)
            {}
            BPS_struct(const BPS_struct & ot) : Record(Record::BPS) { *this = ot; }
            BPS_struct & operator=(const BPS_struct &) = default;

            Record::TYPES Type() const
            {
                return Record::BPS;
            }

            // Data
            _cn SEQ_NAME {};

        private:
            std::ostream & serialize(std::ostream & strm, Writer & writer) const;
            friend std::ostream & operator<<(std::ostream & ar, const serialize_context & rec);
        };

        // Dispatch implementation
        template<class Func>
        inline void Record::Dispatch(Func func)
        {
            switch(Type())
            {
            case NO_TYPE:
            case CUSTOM_TYPE:
                return;
            case PCR:
                func(Get<PCR_struct>());
                break;
            case ATR:
                func(Get<ATR_struct>());
                break;
            case PGR:
                func(Get<PGR_struct>());
                break;
            case PRR:
                func(Get<PRR_struct>());
                break;
            case PMR:
                func(Get<PMR_struct>());
                break;
            case PIR:
                func(Get<PIR_struct>());
                break;
            case TSR:
                func(Get<TSR_struct>());
                break;
            case WIR:
                func(Get<WIR_struct>());
                break;
            case EPS:
                func(Get<EPS_struct>());
                break;
            case MIR:
                func(Get<MIR_struct>());
                break;
            case SDR:
                func(Get<SDR_struct>());
                break;
            case DTR:
                func(Get<DTR_struct>());
                break;
            case MRR:
                func(Get<MRR_struct>());
                break;
            case SBR:
                func(Get<SBR_struct>());
                break;
            case MPR:
                func(Get<MPR_struct>());
                break;
            case HBR:
                func(Get<HBR_struct>());
                break;
            case PTR:
                func(Get<PTR_struct>());
                break;
            case PLR:
                func(Get<PLR_struct>());
                break;
            case RDR:
                func(Get<RDR_struct>());
                break;
            case WRR:
                func(Get<WRR_struct>());
                break;
            case FAR:
                func(Get<FAR_struct>());
                break;
            case FTR:
                func(Get<FTR_struct>());
                break;
            case WCR:
                func(Get<WCR_struct>());
                break;
            case GDR:
                func(Get<GDR_struct>());
                break;
            case BPS:
                func(Get<BPS_struct>());
                break;
            case VUR:
                func(Get<VUR_struct>());
                break;
            case PSR:
                func(Get<PSR_struct>());
                break;
            case STR:
                func(Get<STR_struct>());
                break;
            }
        }

        template<class Func>
        inline void Record::Dispatch(Func func) const
        {
            switch(Type())
            {
            case NO_TYPE:
            case CUSTOM_TYPE:
                return;
            case PCR:
                func(Get<PCR_struct>());
                break;
            case ATR:
                func(Get<ATR_struct>());
                break;
            case PGR:
                func(Get<PGR_struct>());
                break;
            case PRR:
                func(Get<PRR_struct>());
                break;
            case PMR:
                func(Get<PMR_struct>());
                break;
            case PIR:
                func(Get<PIR_struct>());
                break;
            case TSR:
                func(Get<TSR_struct>());
                break;
            case WIR:
                func(Get<WIR_struct>());
                break;
            case EPS:
                func(Get<EPS_struct>());
                break;
            case MIR:
                func(Get<MIR_struct>());
                break;
            case SDR:
                func(Get<SDR_struct>());
                break;
            case DTR:
                func(Get<DTR_struct>());
                break;
            case MRR:
                func(Get<MRR_struct>());
                break;
            case SBR:
                func(Get<SBR_struct>());
                break;
            case MPR:
                func(Get<MPR_struct>());
                break;
            case HBR:
                func(Get<HBR_struct>());
                break;
            case PTR:
                func(Get<PTR_struct>());
                break;
            case PLR:
                func(Get<PLR_struct>());
                break;
            case RDR:
                func(Get<RDR_struct>());
                break;
            case WRR:
                func(Get<WRR_struct>());
                break;
            case FAR:
                func(Get<FAR_struct>());
                break;
            case FTR:
                func(Get<FTR_struct>());
                break;
            case WCR:
                func(Get<WCR_struct>());
                break;
            case GDR:
                func(Get<GDR_struct>());
                break;
            case BPS:
                func(Get<BPS_struct>());
                break;
            case VUR:
                func(Get<VUR_struct>());
                break;
            case PSR:
                func(Get<PSR_struct>());
                break;
            case STR:
                func(Get<STR_struct>());
                break;
            }
        }
    }
}
