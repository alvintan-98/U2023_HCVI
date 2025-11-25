////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <fstream>
#include <sstream>
#include "ExternalVarSupport.h"
#include "vector"
#include "UnisonErrors.h"
#include "UTLAWave.h"

using namespace std;
using namespace UTL;

namespace {
  //------------------------------------------------------------------------------
  template< typename DT, typename BT >
  void writeSite(const char *fileName, UTLAWave::Type type,
                 const DT &data, const BT &baseDataType,
                 double sampleInterval, unsigned int points)
  {
    ofstream fout;
    fout.exceptions(ios::eofbit | ios::badbit | ios::failbit);	

    try {
      fout.open(fileName, ios::out);
      fout <<  "/* AWAV File created with UTLAWave Unison procedure */" << endl << endl;
      fout <<  "version awav 0 2 0;" << endl;

      time_t t;
      time(&t);
      struct tm *ti = localtime(&t);
      char buf[12];
      strftime(buf, 12, "%m %d %Y;", ti);
      fout <<  "date " << buf << endl;
      strftime(buf, 12, "%H %M %S;", ti);
      fout << "time " << buf << endl;
      fout << "name = \"" << fileName << "\";" << endl;

      int numElements;
      int numPoints;
      switch (type) {
        case UTLAWave::RRect:
          fout << "type = rrect;" << endl;
          if (points > 0) {
            numPoints   = points;
            numElements = points;
          }
          else {
            numPoints   = data.GetSize();
            numElements = data.GetSize();
          }
          break;

        case UTLAWave::CRect:
        case UTLAWave::Polar:
          fout << "type = " << (type == UTLAWave::CRect ? "crect;" : "polar;") << endl;
          if (points > 0) {
            numPoints   = points;
            numElements = points * 2;
          }
          else {
            numPoints   = data.GetSize() / 2;
            numElements = data.GetSize();
          }
          break;
      };
      
      fout << "size = " << numPoints << ";" << endl;

      fout.setf(ios::scientific, ios::floatfield);
      fout.precision(17);
      fout << "sample_interval = " << sampleInterval << ";" << endl;
      fout << "offset = 0.0;" << endl;

      switch (type) {
        case UTLAWave::RRect:
          fout << "x_units = \"s \"; "<< endl;
          fout << "y_units = \"V \"; "<< endl;
          fout << "pattern;" << endl;
          fout << "!Value" << endl;
          break;

        case UTLAWave::CRect:
          fout << "x_units = \"Hz \"; "<< endl;
          fout << "y_units = \"dBV \"; "<< endl;
          fout << "pattern;" << endl;
          fout << "!Real				Imaginary" << endl;
          break;

        case UTLAWave::Polar:
          fout << "x_units = \"Hz \"; "<< endl;
          fout << "y_units = \"dBV \"; "<< endl;
          fout << "ph_units = \"dBV \"; "<< endl;
          fout << "pattern;" << endl;
          fout << "!Magnitude			Phase" << endl;
          break;
      };

      const BT *dataFrom;
      const BT *dataTo;
      UTL_SV_Helpers::GetPointers(data, dataFrom, dataTo);

      if ((dataTo - dataFrom) < numElements)
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Points vs Data size mismatch",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
      else {
        BT *ptr = const_cast<BT *>(dataFrom);
        for (int i = 0; i < numPoints; ++i, ++ptr) {
          double dbl = (double) *ptr;
          fout << showpos << dbl;

          // For CRect(REAL, IMAG) and Polar(MAG, PHASE), there are 2 components
          if (numPoints != numElements) {
            double dbl = (double) *++ptr;
            fout << ",	" << dbl;
          }
          fout << ";	!" << noshowpos << i << endl;
        }

        fout << "pattern_end;" << endl << endl;
      }
    }
    catch(ios::failure &f)
    {
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, f.what(), 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (...) 
    {
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "An attemp to write a file has failed!",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    
    fout.close();
  }

  //------------------------------------------------------------------------------
  void writeMultiSite(const char *fileName, UTLAWave::Type type,
                      const BasicVar &data,
                      const FloatM &sampleInterval, const UnsignedM &points)
  { 
    if (data.GetConfig() != SV_ARRAY_M1D) { // Error - Illegal type
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported config for Data", 
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    // get file and extension
    string file, ext;
    if (fileName)
      file = fileName;
    size_t dot = file.rfind(".");
    if (dot != string::npos) {
      ext = file.substr(dot);
      file.erase(dot);
    }

    for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
      SITE site = *sitr;
      stringstream sitefile;
      sitefile << file << "_site" << site << ext;

      double   sampleInt = sampleInterval[site];
      unsigned point     = (points == UTL_VOID ? 0 : (unsigned)points[site]);

      switch (data.GetType()) {
        case SV_FLOAT: {
          double fType;
          writeSite(sitefile.str().c_str(), type, data.GetFloatM1D()[site],
                    fType, sampleInt, point);
          break;
        }

        case SV_UINT: {
          unsigned uType;
          writeSite(sitefile.str().c_str(), type, data.GetUnsignedM1D()[site],
                    uType, sampleInt, point);
          break;
        }

        default: // Error - Illegal type
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported variable type for Data", 
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
          return;
      }
    }
  }
}


namespace UTLAWave
{
  //------------------------------------------------------------------------------
  void Write(const char *fullfile, Type type, const FloatS1D &data,
             double sampleInterval, unsigned int points)
  {
    double baseType;
    writeSite(fullfile, type, data, baseType, sampleInterval, points);
  }

  //------------------------------------------------------------------------------
  void Write(const char *fullfile, Type type, const UnsignedS1D &data,
             double sampleInterval, unsigned int points)
  {
    unsigned baseType;
    writeSite(fullfile, type, data, baseType, sampleInterval, points);
  }

  //------------------------------------------------------------------------------
  void Write(const char *fullfile, Type type, const FloatM1D &data,
             const FloatM &sampleInterval, const UnsignedM &points)
  {
    writeMultiSite(fullfile, type, data, sampleInterval, points);
  }

  //------------------------------------------------------------------------------
  void Write(const char *fullfile, Type type, const UnsignedM1D &data,
             const FloatM &sampleInterval, const UnsignedM &points)
  {
    writeMultiSite(fullfile, type, data, sampleInterval, points);
  }
}
