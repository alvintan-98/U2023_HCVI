#include <algorithm>
//#include <unistd.h>
#include "LimitCSVFile.h"
#include "UTL_LimitTable.h"
#include "include/PrivacyEnum.h"
#include "ascii_io/LimitTableCSVFile.h"
#include "object_load.hxx"
#include "encryption/EncryptionInterface.h"
#include "4gl_tools/ObjectProcessor/BaseSymbolLoadVisitor.h"
#include "expr.hxx"
#include <iomanip>

using namespace std;
using namespace stgcore;

namespace
{
    bool inline invalidLimit(const UTL_LimitStruct *limit)
    {
        return (!limit || limit->GetTestNumber() < 1 || limit->ByObjAccess());
    }

    bool inline invalidExpr(const Expr *expr)
    {
        return (!expr || expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE));
    }

    bool validBinObj(ProgramData::Field<ProgramData::Bin_Reference>& swbin, AsciiIO::LimitCSVResult& res, int testNum = 0)
    {
        if (!swbin || !swbin->name)
            return true;

        ostringstream strm;
        const char*   str = swbin->name->c_str();
        if (strspn(str, "0123456789") == strlen(str)) // bin number
        {
            // get all bin objects
            int maxObject = 1024;
            BaseSymbol *objects[maxObject];
            int numBins = EV_GetObjectPtrList(objects, maxObject, EV_BIN, NULL, TRUE);

            // search bin number
            int swBin = atoi(str);
            for (int idx =0; idx < numBins; ++idx)
            {
                EVO_Bin *bin = static_cast<EVO_Bin *>(objects[idx]);
                if (bin && bin->GetSoftBinNumber() == swBin && bin->GetName())
                {
                    swbin->name = bin->GetName(); // change bin number to name
                    return true;
                }
            }

            strm << "Invalid SW Bin number '" << str << "'"; // not found
        }
        else // bin name
        {
            EVO_Bin *bin = static_cast<EVO_Bin *>(TR_FindSymbol(str, EV_BIN));
            if (bin)
                return true;

            strm << "Invalid SW Bin name '" << str << "'";  // not found
        }

        res.successful = false;
        if (testNum > 0)
            res.message = "TestNumber " + to_string(testNum) + ": ";
        res.message += strm.str();
        return false;
    }

    bool validateLimit(ProgramData::Field<ProgramData::LimitTable_LimitStruct>& limit, AsciiIO::LimitCSVResult& res)
    {
        if (!limit)
            return true;

        int testNum = (limit->testNumber ? *limit->testNumber : 0);
        for (auto& limitset: limit->limitSets)
        {
            if (limitset && !validBinObj(limitset->bin, res, testNum))
                return false;
        }

        if (limit->qaLimitSet && !validBinObj(limit->qaLimitSet->bin, res, testNum))
            return false;

        return true;
    }

    AsciiIO::LimitCSVResult validateBinAndSubFlow(ProgramData::LimitTable& pdLimitTable)
    {
        AsciiIO::LimitCSVResult res;
        res.successful = true;

        if (pdLimitTable.fileHeader)
        {
            auto& header = *pdLimitTable.fileHeader;
            if (header.qaSubFlow && header.qaSubFlow->name &&
                !TR_FindDisplaySymbol(header.qaSubFlow->name->c_str(), EV_SUBFLOW))
            {
                ostringstream strm;
                strm << "Invalid QA SubFlow name '" << *header.qaSubFlow->name << "'";
                res.successful = false;
                res.message    = strm.str();
                return res;
            }
            if (!validBinObj(header.qaBin, res) || !validBinObj(header.qaSampleBin, res))
                return res;
        }

        if (!validateLimit(pdLimitTable.limitDefault, res))
            return res;

        for (auto& grp: pdLimitTable.groups)
        {
            for (auto& limit: grp->limits)
            {
                if (!validateLimit(limit, res))
                    return res;
            }
        }
        for (auto& limit: pdLimitTable.noGroupLimits)
        {
            if (!validateLimit(limit, res))
                return res;
        }

        return res;
    }

    bool isLimitTablePrivate(const UTL_LimitTable& limitTable, const string&filename)
    {
        if (limitTable.GetDerivedPrivacy() == stgcore::Privacy::Private)
            return true;

        // check if there's any other private limit table using the same file
        vector<BaseSymbol*> tables = EV_GetObjectPtrVector(EV_LIMIT_TABLE);
        for (auto table: tables)
        {
            if (table != &limitTable &&
                static_cast<UTL_LimitTable*>(table)->GetCSVFileName(true) == filename &&
                table->GetDerivedPrivacy() == stgcore::Privacy::Private)
                return true;
        }

        return false;
    }

    std::string encryptStr(const std::string& str)
    {
        return Encryption::ToBase64(str, Encryption::StreamKey::Program);
    }

    std::string decryptStr(const std::string& str)
    {
        return Encryption::FromBase64(str, Encryption::StreamKey::Program);
    }


    void evaluateExpr(ProgramData::Field<ProgramData::Expression>& pdExpr,
                      Expr* expr, int testNum, ostringstream& msgStrm, const string& msg)
    {
        if (!pdExpr)
            return;

        if (invalidExpr(expr))
        {
            pdExpr.reset();
            return;
        }

        ev_SiteNumber firstSite = EV_CURTP->GetActiveSites().GetFirstValidSite();
        bool          multiSite = expr->IsStatusFlagSet(MULTI_VALUED);
        ev_SiteNumber site      = (multiSite ? firstSite : 1);
        bool          valid     = true;

        // save evaluated Expr value to the inputString of ProgramData::Expression
        // since it can not be evaluated in the ascii_io library
        switch (expr->GetFundementalType())
        {
        case EXPR_ARRAY: {
            ev_ArrayId arrId = expr->GetArrayId(EV_CURTP->GetActiveSites().GetFirstValidSite());
            ExprFundementalType type = arrId.GetDataType().GetType();
            if (arrId.IsValid() && arrId.GetNumDimensions() <= 1 &&
                (type == EXPR_INTEGER || type == EXPR_UNSIGNED ||
                 type == EXPR_REAL    || type == EXPR_ANY_REAL)) {
                int arrSize = 0;
                if (arrId.MultiSiteEnabled())
                {
                    site      = firstSite;
                    arrSize   = arrId.GetNumPointsInSite(site);
                    multiSite = true;
                }
                else
                {
                    site    = 1;
                    arrSize = arrId.GetNumPoints();
                }

                // create an expr array for multiple values e.g. "Array(1,2,3)"
                ostringstream strm;
                strm << "Array(";
                for (int idx = 0; idx < arrSize; ++idx)
                    strm << scientific << setprecision(10) << 
                    arrId.GetFloatValue(idx, site) << (idx < arrSize - 1 ? "," : "");
                strm << ")";
                pdExpr->inputString = strm.str();
            }
            else
                valid = false;
            break;
        }

        case EXPR_REAL:
        case EXPR_ANY_REAL: {
            double val = expr->GetValue(site);
            stringstream ss;
            // LimitTableCSVFile will 'pretty' up the value later
            ss << scientific << setprecision(10) << val;
            pdExpr->inputString = ss.str();
            break;
        }

        case EXPR_INTEGER: {
            int ival = expr->GetIntValue(site);
            if (ival == TR_NO_INT)
                valid = false;
            else
                pdExpr->inputString = to_string(ival);
            break;
        }

        case EXPR_UNSIGNED: {
            unsigned32 uval;
            valid = expr->GetUnsignedValue(uval, site);
            if (valid)
                pdExpr->inputString = to_string(uval);
            break;
        }

        default:
            valid = false;
            break;
        }

        /* this is checked in ascii_io
        if (!valid) // invalid type
            msgStrm << "\n  Warning: TestNumber '" << testNum << "': Not saved due to unsupported "
                    << msg << " type in CSV. Supported types are Float, Int, and Unsigned.";
        */
        if (valid && multiSite)
            msgStrm << "\n  Warning: TestNumber '" << testNum << "': " << msg
                    << " has multi-site values and only the first valid site value is saved";
    }
}

void LimitCSVFile::setupLimitTableCols(UTL_LimitTable &limitTable, const ProgramData::LimitTable& ltable)
{
    vector<UTL_LimitStruct::ColumnType> colTypes;
    vector<int>                         setIdxArr;

    colTypes.reserve(ltable.csvColumns.size());
    setIdxArr.reserve(ltable.csvColumns.size());
    int maxNumSetId = 0;

    // to only enable columns defined in csv
    for (auto& col : ltable.csvColumns)
    {
        AsciiIO::LimitColumnTypeInfo colType = AsciiIO::GetLimitColumnTypeInfo(*col);
        UTL_LimitStruct::ColumnType  colIdx;
        switch (colType.type)
        {
        case AsciiIO::LimitColumnType::TNum      : colIdx = UTL_LimitStruct::TestNum;          break;
        case AsciiIO::LimitColumnType::LLim      : colIdx = UTL_LimitStruct::LowLimit;         break;
        case AsciiIO::LimitColumnType::HLim      : colIdx = UTL_LimitStruct::HighLimit;        break;
        case AsciiIO::LimitColumnType::LGB       : colIdx = UTL_LimitStruct::LowGuardBand;     break;
        case AsciiIO::LimitColumnType::HGB       : colIdx = UTL_LimitStruct::HighGuardBand;    break;
        case AsciiIO::LimitColumnType::Units     : colIdx = UTL_LimitStruct::Units;            break;
        case AsciiIO::LimitColumnType::DlogStr   : colIdx = UTL_LimitStruct::DlogText;         break;
        case AsciiIO::LimitColumnType::SWBin     : colIdx = UTL_LimitStruct::FailBin;          break;
        case AsciiIO::LimitColumnType::Sim       : colIdx = UTL_LimitStruct::SimValue;         break;
        case AsciiIO::LimitColumnType::Name      : colIdx = UTL_LimitStruct::Name;             break;
        case AsciiIO::LimitColumnType::Inc       : colIdx = UTL_LimitStruct::IncrementBy;      break;
        case AsciiIO::LimitColumnType::End       : colIdx = UTL_LimitStruct::ArrayEnd;         break;
        case AsciiIO::LimitColumnType::QA_LLim   : colIdx = UTL_LimitStruct::QALowLimit;       break;
        case AsciiIO::LimitColumnType::QA_HLim   : colIdx = UTL_LimitStruct::QAHighLimit;      break;
        case AsciiIO::LimitColumnType::QA_SWBin  : colIdx = UTL_LimitStruct::QABin;            break;
        case AsciiIO::LimitColumnType::Skip      : colIdx = UTL_LimitStruct::SkipEnable;       break;
        case AsciiIO::LimitColumnType::Samp      : colIdx = UTL_LimitStruct::SampleEnable;     break;
        case AsciiIO::LimitColumnType::Samp_Start: colIdx = UTL_LimitStruct::SampleStartAfter; break;
        case AsciiIO::LimitColumnType::Samp_Int  : colIdx = UTL_LimitStruct::SampleInterval;   break;
        case AsciiIO::LimitColumnType::Prvcy     : colIdx = UTL_LimitStruct::Privacy;          break;
        default: continue;
        }
        colTypes.push_back(colIdx);
        setIdxArr.push_back(colType.setIdx);
        maxNumSetId = max(maxNumSetId, colType.setIdx + 1);
    }

    limitTable.SetupCols(colTypes, setIdxArr, maxNumSetId); // set csv column orders
}

void LimitCSVFile::buildCsvColumns(ProgramData::LimitTable& pdLimitTable, const UTL_LimitTable &limitTable)
{
    // get enabled columns - always save TNUM
    int maxNumLimitSets = limitTable.GetMaxNumLimitSets();
    std::vector<bool> saveLLim(maxNumLimitSets);
    std::vector<bool> saveHLim(maxNumLimitSets);
    std::vector<bool> saveSWBin(maxNumLimitSets);
    bool saveLow  = false;
    bool saveHigh = false;
    for (int setIdx = 0; setIdx < maxNumLimitSets; ++setIdx) {
        saveLLim[setIdx]  = limitTable.IsColumnEnabled(UTL_LimitStruct::LowLimit, setIdx);
        saveHLim[setIdx]  = limitTable.IsColumnEnabled(UTL_LimitStruct::HighLimit, setIdx);
        saveSWBin[setIdx] = limitTable.IsColumnEnabled(UTL_LimitStruct::FailBin, setIdx);
        if (saveLLim[setIdx]) saveLow  = true;
        if (saveHLim[setIdx]) saveHigh = true;
    }
    bool saveLGB       = saveLow && limitTable.IsColumnEnabled(UTL_LimitStruct::LowGuardBand);
    bool saveHGB       = saveHigh && limitTable.IsColumnEnabled(UTL_LimitStruct::HighGuardBand);
    bool saveUnits     = limitTable.IsColumnEnabled(UTL_LimitStruct::Units);
    bool saveDlogStr   = limitTable.IsColumnEnabled(UTL_LimitStruct::DlogText);
    bool saveSim       = limitTable.IsColumnEnabled(UTL_LimitStruct::SimValue);
    bool saveName      = limitTable.IsColumnEnabled(UTL_LimitStruct::Name);
    bool saveInc       = limitTable.IsColumnEnabled(UTL_LimitStruct::IncrementBy);
    bool saveEnd       = limitTable.IsColumnEnabled(UTL_LimitStruct::ArrayEnd);
    bool saveQALLim    = limitTable.IsColumnEnabled(UTL_LimitStruct::QALowLimit);
    bool saveQAHLim    = limitTable.IsColumnEnabled(UTL_LimitStruct::QAHighLimit);
    bool saveQASWBin   = limitTable.IsColumnEnabled(UTL_LimitStruct::QABin);
    bool saveSkip      = limitTable.IsColumnEnabled(UTL_LimitStruct::SkipEnable);
    bool saveSamp      = limitTable.IsColumnEnabled(UTL_LimitStruct::SampleEnable);
    bool saveSampStart = limitTable.IsColumnEnabled(UTL_LimitStruct::SampleStartAfter);
    bool saveSampInt   = limitTable.IsColumnEnabled(UTL_LimitStruct::SampleInterval);
    bool savePrivacy   = limitTable.IsPrivacyColumnEnabled();

    int numCols = limitTable.GetNumCols();
    pdLimitTable.csvColumns.reserve(numCols);
    for (int idx = 0; idx < numCols; ++idx)
    {
        AsciiIO::LimitColumnType type = AsciiIO::LimitColumnType::Empty;
        int                      setIdx;
        switch (limitTable.GetColType(idx, setIdx))
        {
        case UTL_LimitStruct::TestNum:
            type = AsciiIO::LimitColumnType::TNum;
            break;

        case UTL_LimitStruct::LowLimit:
            if (saveLLim[setIdx])
                type = AsciiIO::LimitColumnType::LLim;
            break;

        case UTL_LimitStruct::HighLimit:
            if (saveHLim[setIdx])
                type = AsciiIO::LimitColumnType::HLim;
            break;

        case UTL_LimitStruct::Units:
            if (saveUnits)
                type = AsciiIO::LimitColumnType::Units;
            break;

        case UTL_LimitStruct::DlogText:
            if (saveDlogStr)
                type = AsciiIO::LimitColumnType::DlogStr;
            break;

        case UTL_LimitStruct::FailBin:
            if (saveSWBin[setIdx])
                type = AsciiIO::LimitColumnType::SWBin;
            break;

        case UTL_LimitStruct::SimValue:
            if (saveSim)
                type = AsciiIO::LimitColumnType::Sim;
            break;

        case UTL_LimitStruct::Name:
            if (saveName)
                type = AsciiIO::LimitColumnType::Name;
            break;

        case UTL_LimitStruct::IncrementBy:
            if (saveInc)
                type = AsciiIO::LimitColumnType::Inc;
            break;

        case UTL_LimitStruct::ArrayEnd:
            if (saveEnd)
                type = AsciiIO::LimitColumnType::End;
            break;

        case UTL_LimitStruct::QALowLimit:
            if (saveQALLim)
                type = AsciiIO::LimitColumnType::QA_LLim;
            break;

        case UTL_LimitStruct::QAHighLimit:
            if (saveQAHLim)
                type = AsciiIO::LimitColumnType::QA_HLim;
            break;

        case UTL_LimitStruct::QABin:
            if (saveQASWBin)
                type = AsciiIO::LimitColumnType::QA_SWBin;
            break;

        case UTL_LimitStruct::SkipEnable:
            if (saveSkip)
                type = AsciiIO::LimitColumnType::Skip;
            break;

        case UTL_LimitStruct::SampleEnable:
            if (saveSamp)
                type = AsciiIO::LimitColumnType::Samp;
            break;

        case UTL_LimitStruct::SampleStartAfter:
            if (saveSampStart)
                type = AsciiIO::LimitColumnType::Samp_Start;
            break;

        case UTL_LimitStruct::SampleInterval:
            if (saveSampInt)
                type = AsciiIO::LimitColumnType::Samp_Int;
            break;

        case UTL_LimitStruct::Privacy:
            if (savePrivacy)
                type = AsciiIO::LimitColumnType::Prvcy;
            break;

        case UTL_LimitStruct::LowGuardBand:
            if (saveLGB)
                type = AsciiIO::LimitColumnType::LGB;
            break;

        case UTL_LimitStruct::HighGuardBand:
            if (saveHGB)
                type = AsciiIO::LimitColumnType::HGB;
            break;

        default:
            break;
        }
        if (type != AsciiIO::LimitColumnType::Empty)
            pdLimitTable.csvColumns.push_back(AsciiIO::GetLimitColumnTypeStr(type, setIdx));
    }

    // add privacy column if needed
    if (!savePrivacy && limitTable.HasUserPrivacyLimits())
        pdLimitTable.csvColumns.push_back(AsciiIO::GetLimitColumnTypeStr(AsciiIO::LimitColumnType::Prvcy, -1));
}

void LimitCSVFile::evaluateLimits(vector<ProgramData::Field<ProgramData::LimitTable_LimitStruct>>& pdLimits,
                                  UTL_LimitTable&        limitTable,
                                  const LimitTableGroup* group,
                                  ostringstream&         msgStrm)
{
    size_t maxNumLimitSets = limitTable.GetMaxNumLimitSets();
    int    numGrpLimits    = group->GetNumLimits();
    for (int idx = 0; idx < numGrpLimits; ++idx)
    {
        const UTL_LimitStruct *limit = limitTable.GetLimitById(group->GetLimitId(idx));

        // skip if invalid test number or created by object access
        if (invalidLimit(limit))
          continue;

        // find matching test number
        int testNum = limit->GetTestNumber();
        for (auto& pdLimit: pdLimits)
        {
            if (!pdLimit || !pdLimit->testNumber || *pdLimit->testNumber != testNum)
                continue;

            evaluateExpr(pdLimit->simValue, limit->GetSimValueInternal(), testNum, msgStrm, "Sim Value");

            auto& limitSets = pdLimit->limitSets;
            int    num      = min(maxNumLimitSets, limitSets.size());
            for (int setIdx = 0; setIdx < num; ++setIdx)
            {
                if (!limitSets[setIdx])
                    continue;

                char lbuf[64], hbuf[64];
                sprintf(lbuf, "LLIM%d", setIdx);
                sprintf(hbuf, "HLIM%d", setIdx);
                auto& limitset = *limitSets[setIdx];
                evaluateExpr(limitset.lowLimit, limit->GetLowLimitInternal(setIdx), testNum, msgStrm, lbuf);
                evaluateExpr(limitset.highLimit, limit->GetHighLimitInternal(setIdx), testNum, msgStrm, hbuf);
            }

            if (pdLimit->qaLimitSet)
            {
                evaluateExpr(pdLimit->qaLimitSet->lowLimit, limit->GetQALowLimitInternal(), testNum, msgStrm, "QA Low Limit");
                evaluateExpr(pdLimit->qaLimitSet->highLimit, limit->GetQAHighLimitInternal(), testNum, msgStrm, "QA High Limit");
            }
            break;
        }
    }
}


AsciiIO::LimitCSVResult LimitCSVFile::ReadFile(const string &filename, UTL_LimitTable &limitTable)
{
    // read csv file to ProgramData::LimitTable
    ProgramData::LimitTable pdLimitTable;
    pdLimitTable.name = limitTable.GetName();
    AsciiIO::LimitCSVResult res = (Encryption::IsProtectedProgram()
                                ? AsciiIO::ReadLimitCSVFile(pdLimitTable, filename, decryptStr)
                                : AsciiIO::ReadLimitCSVFile(pdLimitTable, filename));
    if (!res.successful)
        return res;
    string warning = res.message;

    // validate bin name/soft bin number and subflow name.
    // aso convert bin number to bin name.
    res = validateBinAndSubFlow(pdLimitTable);
    if (!res.successful)
    {
        if (warning.empty())
        {
            ostringstream strm;
            strm << "Error in loading a LimitTable CSV file\n\n"
                 << "  LimitTable: " << limitTable.GetName() << endl
                 << "  CSV File  : " << filename << endl
                 << "  " << res.message << "\n ";
            res.message = strm.str();
        }
        else
            res.message = warning + res.message;
        return res;
    }
    res.message = warning + res.message;

    // clear current limits & file header before loading the file
    limitTable.ClearLimits(true);

    // load to UTL_LimitTable
    ObjectProcessor::BaseSymbolLoadVisitor visitor(&limitTable);
    pdLimitTable.accept(visitor);

    // setup limit table columns to display
    setupLimitTableCols(limitTable, pdLimitTable);

    return res;
}

// defined in aio_limittable.cxx
extern std::shared_ptr<ProgramData::LimitTable> GetLimitTable(const BaseSymbol*, bool);

AsciiIO::LimitCSVResult LimitCSVFile::WriteFile(const string &filename, UTL_LimitTable &limitTable)
{
    // back up the current file if exists
    ObjectProcess::backup_a_file(filename.c_str());

    // load UTL_LimitTable to ProgramData::LimitTable
    AsciiIO::LimitCSVResult res;
    std::shared_ptr<ProgramData::LimitTable> ptr;
    try {
        ptr = GetLimitTable(&limitTable, true); // true to ignore csv file name in limitTable
    }
    catch (std::exception& ex)
    {
        res.successful = false;
        res.message    = string("Failed to load UTL_LimitTable to ProgramData LimitTable: ") + ex.what();
        return res;
    }

    ProgramData::LimitTable& pdLimitTable = *ptr.get();

    // evaluate Expr values and save to inputString for WriteLimitCSVFile
    ostringstream strm;
    int numGroups = limitTable.GetNumGroups();
    int namedIdx  = 0;
    for (int idx = 0; idx < numGroups; ++idx)
    {
        const LimitTableGroup* group = limitTable.GetGroup(idx);
        if (!group)
            continue;

        const char* name = group->GetName();
        if (name)
        {
            for (auto& grp: pdLimitTable.groups)
            {
                if (*grp->name == name)
                    evaluateLimits(grp->limits, limitTable, group, strm);
            }
        }
        else
            evaluateLimits(pdLimitTable.noGroupLimits, limitTable, group, strm);
    }
    string msg = strm.str();

    // build csvColumns
    buildCsvColumns(pdLimitTable, limitTable);

    if (Encryption::IsProtectedProgram())
    {
        // check if limit table is private
        bool isPrivate = isLimitTablePrivate(limitTable, filename);
        res = AsciiIO::WriteLimitCSVFile(pdLimitTable, filename, isPrivate, encryptStr);
    }
    else
        res = AsciiIO::WriteLimitCSVFile(pdLimitTable, filename);

    if (!msg.empty())
    {
        if (res.message.empty())
        {
            strm.str(""); // clear
            strm << "Error in saving a LimitTable CSV file\n\n"
                 << "  LimitTable: " << limitTable.GetName() << endl
                 << "  CSV File  : " << filename << msg << "\n ";
            res.message = strm.str();
        }
        else
            res.message += msg;
    }

    return res;
}
