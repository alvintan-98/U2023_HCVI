#pragma once
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include "program_data/LimitTable.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace AsciiIO {
    enum class LimitColumnType
    {
        TNum,
        LLim,
        HLim,
        SWBin,
        LGB,
        HGB,
        Units,
        DlogStr,
        Sim,
        Name,
        Inc,
        End,
        QA_LLim,
        QA_HLim,
        QA_SWBin,
        Skip,
        Samp,
        Samp_Start,
        Samp_Int,
        Prvcy,
        Empty
    };
    struct LimitColumnTypeInfo
    {
        LimitColumnTypeInfo(LimitColumnType ctype = LimitColumnType::Empty, int idx = -1)
            : type(ctype)
            , setIdx(idx)
        {
        }
        LimitColumnType type;
        int             setIdx; // limit set index when type is LLim/HLim/SWBin
    };
    std::string         GetLimitColumnTypeStr(LimitColumnType type, int setIdx);
    LimitColumnTypeInfo GetLimitColumnTypeInfo(const std::string& str);
}}
#pragma GCC visibility pop


namespace stgcore { namespace AsciiIO {
    class LimitCSVFileReader;

    typedef std::vector<std::string> CharStrArr;

    //-----------------------------------------------------------------------------
    class CSVFileError
    {
    public:
        CSVFileError();
        ~CSVFileError();

        bool              hasError() const { return (_errType != None); }
        bool              isWarning() const { return (_errType == Warning); }
        const std::string getErrorMsg() const { return _errStrm.str(); }
        int               curLineNum() const { return _line; }
        void              incLineNum() { ++_line; }

        bool setError(const char* msg, bool addLineNum = true, int line = -1)
        {
            return setErrMsg(msg, addLineNum, false, line);
        }
        bool setError(const std::ostringstream& strm, bool addLineNum = true, int line = -1)
        {
            return setErrMsg(strm.str().c_str(), addLineNum, false, line);
        }
        void setWarning(const char* msg, int line = -1)
        {
            setErrMsg(msg, true, true, line);
        }
        void setWarning(const std::ostringstream& strm, bool addLineNum = true, int line = -1)
        {
            setErrMsg(strm.str().c_str(), addLineNum, true, line);
        }

    private:
        enum Type
        {
            Error,
            Warning,
            None
        };

        // disallow implicit methods
        CSVFileError(const CSVFileError&);
        CSVFileError& operator=(const CSVFileError&);

        bool setErrMsg(const char* msg, bool addLineNum, bool warning, int line);

        std::ostringstream _errStrm;
        Type               _errType;
        int                _line;
    };

    //-----------------------------------------------------------------------------
    class CSVFileHeader
    {
    public:
        enum Key
        {
            Name,
            FileType,
            Revision,
            Date,
            Comment,
            QAEnable,
            QASubFlow,
            QADefaultBin,
            QASampleBin,
            QAStartAfter,
            QAInterval,
            QAStopAfter,
            QARetestCount,
            QAKeepProdPassBin,
            QALimitsRequired,
            QASampleAllSites,
            DowngradingEnable,
            SampleEnable,
            SkipEnable,
            BinPriority,
            ImprovedScaling,
            Undefined
        };

        enum BinPriorityType
        {
            Undef,
            SoftBin,
            ExecutionOrder
        };

        CSVFileHeader(LimitCSVFileReader& reader);
        ~CSVFileHeader();

        Key  getKey() const { return _key; }
        bool downgradingEnabled() const { return _downgradingEnable; }

        Key  setKey(std::string& tok);
        bool setValue(std::string tok, bool removeLeadSpace);
        void load(stgcore::ProgramData::LimitTable& limitTable);

        static const std::string getKeywordStr(Key key) { return KeyStr[key]; }
        static void              addAllKeywords(std::ostringstream& strm);

    private:
        // disallow implicit methods
        CSVFileHeader(const CSVFileHeader&);
        CSVFileHeader& operator=(const CSVFileHeader&);

        bool setEnable(std::string& tok, bool& enable, const char* name);
        bool setQANum(std::string& tok, int& val, const char* name, bool noZero = false);
        bool setBinPriority(std::string& tok);

        std::string _name;
        std::string _fileType;
        std::string _revision;
        std::string _date;
        std::string _comment;

        bool            _qaEnable;
        std::string     _qaSubFlow;
        std::string     _qaBin;
        std::string     _qaSampleBin;
        int             _qaStartAfter;
        int             _qaInterval;
        int             _qaStopAfter;
        int             _qaRetestCount;
        bool            _qaKeepProdPassBin;
        bool            _qaLimitsRequired;
        bool            _qaSampleAllSites;
        bool            _downgradingEnable;
        bool            _skippingEnable;
        bool            _samplingEnable;
        bool            _improvedScaling;
        BinPriorityType _binPriority;

        LimitCSVFileReader& _reader;
        bool                _defined;
        Key                 _key; // current key

        static const std::string KeyStr[]; // string matching Key
        static const int         NumKeys;
    };

    //-----------------------------------------------------------------------------
    class CSVFileLimit
    {
    public:
        CSVFileLimit(LimitCSVFileReader& reader);
        ~CSVFileLimit();

        bool isContinue() const { return _continue; }
        bool hasValue() const { return _testNumber > 0; }
        int  getTestNumber() const { return _testNumber; }
        void setTestNumber(int num) { _testNumber = num; }

        bool setValues(CharStrArr& tokens);
        void copy(const CSVFileLimit& limit, int line);
        void clear();
        bool addContinue(const CSVFileLimit& limit);
        bool load(stgcore::ProgramData::LimitTable& limitTable);

    private:
        typedef std::vector<double>      DoubleArr;
        typedef std::vector<std::string> StringArr;
        typedef std::vector<StringArr>   StringArr2D;

        // disallow implicit methods
        CSVFileLimit();
        CSVFileLimit(const CSVFileLimit&);
        CSVFileLimit& operator=(const CSVFileLimit&);

        bool        convertTestNum(const char* val);
        bool        convertToDouble(const char* val, double& dVal, const char* key) const;
        bool        checkDouble(const char* val, std::string& sVal, const char* key) const;
        bool        convertInc(const char* val);
        bool        convertPrivacy(const char* val);
        bool        convertBool(const char* val, char& var, const char* name);
        bool        convertInt(const char* val, int& var, const char* name);
        bool        setName(const char* val);
        std::string getExprStr(const StringArr& valArr) const;
        bool        addContinueVal(DoubleArr& arr, bool hasVal, double val, const char* msg);
        bool        addContinueVal(StringArr& arr, const std::string& val, const char* msg);
        bool        loadLimit(stgcore::ProgramData::LimitTable& limitTable) const;
        // EVO_Bin*    getSWBinObj(const std::string& swbin) const;

        int         _testNumber;
        StringArr2D _lowLimArr;
        StringArr2D _highLimArr;
        StringArr   _simValArr;
        DoubleArr   _lowGBArr;
        DoubleArr   _highGBArr;
        int         _inc;
        char        _end; // T/F or '\0'
        std::string _units;
        std::string _dlogStr;
        StringArr   _swBin;
        std::string _name;
        StringArr   _qaLowLimArr;
        StringArr   _qaHighLimArr;
        std::string _qaSWBin;
        char        _skipEnable;   // T/F or '\0'
        char        _sampleEnable; // T/F or '\0'
        int         _sampleStartAfter;
        int         _sampleInterval;
        int         _privacy;

        // used during value setting from tokens
        StringArr   _lowLim;
        StringArr   _highLim;
        std::string _simVal;
        double      _lowGB;
        double      _highGB;
        bool        _hasLowGB;
        bool        _hasHighGB;
        std::string _qaLowLim;
        std::string _qaHighLim;

        LimitCSVFileReader& _reader;
        bool                _continue; // TestNum is '@'
        int                 _line;     // save testNumber's line num for error message
    };

    //-----------------------------------------------------------------------------
    class LimitCSVFileReader
    {
    public:
        typedef std::pair<LimitColumnType, int> ParamTypeIdx;
        typedef std::vector<ParamTypeIdx>       ParamTypeArr; // TODO: change to vector<LimitColumnTypeInfo>

        LimitCSVFileReader(const std::string& filename, stgcore::ProgramData::LimitTable& limitTable, std::function<std::string(const std::string&)> func);
        ~LimitCSVFileReader();

        ParamTypeArr& params() { return _params; }
        CSVFileError& error() { return _err; }
        int           curGroup() const { return _curGroup; }
        bool          contWarned() const { return _contWarned; }
        void          setContWarned() { _contWarned = true; }
        int           maxNumLimitSets() const { return _maxNumLimitSets; }
        bool          isDuplicateName(const std::string& name);

        static void                addAllKeywords(std::ostringstream& strm);
        static LimitColumnTypeInfo getLimitSetIdx(const std::string& str);

    private:
        enum ErrorType
        {
            Error,
            Warning,
            None
        };

        // disallow implicit methods
        LimitCSVFileReader();
        LimitCSVFileReader(const LimitCSVFileReader&);
        LimitCSVFileReader& operator=(const LimitCSVFileReader&);

        bool readHeader();
        bool readFormat();
        bool readLimits();
        bool getNextLineTokens(CharStrArr& tokens, bool removeSpace = true);
        bool getNextLine();
        bool processGroup(CharStrArr& tokens, CSVFileLimit& saveLimit);
        void cleanup();
        bool init();
        bool isDuplicate(int testNum);
        bool checkLimitSetIdx(int setIdx, int& maxSetIdx, LimitColumnType type);
        void setupLimitTableCols();

        stgcore::ProgramData::LimitTable&              _limitTable;
        std::function<std::string(const std::string&)> _decryptFunc;
        ParamTypeArr                                   _params;
        CSVFileHeader                                  _fileHeader;
        int                                            _fd;
        std::unique_ptr<std::istream>                  csvFile;
        std::string                                    _currLine; //index for current line in _fileLines
        std::vector<std::string>                       _fileLines;
        int                                            _numLines;
        int                                            _lineMod;
        bool                                           _contWarned; // to warn once for test num continue warning
        CSVFileError                                   _err;
        int                                            _curGroup;
        int                                            _maxNumLimitSets; // max # limit set index
    };

    //-----------------------------------------------------------------------------
    class PrintFormat
    {
    public:
        PrintFormat();
        ~PrintFormat() {}

        void        setInfo(const double& val);
        const char* getFormatStr(double& val) const;

        int  width;
        int  precision;
        int  digits; // digit size before dot
        bool hasExp; // has exponent
    };

    //-----------------------------------------------------------------------------
    class LimitCSVFileWriter
    {
    public:
        LimitCSVFileWriter(const std::string& filename, const stgcore::ProgramData::LimitTable& limitTable, bool isLimitTablePrivate, std::function<std::string(const std::string&)> func);
        ~LimitCSVFileWriter();

        CSVFileError& error() { return _err; }

    private:
        class LimitData
        {
        public:
            LimitData()
                : expr(nullptr)
            {
            }
            ~LimitData() {}
            void init(const stgcore::ProgramData::Field<stgcore::ProgramData::Expression>& ptr)
            {
                expr = (ptr ? &ptr.value() : nullptr);
                arrayValues.clear();
            }
            void init()
            {
                expr = nullptr;
                arrayValues.clear();
            }

            const stgcore::ProgramData::Expression* expr;
            std::vector<double>                     arrayValues;
        };
        typedef std::vector<LimitData> LimitDataArr;
        typedef std::vector<bool>      BoolArr;
        typedef std::vector<double>    FloatArr;

        // disallow implicit methods
        LimitCSVFileWriter();
        LimitCSVFileWriter(const LimitCSVFileWriter&);
        LimitCSVFileWriter& operator=(const LimitCSVFileWriter&);

        bool invalidLimit(const stgcore::ProgramData::Field<stgcore::ProgramData::LimitTable_LimitStruct>& limit) const
        {
            return (!limit || !limit->testNumber || *limit->testNumber < 1);
        }

        void calcFormatInfo();
        void setLimitFormat(const stgcore::ProgramData::Field<stgcore::ProgramData::Expression>& expr);
        void setGBFormat(const std::vector<stgcore::ProgramData::Field<double>>& gb);
        void saveHeader();
        void saveFormat();
        void saveLimits();
        void saveLimits(const std::vector<stgcore::ProgramData::Field<stgcore::ProgramData::LimitTable_LimitStruct>>& limits);
        bool saveLimitLine(const stgcore::ProgramData::LimitTable_LimitStruct& limit);
        void saveBin(const stgcore::ProgramData::Field<stgcore::ProgramData::Bin_Reference>& bin);
        bool getExprData(LimitData& data, const char* msg, char* buf);
        void saveGuardBand(const FloatArr& gb);
        void saveContinue();
        void printArrValue(const LimitData& data, int idx, char* buf = 0);
        void printGuardBand(const FloatArr& gb, int idx);
        // void setupMultiSite(LimitData& data, const char* msg);
        bool checkNumValues(int& numValues, int num, const char* param);

        void myprint(const char* format, ...);
        bool hasUserPrivacyLimits() const;
        bool checkEncrypt() const;
        void setGuardBand(FloatArr& curGB, const std::vector<stgcore::ProgramData::Field<double>>& gb);

        const stgcore::ProgramData::LimitTable&        _limitTable;
        std::function<std::string(const std::string&)> _encFunc;
        bool                                           _isLimitTablePrivate;
        std::unique_ptr<std::ostream>                  _file;
        CSVFileError                                   _err;
        int                                            _curTestNum;
        LimitDataArr                                   _curLowData;
        LimitDataArr                                   _curHighData;
        LimitData                                      _curSimData;
        LimitData                                      _curQALowData;
        LimitData                                      _curQAHighData;
        FloatArr                                       _curLowGB;
        FloatArr                                       _curHighGB;

        int                              _maxNumLimitSets;
        bool                             _doEncrypt;
        bool                             _curEncrypt;
        bool                             _curEncryptCol; // for TestNum & Name columns
        bool                             _keepSpace;     // for header
        std::vector<LimitColumnTypeInfo> _colTypes;

        BoolArr _saveLLim;
        BoolArr _saveHLim;
        BoolArr _saveSWBin;
        bool    _saveSim;
        bool    _saveQALLim;
        bool    _saveQAHLim;
        bool    _savePrivacy;

        PrintFormat _formatTNum;
        PrintFormat _formatLim; // for low/high limits & sim value
        PrintFormat _formatGB;  // for low/high guardbands
        PrintFormat _formatUnits;
        PrintFormat _formatDlogStr;
        PrintFormat _formatSWBin;
        PrintFormat _formatName;
        PrintFormat _formatInc;
        PrintFormat _formatEnd;
        PrintFormat _formatSkipSamp;
        PrintFormat _formatSampStart;
        PrintFormat _formatSampInt;
        PrintFormat _formatPrivacy;
    };
}}
