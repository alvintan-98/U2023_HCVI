////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sys/stat.h>
#include <errno.h>
#include "RunTimeData.hxx"
#include "UTL_UTest.h"
#include "UNO_Shmoo.h"
#include "Unison.h"
#include "UTL_ShmooFormatter.h"
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"
#include "DLLFileStatus.hxx"
#include "UTL_TracerExtensions.h"

using namespace std;

// UTL namespace
namespace UTL
{
  // static variable
  StringS ShmooFormatter::OutputPath;

  //--------------------------------------------------------------------------
  ShmooFormatter::ShmooFormatter(const StringS& name) : Name(name)
  {
    UTL_TRACE_OBJECTS_NONCONST();
    ShmooFormatterManager::AddFormatter(this);
  }

  //--------------------------------------------------------------------------
  ShmooFormatter::~ShmooFormatter()
  {
    UTL_TRACE_OBJECTS_NONCONST();
    ShmooFormatterManager::RemoveFormatter(this);
  }

  //--------------------------------------------------------------------------
  StringS ShmooFormatter::GetName() const
  {
    UTL_TRACE_OBJECTS_CONST();
    return Name;
  }

  //--------------------------------------------------------------------------
  void ShmooFormatter::SetOutputPath(const StringS& path)
  {
    UTL_TRACE_OBJECTS_NONCONST();
    OutputPath = path;
  }

  //--------------------------------------------------------------------------
  StringS ShmooFormatter::GetOutputPath()
  {
    UTL_TRACE_OBJECTS_CONST();
    return OutputPath;
  }
}


////////////////////////////////////////////////////////////////////////////////
// Built-in Formatters
////////////////////////////////////////////////////////////////////////////////

namespace {
  const char *ErrHdr = "Cannot execute Formatter";

  //--------------------------------------------------------------------------
  void getUnits(char *units, EVO_Axis *axis)
  {
    const char *unit = axis->GetVarianceUnit(0);
    if (unit) {
      strncpy(units, unit, 3); // truncate units to 3 characters maximum
      units[3] = '\0';
    }
    else
      strcpy(units, "");
  }

  //--------------------------------------------------------------------------
  // AxisInfo Class
  //--------------------------------------------------------------------------
  class AxisInfo {
  public:
    AxisInfo(EVO_Axis *ax, bool scan) : axis(ax) {
      numSteps = axis->GetNumberOfSteps();
      start    = axis->GetStartValue(0);
      stop     = axis->GetStopValue(0);
      inc      = (stop - start) / numSteps;
      getUnits(units, axis);

      if (scan) {
        numDispSteps = (numSteps - 1) / 10 + 1; // round up to next 10
        presentVal   = getPresentValue(axis);
      }
      else {
        numDispSteps = 0;
        presentVal   = 0.0;
      }
    }

    EVO_Axis *axis;
    int       numSteps;
    float     start;
    float     stop;
    float     inc;
    char      units[5];
    int       numDispSteps;
    float     presentVal;

  private:
    float getPresentValue(const EVO_Axis *axis) {
      // if all values are same return the value otherwise return TR_MULTI_FLOAT
      double value      = TR_NO_FLOAT;
      int    numSendTos = axis->GetNumSendTos(0);
      for (int idx = 0; idx < numSendTos; ++idx) {
        const char *param = axis->GetSendTo(0, idx);
        if (!param)
          continue;

        double tmpVal;
        if (InstantExpr(param, EXPR_ANY, tmpVal)) {
          if (value == TR_NO_FLOAT)
            value = tmpVal;
          else if (value != tmpVal)
            return TR_MULTI_FLOAT;
        }
      }

      return (float)value;
    }
  };

  //--------------------------------------------------------------------------
  inline bool emptyStr(const char *str) { return (!str || !*str); }

  //--------------------------------------------------------------------------
  inline bool validVal(double val)
         { return (val != TR_NO_INT && val != TR_NO_FLOAT && val != BAD_FLOAT_NUMBER); }

  //--------------------------------------------------------------------------
  inline bool validResult(UTL::TM_RESULT res)
         { return (res == UTL::TM_PASS || res == UTL::TM_FAIL); }

  //--------------------------------------------------------------------------
  const char *getTestGrp()
  {
    EVO_FlowNode *node = ev_RunTime.GetEVOFlowNode();
    return (node ? node->GetDisplayName() : "");
  }

  //--------------------------------------------------------------------------
  const char *getFirstParam(char *buf, EVO_Axis *axis, int numSpaces)
  {
    const char *name = (axis ? axis->GetSendTo(0, 0) : 0);
    if (!name)
      return "";

    int len = strlen(name);
    if (len <= numSpaces)
      return name;

    strcpy(buf, name);
    strcpy(buf + numSpaces - 3, "...");
    return buf;
  }

  //--------------------------------------------------------------------------
  void getPinList(int *pinList, EV_Pgid pgid)
  {
    if (pgid.Valid()) {
      int  numPins = 1;
      int *pins    = pgid.GetPinList(numPins);
      memcpy(pinList, pins, numPins * sizeof(int));
    }
  }

  //--------------------------------------------------------------------------
  bool validateShmoo(const Shmoo &shmoo, const char *formatter)
  {
    char buf[1024];

    if (!shmoo.Valid()) {
      snprintf(buf, 1024, "%s %s: Invalid shmoo", ErrHdr, formatter);
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return false;
    }

    int numAxes = shmoo.GetNumberOfAxes();
    if (numAxes < 1 || numAxes > 2) { // supports upto 2 Axes only
      snprintf(buf, 1024, "%s %s: Shmoo %s has %s", ErrHdr, formatter,
               (const char *)shmoo.GetName(),
               (numAxes < 1 ? "no Axes" : "more than 2 Axes"));
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return false;
    }

    if (shmoo.GetData().GetResultCount() < 1) {
      snprintf(buf, 1024, "%s %s: Shmoo %s has no result data in ShmooData",
               ErrHdr, formatter, (const char *)shmoo.GetName());
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return false;
    }

    return true;
  }

  //--------------------------------------------------------------------------
  bool validateAxis(EVO_Axis *axis, const char *formatter)
  {
    if (!axis)
      return false;

    char err[512] = "";
    if (axis->GetNumberOfSteps() < 1)
      strcpy(err, "NumberSteps is zero");
    else if (axis->GetNumVariances() < 1)
      strcpy(err, "No Variance is defined");
    else if (!validVal(axis->GetStartValue(0)))
      strcpy(err, "Start value is not valid"); 
    else if (!validVal(axis->GetStopValue(0)))
      strcpy(err, "Stop value is not valid"); 

    if (*err) {
      char buf[1024];
      snprintf(buf, 1024, "%s %s: Axis %s is invalid: %s",
               ErrHdr, formatter, axis->GetName(), err);
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return false;
    }

    return true;
  }

  //--------------------------------------------------------------------------
  void outputAxis(FILE *file, const EVO_Axis *axis, char xy)
  {
    if (!axis)
      return;

    // build parameter names
    std::string params;
    int         num = axis->GetNumSendTos(0);
    for (int idx = 0; idx < num; ++idx) {
      if (idx > 0)
        params += ", ";
      params += axis->GetSendTo(0, idx);
    }

    const char *title = axis->GetTitle();
    fprintf(file, "%c axis title             : %s\n", xy, (title ? title : ""));
    fprintf(file, "%c axis parameters tested : %s\n", xy, params.c_str());
  }

  //--------------------------------------------------------------------------
  void outputHeader(FILE *file, const UNO_Shmoo &shmooObj, int site)
  {
    char   timeStr[128];
    time_t now = time(0);
    tm t;
    strftime(timeStr, 128, "%a %b %d %H:%M:%S %Z %Y", localtime_r(&now, &t));

    fprintf(file, "\n*** Characterization Data ***\n");
    fprintf(file, "Program                  : %s\n", EV_NS(EV_CURTP->GetProgName()));
    fprintf(file, "Device                   : %s\n", EV_NS(EV_CURTP->GetDevice()));
    fprintf(file, "Serial Number            : %d\n", EV_CURTP->GetNextSerial(site));
    fprintf(file, "Test                     : %s\n", getTestGrp());
    fprintf(file, "TestId                   : %s\n", EV_NS(EV_CURTP->GetTestId()));
    fprintf(file, "Algorithm                : %s\n", EV_NS(shmooObj.GetAlgorithm(true)));
    fprintf(file, "Time                     : %s\n", timeStr);
    fprintf(file, "Site                     : %d\n", site);

    outputAxis(file, shmooObj.GetAxis(0), 'X');
    outputAxis(file, shmooObj.GetAxis(1), 'Y');

  }

  //--------------------------------------------------------------------------
  void outputPinHeader(FILE *file, EV_Pgid pgid)
  {
    fprintf(file, "Pins                     : ");
    if (pgid.Valid())
      fprintf(file, (pgid.IsPin() ? pgid.GetName() : pgid.GetExprString()));
    fprintf(file, "\n");
  }

  //--------------------------------------------------------------------------
  void convFloatValue(char *buf, float value, const char *unit)
  {
    if      (value == TR_NO_FLOAT)       sprintf(buf, "   (None)  ");
    else if (value == EV_MIN_CONSTRAINT) sprintf(buf, "  All Fail ");
    else if (value == EV_MAX_CONSTRAINT) sprintf(buf, "  All Pass ");
    else if (value == BAD_FLOAT_NUMBER)  sprintf(buf, " Meas Fail ");
    else {
      float printingVal;
      char  prefix = '\0';

      if (strcmp(unit, "%") == 0) // check for percent unit
        printingVal = value * 100;
      // adjust value to best unit prefix
      else if (fabs(value) > 0.999e6)  { prefix      = 'M';
                                         printingVal = value / 1e6; }
      else if (fabs(value) > 0.999e3)  { prefix      = 'K';
                                         printingVal = value / 1e3; }
      else if (fabs(value) < 0.999e-9) { prefix      = 'p';
                                         printingVal = value * 1e12; }
      else if (fabs(value) < 0.999e-6) { prefix      = 'n';
                                         printingVal = value * 1e9; }
      else if (fabs(value) < 0.999e-3) { prefix      = 'u';
                                         printingVal = value * 1e6; }
      else if (fabs(value) < 0.999)    { prefix      = 'm';
                                         printingVal = value * 1e3; }
      else                               printingVal = value;

      if (unit[0] == '\0' || unit[0] == ' ') {
        if (prefix == '\0') sprintf(buf, " %9.3f ",   printingVal);
        else                sprintf(buf, " %8.3f%c ", printingVal, prefix);
      }
      else {
        int unitLen = strlen(unit);
        if (prefix == '\0') {
          if      (unitLen == 3) sprintf(buf, "%8.3f%s",  printingVal, unit);
          else if (unitLen == 2) sprintf(buf, "%8.3f%s ", printingVal, unit);
          else                   sprintf(buf, "%9.3f%s ", printingVal, unit);
        }
        else {
          if      (unitLen == 3) sprintf(buf, "%7.3f%c%s",  printingVal, prefix, unit);
          else if (unitLen == 2) sprintf(buf, "%8.3f%c%s",  printingVal, prefix, unit);
          else                   sprintf(buf, "%8.3f%c%s ", printingVal, prefix, unit);
        }
      }
    }
  }

  //--------------------------------------------------------------------------
  char *stripSpaces(char *buf, int len)
  {
    if (!buf)
      return buf;

    for (int idx = len - 1; idx > 0; --idx) { // trailing spaces
      if (buf[idx] != ' ')
        break;
      buf[idx] = '\0';
    }

    char *start = buf;
    for (int idx = 0; idx < len; ++idx) {    // preceding spaces
      if (buf[idx] != ' ')
        break;
      ++start;
    }
    return start;
  }

  //--------------------------------------------------------------------------
  char *formatFloatValue(char *buf, float value, const char *units, int numSpaces)
  {
    if (value == TR_NO_FLOAT) {
      strcpy(buf, "");
      return buf;
    }

    // convert value to string
    convFloatValue(buf, value, units);

    // check the string size
    int len = strlen(buf);
    if (len <= numSpaces)
      return buf;

    // try to adjust to fit the space

    char *val = stripSpaces(buf, len);
    len = strlen(val);

    // remove digits from precision which is fixed to 3
    int diff = len - numSpaces;
    if (len > numSpaces && diff < 3) {
      int         keep = 3 - diff; // # of digits to keep
      char       *ptr  = strchr(val, '.') + keep + 1;
      const char *end  = val + len;
      for ( ; ptr + diff < end ; ++ptr) // shift remaining chars
        *ptr = *(ptr + diff);
      *ptr = '\0';
    }
    return val;
  }

  //--------------------------------------------------------------------------
  char *getPinName(char *buf, const EV_Pgid &pgid, int space)
  {
    if (pgid.Valid()) {
      const char *str = pgid.IsPin() ? pgid.GetName() : pgid.GetExprString();
      if (str) {
        int len = strlen(str);
        if (len > space - 2) { // change to "..." to fit the space
          strncpy(buf, str, space - 1);
          int idx = space - 4;
          for ( ; buf[idx] != '+' && buf[idx] != '-' && idx > 0; --idx);
          buf[idx + 1] = buf[idx + 2] = buf[idx + 3] = '.';
          buf[idx + 4] = '\0';
        }
        else
          strcpy(buf, str);
      }
      else
        strcpy(buf, "Non valid pin");
    }
    else
      strcpy(buf, "");

    return buf;
  }

  // 1) Scan 1D bypin mode output example
  //   X axis title             : ClampHi
  //   X axis parameters tested : VclampHi
  //   .----------------------------------------------+-----------------------------------------------.
  //   .----------------    1.000V          3.000V    |   First   |   Second  |  Present  |           |
  //   |VclampHi                  |         |         | transition| transition|  Value    | Resolution|
  //   |------------------------- v---------v         |-----------|-----------|-----------|-----------|
  //   |allpins                  |.....******|        |    2.000V |           |    3.000V | 200.000mV |
  //   |--------------------------+---------+         |-----------|-----------|-----------|-----------|
  //   |pin1                     |.....******|        |    2.000V |           |    3.000V | 200.000mV |
  //   |pin2                     |.....******|        |    2.000V |           |    3.000V | 200.000mV |
  //   `----------------------------------------------------------------------------------------------'
  //
  // 2) Scan 2D output example
  //   X axis title             : 
  //   X axis parameters tested : Tpd
  //   Y axis title             : 
  //   Y axis parameters tested : Vcc
  //   Pins                     : AD_bus
  //   
  //        0.000pS      50.000nS      100.000nS (Resolution = 5.000nS)
  //              |v---------v---------v
  //      0.000pV |.....****************
  //     25.000mV |......***************
  //     50.000mV |.......**************
  //     75.000mV |........*************
  //    100.000mV |.........************
  //      ^ (Resolution = 25.000mV)

  //--------------------------------------------------------------------------
  // ScanOutput Class
  //--------------------------------------------------------------------------

  class ScanOutput {
  public:
    ScanOutput(FILE *file, const UTL::ShmooData &data, EVO_Axis *xAxis, EVO_Axis *yAxis)
        : _file(file), _data(data), _xAxis(xAxis), _yAxis(yAxis), _site(UTL::SITE_1) {}
    ~ScanOutput() {}

    void Execute1D(UTL::SITE site);
    void Execute2D(UTL::SITE site, const UNO_Shmoo &shmooObj);

  private:
    typedef std::vector<UTL::TM_RESULT> ResultArr;

    void GetTestResults(int pin, const AxisInfo &xInfo,
                        ResultArr &results, float &first, float &second) const;
    char GetResultChar(UTL::TM_RESULT res) const;
    void PrintXSteps(const AxisInfo &axisInfo, bool scan1D) const;
    void PrintXBorder(int numDisp, int mod, bool scan1D, char delimiter = 'v') const;
    void Print1DHeader(const AxisInfo &xInfo) const;
    void Print1DRow(EV_Pgid &pgid, int pin, const AxisInfo &xInfo) const;
    void Print2DTable(int pin, const AxisInfo &xInfo, const AxisInfo &yInfo) const;

    FILE                 *_file;
    const UTL::ShmooData &_data;
    EVO_Axis             *_xAxis;
    EVO_Axis             *_yAxis;
    UTL::SITE             _site;
  };

  //--------------------------------------------------------------------------
  void ScanOutput::GetTestResults(int pin, const AxisInfo &xInfo,
                                  ResultArr &results, float &first, float &second) const
  {
    int maxCoord = _data.GetMaxAxisCoordinate(0); // max x coord
    if (maxCoord > xInfo.numSteps) // should never happen
      maxCoord = xInfo.numSteps;

    bool found1 = false;
    bool found2 = false;
    for (int x = 0; x <= maxCoord; ++x) {
      // test result
      if (_data.IsValueValid(0, _site, x, 0, 0, pin))
        results[x] = _data.GetTestResultValue(0, _site, x, 0, 0, pin);

      // update transition values if needed
      if (x > 0 && results[x] != results[x - 1] &&
          validResult(results[x]) && validResult(results[x - 1])) {
        if (!found1) {
          first  = xInfo.start + x * xInfo.inc;
          found1 = true;
        }
        else if (!found2) {
          second = xInfo.start + x * xInfo.inc;
          found2 = true;
        }
      }
    }
  }

  //--------------------------------------------------------------------------
  void ScanOutput::PrintXSteps(const AxisInfo &xInfo, bool scan1D) const
  {
    float inc10 = xInfo.inc * 10.;
    int   mod   = xInfo.numSteps % 10;
    char  buf[128];

    // start value
    fprintf(_file, " %9s", formatFloatValue(buf, xInfo.start, xInfo.units, 9));

    // adjust middle values for the case mod is not 0
    int adjust = 0;
    if (xInfo.numDispSteps > 1) {
      if (mod == 0 || mod > 6) adjust = xInfo.units ? 4 : 3;
      else if (mod > 4)        adjust = 2;
      else if (mod > 2)        adjust = 1;
    }
    if (adjust > 0)
      fprintf(_file, "%*s", adjust, " ");

    // middle values
    for (int idx = 1; idx < xInfo.numDispSteps; ++idx)
      fprintf(_file, " %9s",
              formatFloatValue(buf, xInfo.start + (idx * inc10), xInfo.units, 9));

    // stop value
    formatFloatValue(buf, xInfo.stop, xInfo.units, 9);
    int offset = strspn(buf, " "); // to remove preceding spaces
    int spaces = (mod == 0 ? 10 : mod);
    if (scan1D)
      fprintf(_file, "%*s%*s", spaces - adjust, " ",  (20 - spaces) * -1, buf + offset);
    else
      fprintf(_file, "%*s%s", spaces - adjust, " ",  stripSpaces(buf, strlen(buf)));
  }

  //--------------------------------------------------------------------------
  void ScanOutput::PrintXBorder(int numDisp, int mod, bool scan1D, char delimiter) const
  {
    if (scan1D)
      fprintf(_file, "|------------------------- %c", delimiter);

    for (int idx = 0; idx < numDisp; ++idx)
      fprintf(_file, "---------%c", delimiter);

    if (mod == 0)
      fprintf(_file, "---------%c", delimiter);
    else {
      for (int idx = 0; idx < mod - 1; ++idx)
        fprintf(_file, "-");

      if (scan1D) fprintf(_file, "%c%*s", delimiter, 10 - mod, " ");
      else        fprintf(_file, "%c", delimiter);
    }

    if (scan1D)
      fprintf(_file, "         |-----------|-----------|-----------|-----------|\n");
    else
      fprintf(_file, "\n");
  }

  //--------------------------------------------------------------------------
  void ScanOutput::Print1DHeader(const AxisInfo &xInfo) const
  {
    // line 2
    fprintf(_file, ".----------------");
    PrintXSteps(xInfo, true); // print values every 10 steps
    fprintf(_file, "|   First   |   Second  |  Present  |           |\n");

    // line 3
    char buf[256];
    fprintf(_file, "|%-25s |", "Axis");
    int mod     = xInfo.numSteps % 10;
    int numDisp = xInfo.numDispSteps - 1;
    for (int idx = 0; idx < numDisp; ++idx)
      fprintf(_file, "         |");
    if (mod == 0)      fprintf(_file, "         |");
    else if (mod == 1) fprintf(_file, "|         ");
    else               fprintf(_file, "%*s|%*s", mod - 1, " ", 10 - mod, " ");

    fprintf(_file, "         | transition| transition|  Value    | Resolution|\n");

    // line 4
    PrintXBorder(numDisp, mod, true);
  }

  //--------------------------------------------------------------------------
  char ScanOutput::GetResultChar(UTL::TM_RESULT res) const
  {
    switch (res) {
      case UTL::TM_PASS:       return '*';
      case UTL::TM_FAIL:       return '.';
      case UTL::TM_PARAM_FAIL: return '^';
      default:                 return '?';
    }
  }

  //--------------------------------------------------------------------------
  void ScanOutput::Print1DRow(EV_Pgid &pgid, int pin, const AxisInfo &xInfo) const
  {
    // pin name
    char buf[8192];
    fprintf(_file, "|%-25s|", getPinName(buf, pgid, 25));

    // get test results & transition values
    ResultArr results(xInfo.numSteps + 1, UTL::TM_NOTEST);
    float     first  = TR_NO_FLOAT;
    float     second = TR_NO_FLOAT;
    GetTestResults(pin, xInfo, results, first, second);

    // test results
    buf[0] = '\0';
    for (int idx = 0; idx <= xInfo.numSteps; ++idx)
      buf[idx] = GetResultChar(results[idx]);
    buf[xInfo.numSteps + 1] = '\0';
    fprintf(_file, "%s", buf);

    // space after results
    strcpy(buf, "|                          ");
    buf[18 - ((xInfo.numSteps - 1) % 10)] = '\0';
    fprintf(_file, "%s", buf);

    char trans1[128];  // 1st transition
    char trans2[128];  // 2nd transition
    char present[128]; // present value
    char res[128];     // resolution
    bool multiVal = (xInfo.presentVal == TR_MULTI_FLOAT);
    const char *format = (multiVal ? "|%10s |%10s |%11s|%10s |\n"
                                   : "|%10s |%10s |%10s |%10s |\n");
    fprintf(_file, format,
            formatFloatValue(trans1, first,  xInfo.units, 10),
            formatFloatValue(trans2, second, xInfo.units, 10),
            (multiVal ? "MultiValues"
                      : formatFloatValue(present, xInfo.presentVal, xInfo.units, 10)),
            formatFloatValue(res, xInfo.inc, xInfo.units, 10));
  }

  //--------------------------------------------------------------------------
  void ScanOutput::Print2DTable(int pin, const AxisInfo &xInfo, const AxisInfo &yInfo) const
  {
    // output x step values
    fprintf(_file, "\n  ");
    PrintXSteps(xInfo, false); // print values every 10 steps

    // output x resolution
    char buf[256];
    convFloatValue(buf, xInfo.inc, xInfo.units);
    fprintf(_file, " (Resolution = %s)\n", stripSpaces(buf, strlen(buf)));

    // output border line
    fprintf(_file, "           |v");
    PrintXBorder(xInfo.numDispSteps - 1, xInfo.numSteps % 10, false);

    // y rows of test results
    int numRows = yInfo.numSteps + 1;
    int numCols = xInfo.numSteps + 1;
    for (int y = 0; y < numRows; ++y) {
      fprintf(_file, "%10s |",
              formatFloatValue(buf, yInfo.start + (y * yInfo.inc), yInfo.units, 9));

      for (int x = 0; x < numCols; ++x)
        fprintf(_file, "%c", GetResultChar(_data.IsValueValid(0, _site, x, y, 0, pin)
                                           ? _data.GetTestResultValue(0, _site, x, y, 0, pin)
                                           : UTL::TM_NOTEST));
      fprintf(_file, "\n");
    }

    // output y resolution
    convFloatValue(buf, yInfo.inc, yInfo.units);
    fprintf(_file, "   ^ (Resolution = %s)\n", stripSpaces(buf, strlen(buf)));
  }

  //--------------------------------------------------------------------------
  void ScanOutput::Execute1D(UTL::SITE site)
  {
    _site = site;

    // get x axis info for scan output
    AxisInfo xInfo(_xAxis, true);

    // get pin info
    EV_Pgid pgid      = _xAxis->GetFilterPgid(0);
    int     maxPinIdx = _data.GetMaxPinIndex(); // -1 if not bypin mode
    int     pinList[maxPinIdx + 2];
    if (maxPinIdx >= 0) // get the pin list if bypin mode
      getPinList(pinList, pgid);

    // output staring border line
    fprintf(_file, ".-------------------------------------");
    for (int idx = 0; idx < xInfo.numDispSteps; ++idx)
      fprintf(_file, "---------+");
    fprintf(_file, "-----------------------------------------------.\n");

    // output 3 header lines
    Print1DHeader(xInfo);

    // output each pin row: 1st row is all pins
    for (int pin = -1; pin <= maxPinIdx; ++pin) {
      if (pin == 0) // line separator for per pin rows
        PrintXBorder(xInfo.numDispSteps - 1, xInfo.numSteps % 10, true, '+');

      if (pin >= 0) // get pgid if single pin
        pgid = EV_Pgid(pinList[pin]);

      // output row
      Print1DRow(pgid, pin, xInfo);
    }

    // output ending border line
    fprintf(_file, "`---------------------------");
    for (int idx = 0; idx < xInfo.numDispSteps; ++idx)
      fprintf(_file, "----------");
    fprintf(_file, "---------------------------------------------------------'\n");
  }

  //--------------------------------------------------------------------------
  void ScanOutput::Execute2D(UTL::SITE site, const UNO_Shmoo &shmooObj)
  {
    _site = site;

    // get axis info for scan output
    AxisInfo xInfo(_xAxis, true);
    AxisInfo yInfo(_yAxis, false);

    // get pin info
    EV_Pgid pgid      = _xAxis->GetFilterPgid(0);
    int     maxPinIdx = _data.GetMaxPinIndex(); // -1 if not bypin mode
    int     pinList[maxPinIdx + 2];
    if (maxPinIdx >= 0) // get the pin list if bypin mode
      getPinList(pinList, pgid);

    // output each pin: 1st table is all pins
    for (int pin = -1; pin <= maxPinIdx; ++pin) {
      if (pin >= 0) // get pgid if single pin
        pgid = EV_Pgid(pinList[pin]);

      // output header
      outputHeader(_file, shmooObj, site);
      outputPinHeader(_file, pgid);

      // output 2D table
      Print2DTable(pin, xInfo, yInfo);
    }
  }


  // 1) Search 1D bypin mode output example
  //   X axis title             : ClampHi
  //   X axis parameters tested : VclampHi
  //   .--------------------------------------------------------------.
  //   |allpins                                           |    2.000V |
  //   |--------------------------------------------------|-----------|
  //   |pin1                                              |    2.000V |
  //   |pin2                                              |    2.000V |
  //   `--------------------------------------------------------------'
  //
  // 2) Search 2D bypin mode output example
  //   X axis title             : ClampHi
  //   X axis parameters tested : VclampHi
  //   Y axis title             : ClampLo
  //   Y axis parameters tested : VclampLo
  //   .--------------------------------------------------------------------------------------.
  //   |VclampLo                                          |    1.000V |    1.200V |    1.400V |
  //   |--------------------------------------------------|-----------|-----------|-----------|
  //   |allpins                                           |    2.000V |    2.000V |    2.000V |
  //   |--------------------------------------------------|-----------|-----------|-----------|
  //   |pin1                                              |    2.000V |    2.000V |    2.000V |
  //   |pin2                                              |    2.000V |    2.000V |    2.000V |
  //   `--------------------------------------------------------------------------------------'

  //--------------------------------------------------------------------------
  // SearchOutput Class
  //--------------------------------------------------------------------------

  class SearchOutput {
  public:
    SearchOutput(FILE *file, const UTL::ShmooData &data, EVO_Axis *xAxis, EVO_Axis *yAxis)
            : _file(file), _data(data), _xAxis(xAxis), _yAxis(yAxis), _site(UTL::SITE_1)
    { _numCols = (yAxis ? yAxis->GetNumberOfSteps() + 1 : 1); }

    ~SearchOutput() {}

    void Execute(UTL::SITE site);

  private:
    void PrintBorder(char first, char last, char delimiter) const;
    void PrintYRow() const;
    void PrintRow(EV_Pgid pgid, int pin, const AxisInfo &xInfo) const;

    FILE                 *_file;
    const UTL::ShmooData &_data;
    EVO_Axis             *_xAxis;
    EVO_Axis             *_yAxis;
    UTL::SITE             _site;
    int                   _numCols; // y axis steps if 2D, 1 if 1D
  };

  
  //--------------------------------------------------------------------------
  void SearchOutput::PrintBorder(char first, char last, char delimiter) const
  {
    fprintf(_file, "%c--------------------------------------------------", first);
    for (int idx = 0; idx < _numCols; ++idx)
      fprintf(_file, "%c-----------", delimiter);
    fprintf(_file, "%c\n", last);
  }

  //--------------------------------------------------------------------------
  void SearchOutput::PrintYRow() const
  {
    // get y axis info
    AxisInfo yInfo(_yAxis, false);

    char buf[256];
    fprintf(_file, "|%-50s", getFirstParam(buf, _yAxis, 50));

    for (int idx = 0; idx < _numCols; ++idx) {
      convFloatValue(buf, yInfo.start + idx * yInfo.inc, yInfo.units);
      fprintf(_file, "|%s", buf);
    }
    fprintf(_file, "|\n");
  }

  //--------------------------------------------------------------------------
  void SearchOutput::PrintRow(EV_Pgid pgid, int pin, const AxisInfo &xInfo) const
  {
    char buf[256];
    fprintf(_file, "|%-50s", getPinName(buf, pgid, 50));

    for (int idx = 0; idx < _numCols; ++idx) {
      float val;
      if (_data.GetNumberOfTransitions(_site, idx, 0, pin) > 0) {
        // get x transition coord
        int xcoord = _data.GetTransitionCoordinate(0, _site, idx, 0, pin);
        val = xInfo.start + xcoord * xInfo.inc;
      }
      else { // no transition then use the first test result value
        UTL::TM_RESULT res = UTL::TM_NOTEST;
        for (int x = 0; x <= xInfo.numSteps; ++x) {
          if (_data.IsValueValid(0, _site, x, idx, 0, pin)) {
            res = _data.GetTestResultValue(0, _site, x, idx, 0, pin);
            break;
          }
        }
        switch (res) {
          case UTL::TM_PASS:       val = EV_MAX_CONSTRAINT; break; // all pass
          case UTL::TM_FAIL:       val = EV_MIN_CONSTRAINT; break; // all fail
          case UTL::TM_PARAM_FAIL: val = BAD_FLOAT_NUMBER;  break; // meas fail
          default:                 val = TR_NO_FLOAT;       break; // none
        }
      }

      convFloatValue(buf, val, xInfo.units);
      fprintf(_file, "|%s", buf);
    }
    fprintf(_file, "|\n");
  }

  //--------------------------------------------------------------------------
  void SearchOutput::Execute(UTL::SITE site)
  {
    _site = site;

    // get x axis info
    AxisInfo xInfo(_xAxis, false);

    // get pin info
    EV_Pgid pgid      = _xAxis->GetFilterPgid(0);
    int     maxPinIdx = _data.GetMaxPinIndex(); // -1 if not bypin mode
    int     pinList[maxPinIdx + 2];
    if (maxPinIdx >= 0) // get the pin list if bypin mode
      getPinList(pinList, pgid);

    // starting border line
    PrintBorder('.', '.', '-');

    if (_yAxis) { // output y row if 2D
      PrintYRow();
      PrintBorder('|', '|', '|');
    }

    // output each pin row: 1st row is all pins
    for (int pin = -1; pin <= maxPinIdx; ++pin) {
      if (pin == 0) // line separator for per pin rows
        PrintBorder('|', '|', '|');

      if (pin >= 0) // get pgid if single pin
        pgid = EV_Pgid(pinList[pin]);

      // output row
      PrintRow(pgid, pin, xInfo);
    }

    // ending border line
    PrintBorder('`', '\'', '-');
  }


  //--------------------------------------------------------------------------
  void execute(FILE *file, const Shmoo &shmoo, const char *formatter)
  {
    UNO_Shmoo *shmooObj = static_cast<UNO_Shmoo *>(TR_FindSymbol(shmoo.GetName(), EV_SHMOO));
    if (!shmooObj)
      return;

    // get x & y Axes
    EVO_Axis *xAxis = shmooObj->GetAxis(0);
    EVO_Axis *yAxis = (shmooObj->GetNumAxes() == 2 ? shmooObj->GetAxis(1) : 0);;

    // validate Axes
    if (!validateAxis(xAxis, formatter) || (yAxis && !validateAxis(yAxis, formatter)))
      return;

    if (shmooObj->IsScanAlgorithm()) {
      ScanOutput scan(file, shmooObj->GetData(), xAxis, yAxis);

      for (auto itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
        UTL::SITE site = *itr;

        if (yAxis)
          scan.Execute2D(site, *shmooObj);
        else {
          outputHeader(file, *shmooObj, site);
          scan.Execute1D(site);
        }
      }
    }
    else { // search algorithm
      SearchOutput search(file, shmooObj->GetData(), xAxis, yAxis);

      for (auto itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
        UTL::SITE site = *itr;
        outputHeader(file, *shmooObj, site);
        search.Execute(site);
      }
    }
  }
}


extern bool LtxSoftwareUnitTest;

namespace LTXC
{
  //--------------------------------------------------------------------------
  // ShmooFormatterStdout Class
  //--------------------------------------------------------------------------

  class ShmooFormatterStdout : public UTL::ShmooFormatter
  {
  public:
    ShmooFormatterStdout() : UTL::ShmooFormatter("ASCII_STDOUT") {}
    ~ShmooFormatterStdout() {}

    void Execute(const Shmoo &shmoo)
    {
      // output to the characterization stream if shmoo is valid
      if (validateShmoo(shmoo, GetName()))
        execute(get_execfp(IO_CHAR), shmoo, GetName());
    }
  };


  //--------------------------------------------------------------------------
  // ShmooFormatterFile Class
  //--------------------------------------------------------------------------

  class ShmooFormatterFile : public UTL::ShmooFormatter
  {
  public:
    ShmooFormatterFile() : UTL::ShmooFormatter("ASCII_FILE") {}
    ~ShmooFormatterFile() {}

    void Execute(const Shmoo &shmoo);

  private:
    bool MakePath(const char *path);
    bool MakeDir(const char *dir);
    void BuildFileName(const Shmoo &shmoo, const char *path, char *filename, int size);
  };

  //--------------------------------------------------------------------------
  void ShmooFormatterFile::Execute(const Shmoo &shmoo)
  {
    // validate shmoo
    if (!validateShmoo(shmoo, GetName()))
      return;

    const char  *dflt = GetAIODefaultPath(); // test program directory by default
    const char  *path = GetOutputPath();
    EV_RefString abspath;
    if (emptyStr(path)) // use the default if not defined
      abspath = dflt;
    else // convert to an absolute path treating "." as the test program directory
      abspath = expandingPath(path, dflt);

    // make output path directories if not exist
    if (!MakePath(abspath.getString())) {
      char buf[1024];
      snprintf(buf, 1024,"%s %s: Failed to create output path %s: %s\n",
               ErrHdr, (const char *)GetName(),
               (LtxSoftwareUnitTest ? path : abspath.getString()), strerror(errno));
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return;
    }

    // build file name
    char filename[1024];
    BuildFileName(shmoo, abspath.getString(), filename, 1024);

    // open file
    FILE *file = fopen(filename, "w");
    if (!file) {
      const char *ptr = filename;
      if (LtxSoftwareUnitTest) { // remove timestamp & absolute path if unit test
        int offset = strlen(filename) - strlen("20140806100929695.txt");
        strcpy(filename + offset, "<timestamp>.txt");
        ptr = strstr(filename, "tmp/");
      }

      char buf[1024];
      snprintf(buf, 1024,"%s %s: Failed to open %s: %s\n",
               ErrHdr, (const char *)GetName(), ptr, strerror(errno));
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return;
    }

    // output to the file
    execute(file, shmoo, GetName());

    // close file
    fclose(file);
  }

  //--------------------------------------------------------------------------
  bool ShmooFormatterFile::MakePath(const char *path)
  {
    if (emptyStr(path))
      return true;

    // copy path
    char copypath[strlen(path) + 1];
    strcpy(copypath, path);
    char *pos    = copypath;
    bool  status = true;

    // make directories in path if not exist
    while (status) {
      char *slash = strchr(pos, '/');
      if (slash == 0)
        break;

      // neither root nor double slash in path
      if (slash != pos) {
        *slash = '\0';
        status = MakeDir(copypath);
        *slash = '/';
      }
      pos = slash + 1;
    }
    if (status)
      status = MakeDir(path);

    return status;
  }

  //--------------------------------------------------------------------------
  bool ShmooFormatterFile::MakeDir(const char *dir)
  {
    struct stat st;

    if (stat(dir, &st) != 0) { // create directory if does not exist
      if (mkdir(dir, 0777) != 0 && errno != EEXIST) // EEXIST for race condition
        return false;
    }
    else if (!S_ISDIR(st.st_mode)) { // not a directory
      errno = ENOTDIR;
      return false;
    }

    return true;
  }

  //--------------------------------------------------------------------------
  void ShmooFormatterFile::BuildFileName(const Shmoo &shmoo, const char *path,
                                         char *filename, int size)
  {
    // get block name
    // Formatter is executed only when not run from CharTool
    // so shmoo will always be in the CallbackFunction mode
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    char       blockName[516];
    strcpy(blockName, (block ? block->GetTitle() : ""));
    if (*blockName)
      strcat(blockName, "_");

    // get timestamp
    timeval curTime;
    gettimeofday(&curTime, 0);
    int millisec = curTime.tv_usec / 1000;
    tm t;
    char buf[128];
    strftime(buf, 128, "%Y%m%d%H%M%S", localtime_r(&curTime.tv_sec, &t));
    char timestamp[128];
    snprintf(timestamp, 128, "%s%03d", buf, millisec);

    // build filename
    snprintf(filename, size, "%s/%s_%s%s_%s.txt", (emptyStr(path) ? "." : path),
             getTestGrp(), blockName, (const char *)shmoo.GetName(), timestamp);
  }

  //--------------------------------------------------------------------------
  // register formatters to the manager
  ShmooFormatterStdout stdoutFormatter;
  ShmooFormatterFile   fileFormatter;
}
