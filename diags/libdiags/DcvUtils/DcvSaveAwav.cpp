/////////////////////////////////////////////////////////////////////////////
//
// Module: DcvSaveAwav.cpp
//
// Purpose: To creates a generic diag utility for generating AWAV files.
//
// History: 
//     --Created on 20210118
//   
//
//////////////////////////////////////////////////////////////////////////////

#include "DcvSaveAwav.h"
#include <iomanip>
#include <string>
#include <fstream>

using namespace std;

namespace DCV
{

// See comments in DcvSaveAwav.h
bool saveToAwav(UTL::FloatS1D data, const string& filename,
                       const std::string& name, double sampleRate)
{
   //using namespace std;
   string n(name);
   string outputFile(filename);
   struct tm t;
   time_t timeVal = time(0);
   localtime_r(&timeVal, &t);

   // Replace special characters that may cause a problem in Linux file names,
   // with underscores (_)
   for(std::string::iterator it = outputFile.begin(); it != outputFile.end(); ++it) {
       if((*it == ' ') ||(*it == '(') || (*it == ')') || (*it == ':') || (*it == '\\')) {
           *it = '_';
       }
   }

   if(name.size() == 0)
   {
      n = filename;
   }
   ofstream out;
   out.open(outputFile.c_str());
   if(out.good())
   {
      out << "version awav   0 2 0;" << endl;     
      out << setfill('0');
      out << "date " << setw(2) << t.tm_mon+1 << " " << t.tm_mday << " " << setw(4)
          << t.tm_year+1900 << ";" << endl;
      out << "time " << setw(2) << t.tm_hour << " " << t.tm_min << " " << t.tm_sec << ";" << endl;
      out << setw(0);
      out << "name = \"" << n << "\";" << endl;
      out << "type = rrect;" << endl;
      out << "size = " << data.GetSize() << ";" << endl;
      out << "sample_interval = " << (1.0 / sampleRate) << ";" << endl;
      out << "pattern;" << endl;
      out << showpoint;
      for(unsigned int i = 0;i < static_cast<unsigned int>(data.GetSize());++i)
      {
         out << data[i] << ";" << endl;
      }
      out << "pattern_end;" << endl;
   }
   out.close();

   return out.good();
}


}


