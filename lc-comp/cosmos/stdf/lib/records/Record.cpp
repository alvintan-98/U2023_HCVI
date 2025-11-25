#include "STDFv4.h"

namespace LTXC
{
    namespace STDFv4
    {
        const char * RecordTypeName(Record::TYPES type)
        {
            switch ( type )
            {
            case Record::NO_TYPE: return "NO_TYPE";
            case Record::CUSTOM_TYPE: return "CUSTOM_TYPE";
            case Record::PCR: return "PCR";
            case Record::ATR: return "ATR";
            case Record::PGR: return "PGR";
            case Record::PRR: return "PRR";
            case Record::PMR: return "PMR";
            case Record::PIR: return "PIR";
            case Record::TSR: return "TSR";
            case Record::WIR: return "WIR";
            case Record::EPS: return "EPS";
            case Record::MIR: return "MIR";
            case Record::SDR: return "SDR";
            case Record::DTR: return "DTR";
            case Record::MRR: return "MRR";
            case Record::SBR: return "SBR";
            case Record::MPR: return "MPR";
            case Record::HBR: return "HBR";
            case Record::PTR: return "PTR";
            case Record::PLR: return "PLR";
            case Record::RDR: return "RDR";
            case Record::WRR: return "WRR";
            case Record::FAR: return "FAR";
            case Record::FTR: return "FTR";
            case Record::WCR: return "WCR";
            case Record::GDR: return "GDR";
            case Record::BPS: return "BPS";
            case Record::VUR: return "VUR";
            case Record::PSR: return "PSR";
            case Record::STR: return "STR";               
            }
            return "UNKNOWN_TYPE";
        }

        bool Record::IsContinued() const
        {
            switch(type)
            {
                case Record::STR:
                {
                    auto & rec = static_cast<STR_struct const &>(*this);
                    return rec.CONT_FLG ? true : false;
                }
                case Record::PSR:
                {
                    auto & rec = static_cast<PSR_struct const &>(*this);
                    return rec.CONT_FLG ? true : false;                    
                }
                default:
                    return false;
            }
        }

        namespace
        {
            void AppendToSTR(STR_struct & rec, STR_struct const & from)
            {
                int len = from.CYCO_CNT;
                if (len > 0) {
                    int offs = rec.CYCO_CNT;
                    rec.CYCO_CNT += len;
                    rec.CYC_OFST.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.CYC_OFST[offs + ii] = from.CYC_OFST[ii];
                }
                len = from.PMR_CNT;
                if (len > 0) {
                    int offs = rec.PMR_CNT;
                    rec.PMR_CNT += len;
                    rec.PMR_INDX.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.PMR_INDX[offs + ii] = from.PMR_INDX[ii];
                }
                len = from.CHN_CNT;
                if (len > 0) {
                    int offs = rec.CHN_CNT;
                    rec.CHN_CNT += len;
                    rec.CHN_NUM.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.CHN_NUM[offs + ii] = from.CHN_NUM[ii];
                }
                len = from.EXP_CNT;
                if (len > 0) {
                    int offs = rec.EXP_CNT;
                    rec.EXP_CNT += len;
                    rec.EXP_DATA.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.EXP_DATA[offs + ii] = from.EXP_DATA[ii];
                }
                len = from.CAP_CNT;
                if (len > 0) {
                    int offs = rec.CAP_CNT;
                    rec.CAP_CNT += len;
                    rec.CAP_DATA.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.CAP_DATA[offs + ii] = from.CAP_DATA[ii];
                }
                len = from.NEW_CNT;
                if (len > 0) {
                    int offs = rec.NEW_CNT;
                    rec.NEW_CNT += len;
                    rec.NEW_DATA.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.NEW_DATA[offs + ii] = from.NEW_DATA[ii];
                }
                len = from.PAT_CNT;
                if (len > 0) {
                    int offs = rec.PAT_CNT;
                    rec.PAT_CNT += len;
                    rec.PAT_NUM.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.PAT_NUM[offs + ii] = from.PAT_NUM[ii];
                }
                len = from.BPOS_CNT;
                if (len > 0) {
                    int offs = rec.BPOS_CNT;
                    rec.BPOS_CNT += len;
                    rec.BIT_POS.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.BIT_POS[offs + ii] = from.BIT_POS[ii];
                }
                len = from.USR1_CNT;
                if (len > 0) {
                    int offs = rec.USR1_CNT;
                    rec.USR1_CNT += len;
                    rec.USR1.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.USR1[offs + ii] = from.USR1[ii];
                }
                len = from.USR2_CNT;
                if (len > 0) {
                    int offs = rec.USR2_CNT;
                    rec.USR2_CNT += len;
                    rec.USR2.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.USR2[offs + ii] = from.USR2[ii];
                }
                len = from.USR3_CNT;
                if (len > 0) {
                    int offs = rec.USR3_CNT;
                    rec.USR3_CNT += len;
                    rec.USR3.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.USR3[offs + ii] = from.USR3[ii];
                }
                len = from.TXT_CNT;
                if (len > 0) {
                    int offs = rec.TXT_CNT;
                    rec.TXT_CNT += len;
                    rec.USER_TXT.resize(offs + len);
                    for (int ii = 0; ii < len; ii++)
                        rec.USER_TXT[offs + ii] = from.USER_TXT[ii];
                }
                rec.CONT_FLG = from.CONT_FLG;
            }
            void AppendToPSR(PSR_struct & rec, PSR_struct const & from)
            {
                int len = from.LOCP_CNT;
                if (len > 0) {
                    int offs = rec.LOCP_CNT;
                    rec.LOCP_CNT += len;
                    rec.PAT_BGN.resize(offs + len);
                    rec.PAT_END.resize(offs + len);
                    rec.PAT_FILE.resize(offs + len);
                    if ((rec.OPT_FLG & 0x1) == 0) rec.PAT_LBL.resize(offs + len);
                    if ((rec.OPT_FLG & 0x2) == 0) rec.FILE_UID.resize(offs + len);
                    if ((rec.OPT_FLG & 0x4) == 0) rec.ATPG_DSC.resize(offs + len);
                    if ((rec.OPT_FLG & 0x8) == 0) rec.SRC_ID.resize(offs + len);
                    for (int ii = 0; ii < len; ii++) {
                        rec.PAT_BGN[offs + ii] = from.PAT_BGN[ii];
                        rec.PAT_END[offs + ii] = from.PAT_END[ii];
                        rec.PAT_FILE[offs + ii] = from.PAT_FILE[ii];
                        if ((rec.OPT_FLG & 0x1) == 0) rec.PAT_LBL[offs + ii] = from.PAT_LBL[ii];
                        if ((rec.OPT_FLG & 0x2) == 0) rec.FILE_UID[offs + ii] = from.FILE_UID[ii];
                        if ((rec.OPT_FLG & 0x4) == 0) rec.ATPG_DSC[offs + ii] = from.ATPG_DSC[ii];
                        if ((rec.OPT_FLG & 0x8) == 0) rec.SRC_ID[offs + ii] = from.SRC_ID[ii];
                    }
                }
                rec.CONT_FLG = from.CONT_FLG;
            }
        }

        void Record::Append(const std::shared_ptr<LTXC::STDFv4::Record> &ot)
        {
            if (!ot)
                return;
            
            Record const & otRec = *ot;

            // If the input record isn't the same type as this record, error
            if (otRec.type != type)
                throw std::runtime_error(std::string("Error: can not append record of type ") + RecordTypeName(otRec.type) + " to record of type " + RecordTypeName(type));

            switch(type)
            {
                case Record::STR:
                {
                    auto & rec = static_cast<STR_struct&>(*this);
                    auto & newRec = static_cast<STR_struct const &>(otRec);
                    AppendToSTR(rec, newRec);
                    break;
                }
                case Record::PSR:
                {
                    auto & rec = static_cast<PSR_struct&>(*this);
                    auto & newRec = static_cast<PSR_struct const &>(otRec);
                    AppendToPSR(rec, newRec);
                    break;
                }
                default: break;
            }
        }


        std::ostream & operator<<(std::ostream & strm, Record::TYPES type)
        {
            strm << RecordTypeName(type);
            return strm;
        }

    }
}
