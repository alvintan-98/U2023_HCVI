// ****************************** Unison ***************************************
// Io.cpp
// Source for delay and io functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include <netdb.h>
#include <errno.h>
#include <Profiler/ProfilerTimer.hxx>
#include <UTL_TracerExtensions.h>
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UnisonErrors.h"
#include <sys/types.h>
#include "include/units.h"
#include "mtplib/LockFd.h"
#include "fileapi/FileStream.h"
#include "encryption/EncryptionInterface.h"
#include "encryption/IsEncryptedFile.h"
#include "StreamFilePtr.h"

#include <include/io_cmds.h>
#include "include/tc_msg.hxx"

#include <boost/filesystem.hpp>


extern TC_MSG tc_msg;

#define TEMP_STR_SIZE 1024
#define TEMP_LINE_SIZE 4096
//#define DEBUG_PRINT
namespace fs = boost::filesystem;

namespace {
    struct FileOpenData
    {
        FileOpenData() : filePtr(nullptr) {}

        FILE                         *filePtr;
        std::unique_ptr<std::istream> fileIStrm;
        std::unique_ptr<std::ostream> fileOStrm;
    };
    std::vector<FileOpenData> FileList(1); // location 0 not used

    FILE *getFilePtr(int fd)
    {
        return (static_cast<unsigned>(fd) < FileList.size() ? FileList[fd].filePtr : 0);
    }

    FileOpenData& getFileData(int fd)
    {
        return (static_cast<unsigned>(fd) < FileList.size() ? FileList[fd] : FileList[0]);
    }

    int addFile(FILE* file)
    {
        FileOpenData data;
        data.filePtr = file;
        FileList.emplace_back(std::move(data));
        return FileList.size() - 1;
    }

    int addFile(std::unique_ptr<std::istream> &&file)
    {
        FileOpenData data;
        data.fileIStrm = std::move(file);
        FileList.emplace_back(std::move(data));
        return FileList.size() - 1;
    }
 
    int addFile(std::unique_ptr<std::ostream> &&file)
    {
        FileOpenData data;
        data.fileOStrm = std::move(file);
        FileList.emplace_back(std::move(data));
        return FileList.size() - 1;
    }
}

using namespace UTL;

namespace UTL {
  UTL_IO IO; // useless since all methods are static be still define for completeness
}

UTL_IO::UTL_IO()
    {
    addFile(stdin);
    addFile(stdout);
    Stdin = 1;
    Stdout = 2;
    Stdhdr = 2;
    }

UTL_IO::~UTL_IO()
    {
    }
static int       io_errorno = 0;
int lcl_errno = 0;

IntS Internal_Scan (const StringS& InputString, const StringS& Format, int count, BasicVar **BV_array);

    
//################################################################################
//##
//##    Internal_PRINT  Called from class methods
//##
//################################################################################
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntS& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;

    val = Value;
    val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));

    sprintf (str, Format, val);

    if (Unit != NULL)
        strcat (str, Unit);

    result += str;

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntS1D& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int use_space = 0;
    const int *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = int ((double)val/scale + ((val < 0) ? -0.5 : 0.5));
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntS2D& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int use_space = 0;
    const int *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntS3D& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int use_space = 0;
    const int *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntM& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        val = Value[*si1];
        val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));

        sprintf (str, Format, val);

        if (Unit != NULL)
            strcat (str, Unit);

        result += str;
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntM1D& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            val = Value[*si1][iloop];
            val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
            strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntM2D& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    result += " ";

                val = Value[*si1][iloop2][iloop];
                val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));
                
                sprintf (str, Format, val);
                
                if (Unit != NULL)
                    strcat (str, Unit);
                
                result += str;
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntM3D& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 < asize2; iloop2++)
                {
                for (int iloop = 0; iloop <asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        result += " ";

                    val = Value[*si1][iloop3][iloop2][iloop];
                    val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));
                    
                    sprintf (str, Format, val);
                    
                    if (Unit != NULL)
                        strcat (str, Unit);
                    
                    result += str;
                    }
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntSL& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    int use_space = 0;
    int asize = Value.GetSize();

    int iloop = 0;

    for (iloop = 0; iloop < asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        val = Value[iloop];
        val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));

        sprintf (str, Format, val);

        if (Unit != NULL)
            strcat (str, Unit);

        result += str;
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const IntML& Value)
    {
    char str[TEMP_STR_SIZE];
    int val;
    IntM asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            val = Value[*si1][iloop];
            val = int((double)val/scale + ((val < 0) ? -0.5 : 0.5));
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
            strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

//################################################################################
//                 UNSIGNED
//################################################################################

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedS& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;

    val = Value;
    val = unsigned((double)val/scale + 0.5);

    sprintf (str, Format, val);

    if (Unit != NULL)
        strcat (str, Unit);

    result += str;

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedS1D& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int use_space = 0;
    const unsigned *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = unsigned((double)val/scale + 0.5);
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedS2D& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int use_space = 0;
    const unsigned *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = unsigned((double)val/scale + 0.5);
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedS3D& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int use_space = 0;
    const unsigned *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = unsigned((double)val/scale + 0.5);
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedM& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        val = Value[*si1];
        val = unsigned((double)val/scale + 0.5);

        sprintf (str, Format, val);

        if (Unit != NULL)
            strcat (str, Unit);

        result += str;
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedM1D& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            val = Value[*si1][iloop];
            val = unsigned((double)val/scale + 0.5);
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
            strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedM2D& Value)
     {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    result += " ";

                val = Value[*si1][iloop2][iloop];
                val = unsigned((double)val/scale + 0.5);
                
                sprintf (str, Format, val);
                
                if (Unit != NULL)
                    strcat (str, Unit);
                
                result += str;
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedM3D& Value)
   {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        result += " ";

                    val = Value[*si1][iloop3][iloop2][iloop];
                    val = unsigned((double)val/scale + 0.5);
                    
                    sprintf (str, Format, val);
                    
                    if (Unit != NULL)
                        strcat (str, Unit);
                    
                    result += str;
                    }
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedSL& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    int use_space = 0;
    int asize = Value.GetSize();

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        val = Value[iloop];
        val = unsigned((double)val/scale + 0.5);

        sprintf (str, Format, val);

        if (Unit != NULL)
            strcat (str, Unit);

        result += str;
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const UnsignedML& Value)
    {
    char str[TEMP_STR_SIZE];
    unsigned val;
    IntM asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            val = Value[*si1][iloop];
            val = unsigned((double)val/scale + 0.5);
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
            strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

//################################################################################
//                 FLOAT   
//################################################################################


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatS& Value)
    {
    char str[TEMP_STR_SIZE];
    double    val;

    val = Value;
    val = val/scale;

    sprintf (str, Format, val);

    if (Unit != NULL)
        strcat (str, Unit);

    result += str;

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatS1D& Value)
    {
    char str[TEMP_STR_SIZE];
    double val;
    int use_space = 0;
    const double *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = val/scale;
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatS2D& Value)
    {
    char str[TEMP_STR_SIZE];
    double val;
    int use_space = 0;
    const double *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = val/scale;
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatS3D& Value)
    {
    char str[TEMP_STR_SIZE];
    double val;
    int use_space = 0;
    const double *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            val = *value_from;
            val = val/scale;
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
                strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatM& Value)
    {
    char str[TEMP_STR_SIZE];
    double val;
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";
            
        val = Value[*si1];
        val = val/scale;

        sprintf (str, Format, val);

        if (Unit != NULL)
            strcat (str, Unit);

        result += str;
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatM1D& Value)
    {
    char str[TEMP_STR_SIZE];
    double val;
    int asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            val = Value[*si1][iloop];
            val = val/scale;
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
            strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatM2D& Value)
     {
    char str[TEMP_STR_SIZE];
    double val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    result += " ";

                val = Value[*si1][iloop2][iloop];
                val = val/scale;
                
                sprintf (str, Format, val);
                
                if (Unit != NULL)
                    strcat (str, Unit);
                
                result += str;
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatM3D& Value)
   {
    char str[TEMP_STR_SIZE];
    double val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        result += " ";

                    val = Value[*si1][iloop3][iloop2][iloop];
                    val = val/scale;
                    
                    sprintf (str, Format, val);
                    
                    if (Unit != NULL)
                        strcat (str, Unit);
                    
                    result += str;
                    }
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatSL& Value)
    {
    char str[TEMP_STR_SIZE];
    double val;
    int use_space = 0;
    int asize = Value.GetSize();

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        val = Value[iloop];
        val = val/scale;

        sprintf (str, Format, val);

        if (Unit != NULL)
            strcat (str, Unit);

        result += str;
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const FloatML& Value)
   {
    char str[TEMP_STR_SIZE];
    double val;
    IntM asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            val = Value[*si1][iloop];
            val = val/scale;
            
            sprintf (str, Format, val);
            
            if (Unit != NULL)
            strcat (str, Unit);
            
            result += str;
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

//################################################################################
//                 STRING  
//################################################################################

// Print StringS to StringS
//---------------------------
static void PrintStringToString(StringS& result, const char *&Format, const StringS &Value)
    {
	char str[TEMP_STR_SIZE] = {0};
	int len;
	const char *val;

	val = Value;

	len = snprintf (str, TEMP_STR_SIZE, Format, val);

	while (len >= TEMP_STR_SIZE)
	    {
		result += str;
		val += TEMP_STR_SIZE - 1;
		len = snprintf (str, TEMP_STR_SIZE, Format, val);
	    }

	result += str;
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringS& Value)
    {
	PrintStringToString(result, Format, Value);
    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringS1D& Value)
    {
    int use_space = 0;
    int asize = Value.GetSize();

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        PrintStringToString(result, Format, Value[iloop]);
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringS2D& Value)
    {
    int use_space = 0;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            PrintStringToString(result, Format, Value[iloop2][iloop]);
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringS3D& Value)
    {
    int use_space = 0;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);

    for (int iloop3 = 0; iloop3 < Value.GetSize(3); iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    result += " ";

                PrintStringToString(result, Format, Value[iloop3][iloop2][iloop]);
                }
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringM& Value)
    {
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        PrintStringToString(result, Format, Value[*si1]);
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringM1D& Value)
    {
    int use_space = 0;
    int asize = Value.GetSize();

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            PrintStringToString(result, Format, Value[*si1][iloop]);
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringM2D& Value)
     {
    int use_space = 0;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    result += " ";

                PrintStringToString(result, Format, Value[*si1][iloop2][iloop]);
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }


#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringM3D& Value)
   {
    int use_space = 0;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        result += " ";

                    PrintStringToString(result, Format, Value[*si1][iloop3][iloop2][iloop]);
                    }
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringSL& Value)
    {
    int use_space = 0;
    int asize = Value.GetSize();

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";

        PrintStringToString(result, Format, Value[iloop]);
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const StringML& Value)
   {
    int use_space = 0;
    IntM asize = Value.GetSize();

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";

            PrintStringToString(result, Format, Value[*si1][iloop]);
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


//################################################################################
//                 BOOL     
//################################################################################


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolS& Value)
    {
    result += (Value) ? "True" : "False";

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolS1D& Value)
    {
    int use_space = 0;
    const bool *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            result += (*value_from) ? "True" : "False";
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolS2D& Value)
    {
    int use_space = 0;
    const bool *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            result += (*value_from) ? "True" : "False";
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolS3D& Value)
    {
    int use_space = 0;
    const bool *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(Value, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
            
            result += (*value_from) ? "True" : "False";
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }
#endif


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolM& Value)
    {
    bool val;
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            result += " ";
        
        val = Value[*si1];

        result += (val) ? "True" : "False";
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolM1D& Value)
    {
    bool val;
    int asize = Value.GetSize();
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                result += " ";
        
            val = Value[*si1][iloop];
            
            result += (val) ? "True" : "False";
            }
        }
    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());    
    }


IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolM2D& Value)
    {
    bool val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    result += " ";
        
                val = Value[*si1][iloop2][iloop];
                
                result += (val) ? "True" : "False";
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }

#ifdef ENABLE_3D
IntS Internal_Print (StringS& result, const char * Format, const char * Unit, double scale, const BoolM3D& Value)
   {
    char str[TEMP_STR_SIZE];
    bool val;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int asize3 = Value.GetSize(3);
    int use_space = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        result += " ";
        
                    val = Value[*si1][iloop3][iloop2][iloop];
                    
                    result += (val) ? "True" : "False";
                    }
                }
            }
        }

    //    result += " "; // Need to terminate the scan

    return IntS(result.Length());
    }
#endif

enum IO_SPECIFIER_ERR
{
    NO_SPECIFIER_ERR, 
    N_SPECIFIER_ERR,
    ASTERISK_SPECIFIER_ERR
};

char * find_format_end(char* start, bool& decimal, bool& hexadecimal, bool& ptr_arg, IO_SPECIFIER_ERR& fmt_error)
    {
    char *cur = start +1;   // Skip the %
    char  c;
    
    decimal = FALSE;
    hexadecimal = FALSE;
    fmt_error = NO_SPECIFIER_ERR;

    for (; ; cur++)
        {
        c = *cur;
        if (c == 0)
            return (NULL);  // Got to the end of the format string
            
        
        switch (c)
            {
            case 'x':
            case 'X':
                hexadecimal = TRUE;
            case 'o':
            case 'c':
            case 'p':
              return (cur);
            case 's':
	      ptr_arg = TRUE;
	      return(cur);
            case 'n':
                {
                // IO.Print and IO.Scan does not support %n specifier
                fmt_error = N_SPECIFIER_ERR;
                return NULL;
                }
            case 'd':
            case 'i':
            case 'u':
            case 'f':
            case 'e':
            case 'E':
            case 'g':
            case 'G':
                {
                decimal = TRUE;
                return (cur);
                }
            case '*':
              {
              // IO.Print does not support '*'
              // '*' sets variable width of output format 
              // IO.Scan does not support optional starting asterisk '*'
              // '*' indicates that the data is to be 
              // read from the stream but ignored 
              fmt_error = ASTERISK_SPECIFIER_ERR;
              return NULL;
              }
            default:
                break;
            }
                
        }
    
    }

void fmtErrorMsg(const StringS& Format,IO_SPECIFIER_ERR& fmt_error)
{
  UTL_ErrorValueList  value_list;
  value_list.push_back (UTL_ErrorValueInfo("Format", Format));
  if (fmt_error == N_SPECIFIER_ERR)
    {
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "%n is unsupported specifier", 
                   UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
    }
  else if (fmt_error == ASTERISK_SPECIFIER_ERR)
    {
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "asterisk(*) is unsupported specifier", 
                   UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
    
    }
  else
    {
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Incorrect or too short", 
                   UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
    }
}

// For the purposes of this function, start points to the beginning of a text
// string and end points to one char past the string of interest.  If any char
// between start and end-1 is not a whitespace char the function returns true.
bool has_nonspace_text( char* end, char* start)
    {
    for (char* cur = start; cur < end ; cur++)
        if (!(isspace(*cur)))
            return(true);

    return (false);
    }

    
IntS Internal_Str_Print (StringS& DestString, const StringS& Format, int count, BasicVar **BV_array)
    {
    SV_TYPE      bv_type;
    SV_CONFIG    bv_config;
    BasicVar     bv;
    bool         decimal_fmt = false;
    bool         hexadecimal_fmt = false;
    bool         ptr_arg = false;
    bool         copied_format = false;   
    const char   *fmt_str, *tmp;    
    const char   *fmt_str_tmp;
    char         *fmt, *fmt_start, *unit_str_start, *unit_str_end, *unit_tmp;
    char         *fmt_end, *Format_end;
    char         save;
    StringS      result = "";
    UNIT_VAL     unit;
    double       scale;

    // Check for the occurance of '%%' in the format string and copy it if we find one because a '%%'
    // will result in modifying the format.
    int pos = Format.Find("%%");
    if (pos > 0)
        { 
	int slen = Format.Length() + 1; 
	fmt_str = new char[slen];
	fmt_str_tmp = Format;
	tmp = (char *)fmt_str_tmp;
	fmt = (char *)fmt_str;
	strncpy(fmt, tmp, slen);
	copied_format = true;
        }
    else 
        {
        fmt_str = Format;
	}

    lcl_errno = 0;
    errno = 0;

    DestString = result;

    fmt_start = (char *)fmt_str;

    Format_end = strchr(fmt_start, 0);
    fmt = strchr(fmt_start, '%');
    while ((fmt != NULL) && (*(fmt + 1) == '%'))  // Treat %% as ascii
        {
	// Have to remove one of the %'s and compress the string
	strcpy((fmt + 1), (fmt + 2));
	fmt = strchr((fmt + 2), '%');             // Skip over both and look for next %
        }
    
    // Quick out for no format or data
    if ((count == 0) || (fmt == NULL))
        {
        tmp = fmt_start;
        DestString += tmp;
	if (copied_format)
	    delete[] fmt_str;
        return IntS (DestString.Length());
        }

    // Print any text before format
    if (fmt > fmt_start)
        {
        *fmt = 0;
        tmp = fmt_start;
        DestString += tmp;
        *fmt = '%';
        fmt_start = fmt;
        }
        
    for (int iloop = 0; iloop < count; iloop++)
        {
        if (fmt == NULL)
            {
	    if (copied_format)
		delete[] fmt_str;
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Format", Format));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Incorrect or too short", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            return (IntS(-1));
            }

        // At this point fmt should point to the % in a format spec. fmt_end needs to point to
        // the char after the full format definition.
        IO_SPECIFIER_ERR fmt_error;
	decimal_fmt = hexadecimal_fmt = ptr_arg = FALSE;
        fmt_end = find_format_end (fmt, decimal_fmt, hexadecimal_fmt, ptr_arg, fmt_error);

        if (fmt_end == NULL)  // The format string ended before the format or unsupported specifier 
            {
	    if (copied_format)
		delete[] fmt_str;
            lcl_errno = EINVAL;
            fmtErrorMsg(Format,fmt_error);
            return (IntS(-1));
            }

        fmt_end++;   //Skip the last char of the format
        
        if (decimal_fmt && (*fmt_end == '['))
            {
            unit_str_start = unit_tmp = fmt_end;
            unit_str_start++;  // Incr past the '['
            unit_str_end = strchr(unit_str_start, ']');
            if (unit_str_end == NULL)
                {
		if (copied_format)
		    delete[] fmt_str;
		lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Missing closing units bracket", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                return (IntS(-1));
                }

            *unit_tmp = 0;      // Terminate the format string
            *unit_str_end = 0;  // Terminate the string before ']'
            
            unit = unit_code(unit_str_start);
            scale = unit_scale(unit);

            fmt_end = unit_str_end + 1;  // 1 past the units ']'
            save = *fmt_end;             // So I can unconditionally restore it.
            }
        else  // There is no units, set scale to 1.0 and terminate format string
            {
            unit_str_start = unit_tmp = NULL;
            scale = 1.0;
            save = *fmt_end;
            *fmt_end = 0;
            }

        bv = *(BV_array[iloop]);
        bv_type = bv.GetType();
        bv_config = bv.GetConfig();

        // Make sure variable type is int
        if ((hexadecimal_fmt) && !((bv_type == SV_INT) || (bv_type == SV_UINT)))
            {
	    if (copied_format)
		delete[] fmt_str;
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Hex formats require int arguments", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            return (IntS(-1));
            }

        // Make sure variable type is string if a %s format was used
        if ((ptr_arg) && !((bv_type == SV_STRING) || (bv_type == SV_BOOL)))
            {
	    if (copied_format)
		delete[] fmt_str;
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "%s formats require string arguments", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            return (IntS(-1));
            }

        switch (bv_type)
            {
            case SV_INT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //IntS
                        IntS var = bv.GetIntS();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //IntM
                        IntM var = bv.GetIntM();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //IntS1D
                        IntS1D var = bv.GetIntS1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //IntM1D
                        IntM1D var = bv.GetIntM1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //IntS2D
                        IntS2D var = bv.GetIntS2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //IntM2D
                        IntM2D var = bv.GetIntM2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //IntS3D
                        IntS3D var = bv.GetIntS3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //IntM3D
                        IntM3D var = bv.GetIntM3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //IntSL
                        IntSL var = bv.GetIntSL();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //IntML
                        IntML var = bv.GetIntML();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    default:
                        // As usual, this should not happen
		        if (copied_format)
			    delete[] fmt_str;
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported integer config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                        return (IntS(-1));
                        break;
                    }
                break;

            case SV_UINT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //UnsignedS
                        UnsignedS var = bv.GetUnsignedS();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //UnsignedM
                        UnsignedM var = bv.GetUnsignedM();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //UnsignedS1D
                        UnsignedS1D var = bv.GetUnsignedS1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //UnsignedM1D
                        UnsignedM1D var = bv.GetUnsignedM1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //UnsignedS2D
                        UnsignedS2D var = bv.GetUnsignedS2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //UnsignedM2D
                        UnsignedM2D var = bv.GetUnsignedM2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //UnsignedS3D
                        UnsignedS3D var = bv.GetUnsignedS3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //UnsignedM3D
                        UnsignedM3D var = bv.GetUnsignedM3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //UnsignedSL
                        UnsignedSL var = bv.GetUnsignedSL();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //UnsignedML
                        UnsignedML var = bv.GetUnsignedML();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    default:
		        if (copied_format)
			    delete[] fmt_str;
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported unsigned config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_FLOAT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //FloatS
                        FloatS var = bv.GetFloatS();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //FloatM
                        FloatM var = bv.GetFloatM();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //FloatS1D
                        FloatS1D var = bv.GetFloatS1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //FloatM1D
                        FloatM1D var = bv.GetFloatM1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //FloatS2D
                        FloatS2D var = bv.GetFloatS2D(); 
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //FloatM2D
                        FloatM2D var = bv.GetFloatM2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //FloatS3D
                        FloatS3D var = bv.GetFloatS3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //FloatM3D
                        FloatM3D var = bv.GetFloatM3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //FloatSL
                        FloatSL var = bv.GetFloatSL();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //FloatML
                        FloatML var = bv.GetFloatML();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    default:
		        if (copied_format)
			    delete[] fmt_str;
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported float config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_BOOL:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //BoolS
                        BoolS var = bv.GetBoolS();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //BoolM
                        BoolM var = bv.GetBoolM();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //BoolS1D
                        BoolS1D var = bv.GetBoolS1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //BoolM1D
                        BoolM1D var = bv.GetBoolM1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //BoolS2D
                        BoolS2D var = bv.GetBoolS2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //BoolM2D
                        BoolM2D var = bv.GetBoolM2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //BoolS3D
                        BoolS3D var = bv.GetBoolS3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //BoolM3D
                        BoolM3D var = bv.GetBoolM3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#endif
                    default:
 		        if (copied_format)
			    delete[] fmt_str;
                       // Error - Illegal Bool config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported boolean config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_STRING:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //StringS
                        StringS var = bv.GetStringS();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //StringM
                        StringM var = bv.GetStringM();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //StringS1D
                        StringS1D var = bv.GetStringS1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //StringM1D
                        StringM1D var = bv.GetStringM1D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //StringS2D
                        StringS2D var = bv.GetStringS2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //StringM2D
                        StringM2D var = bv.GetStringM2D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //StringS3D
                        StringS3D var = bv.GetStringS3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //StringM3D
                        StringM3D var = bv.GetStringM3D();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //StringSL
                        StringSL var = bv.GetStringSL();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //StringML
                        StringML var = bv.GetStringML();
                        Internal_Print (result, fmt_start, unit_str_start, scale, var);
                        }
                        break;
                    default:
 		        if (copied_format)
			    delete[] fmt_str;
                       // Error - Illegal String config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported string config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                        return (IntS(-1));
                        break;
                    }
                break;

            default:
                // Error - Illegal type for Print
	        if (copied_format)
		    delete[] fmt_str;
		lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported variable type for Print", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
                return (IntS(-1));
                break;
            }
        tmp = result;
        DestString += tmp;
        result = "";

        // Recover format string
        *fmt_end = save;
        if (unit_tmp != NULL)
			{
            *unit_tmp = '[';
            *unit_str_end = ']';
			}

        // New format string starts at fmt_end
        fmt_start = fmt_end;

        fmt = strchr(fmt_start, '%');
	while ((fmt != NULL) && (*(fmt + 1) == '%'))  // Treat %% as ascii
	    {
	    // Have to remove one of the %'s and compress the string
	    memmove(fmt+1, fmt+2, strlen(fmt+2)+1); // +1 for the trailing '\0'
	    fmt = strchr(fmt+2, '%');             // Skip over both and look for next %
            }  

        // No more % formats, print what's left
        if ((fmt == NULL) && (fmt_start < Format_end))
            {
            tmp = fmt_start;
            DestString += tmp;
            }

        // Print any text before next format
        else if (fmt > fmt_start)
            {
            *fmt = 0;
            tmp = fmt_start;
            DestString += tmp;
            *fmt = '%';
            fmt_start = fmt;
            }

        unit_str_start = NULL;
        unit_str_end = NULL;
        }
    
    if (copied_format)
        delete[] fmt_str;

    return IntS (DestString.Length());
    }


IntS Internal_Print (const IntS& FileDescriptor, const StringS& Format, int count, BasicVar **BV_array)
    {
    IntS         retval(0);
    FILE         *file_no;
    int          file_tmp;
    StringS      result = "";
    int          status;
    
    lcl_errno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

#ifdef DEBUG_PRINT
    cout << "Main print entry, FileD is " << FileDescriptor << "Format is [" << Format << "], count is" << count <<endl;
#endif
    if (count > 0) // There are variables to print
        retval = Internal_Str_Print(result, Format, count, BV_array);
    else
        {
        result = Format;  // Copy the string
        retval = result.Length();
        }

    if (retval > 0)  // Print worked
        {
        const char * tmp = result;
//         if (file_tmp == 1)
//             status = fprintf (stdout, "%s", tmp);
//         else
            status = fprintf (file_no, "%s", tmp);
        if (status < 0)
            lcl_errno = errno;
        retval = status;
        }
        
    return (retval);
    }

//##############################################################################
//
//      P R I N T   (top level)
//
//##############################################################################

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format)
    {
	UTL_TRACE_BIFS_SSITE();

    // Just print the Format string
    lcl_errno = 0;
    IntS rval = Internal_Print (FileDescriptor, Format, 0, NULL);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1};
    IntS rval = Internal_Print (FileDescriptor, Format, 1, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2};
    IntS rval = Internal_Print (FileDescriptor, Format, 2, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3};
    IntS rval = Internal_Print (FileDescriptor, Format, 3, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4};
    IntS rval = Internal_Print (FileDescriptor, Format, 4, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5};
    IntS rval = Internal_Print (FileDescriptor, Format, 5, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6};
    IntS rval = Internal_Print (FileDescriptor, Format, 6, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7};
    IntS rval = Internal_Print (FileDescriptor, Format, 7, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                  BasicVar Variable8)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8};
    IntS rval = Internal_Print (FileDescriptor, Format, 8, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                  BasicVar Variable8, BasicVar Variable9)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9};
    IntS rval = Internal_Print (FileDescriptor, Format, 9, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                  BasicVar Variable8, BasicVar Variable9, BasicVar Variable10)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9, &Variable10};
    IntS rval = Internal_Print (FileDescriptor, Format, 10, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }


IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1};
    IntS rval = Internal_Str_Print (DestString, Format, 1, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2};
    IntS rval = Internal_Str_Print (DestString, Format, 2, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3};
    IntS rval = Internal_Str_Print (DestString, Format, 3, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4};
    IntS rval = Internal_Str_Print (DestString, Format, 4, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5};
    IntS rval = Internal_Str_Print (DestString, Format, 5, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6};
    IntS rval = Internal_Str_Print (DestString, Format, 6, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7};
    IntS rval = Internal_Str_Print (DestString, Format, 7, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                  BasicVar Variable8)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8};
    IntS rval = Internal_Str_Print (DestString, Format, 8, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                  BasicVar Variable8, BasicVar Variable9)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9};
    IntS rval = Internal_Str_Print (DestString, Format, 9, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Print(StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                  BasicVar Variable8, BasicVar Variable9, BasicVar Variable10)
    {
	UTL_TRACE_BIFS_SSITE();

    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9, &Variable10};
    IntS rval = Internal_Str_Print (DestString, Format, 10, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS Scanned_Elements_Count(int num_of_success, int error_code)
    {
    if(num_of_success == 0)
        {
        lcl_errno = error_code;
        return (IntS(-1));
        }
    else
        {
        return (IntS(num_of_success));
        }
    }

//##############################################################################
//
//      S C A N   (internal)
//
//##############################################################################
//################################################################################
//##
//##    STRING SCAN
//##
//################################################################################
IntS Internal_ScanIntS (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    IntS var = (*bv_ptr).GetIntS();
    int len, val;

    if ((in_str) && (len = sscanf (in_str, Format, &val)))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;
            return (IntS(-1));
            }

        if (Unit != NULL)
            {
            val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
            //        var.SetUnits(Unit);
            }
        
        var = val;
        *bv_ptr = var;
        
        return IntS(len);
        }
    else    //bail
        {
	  lcl_errno = EINVAL; 
        return (IntS(-1));
        }
    }

IntS Internal_ScanIntS1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len = 0;
    int val = 0;
    int use_space = 0;
    IntS1D var = (*bv_ptr).GetIntS1D();
    int asize = var.GetSize();
    int *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }

                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize);    
    }

IntS Internal_ScanIntS2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    int val;
    int use_space = 0;
    IntS2D var = (*bv_ptr).GetIntS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;

    int *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize * asize2);
    }

#ifdef ENABLE_3D
IntS Internal_ScanIntS3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, val;
    int use_space = 0;
    IntS3D var = (*bv_ptr).GetIntS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);
    int *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                lcl_errno = EINVAL;
                return IntS(-1);
                }
            }
        }
    return IntS(asize * asize2 * asize3);
    }
#endif

IntS Internal_ScanIntM (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    int use_space = 0;
    IntM var = (*bv_ptr).GetIntM();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                //        var.SetUnits(Unit);
                }
            
            var[*si1] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanIntM1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    int use_space = 0;
    IntM1D var = (*bv_ptr).GetIntM1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanIntM2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    int use_space = 0;
    IntM2D var = (*bv_ptr).GetIntM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, Format, &val)))
                    {
                    if (len < 0)
                        {
                        if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    cnt++;
                    if (Unit != NULL)
                        {
                        val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                        //        var.SetUnits(Unit);
                        }
                    
                    var[*si1][iloop2][iloop] = val;
                    }
                else    //bail
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                num_of_success++;
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanIntM3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    int use_space = 0;
    IntM3D var = (*bv_ptr).GetIntM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        {
                        // Look for a space for new string start
                        in_str = strstr(in_str, " ");
                        if (in_str)
                            in_str++;  //Bump it to one past space.
                        }
                    if ((in_str) && (len = sscanf (in_str, Format, &val)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        cnt++;
                        if (Unit != NULL)
                            {
                            val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                            //        var.SetUnits(Unit);
                            }
                        
                        var[*si1][iloop3][iloop2][iloop] = val;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }
#endif


IntS Internal_ScanIntSL (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    int use_space = 0;
    IntSL var = (*bv_ptr).GetIntSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                //        var.SetUnits(Unit);
                }
            
            var[iloop] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanIntML (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    int use_space = 0;
    IntML var = (*bv_ptr).GetIntML();
    IntM asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

//################################################################################
//                 UNSIGNED
//################################################################################

IntS Internal_ScanUnsignedS (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    UnsignedS var = (*bv_ptr).GetUnsignedS();
    
    if ((in_str) && (len = sscanf (in_str, Format, &val)))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;
            return (IntS(-1));
            }
        if (Unit != NULL)
            {
            val = unsigned(((double)val * scale) + 0.5);
            //        var.SetUnits(Unit);
            }
        
        var = val;
        *bv_ptr = var;
        
        return IntS(len);
        }
    else    //bail
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    }

IntS Internal_ScanUnsignedS1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    int use_space = 0;
    UnsignedS1D var = (*bv_ptr).GetUnsignedS1D();
    int asize = var.GetSize();
    unsigned *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) + 0.5);
                    //        var.SetUnits(Unit);
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize);    
    }

IntS Internal_ScanUnsignedS2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    int use_space = 0;
    UnsignedS2D var = (*bv_ptr).GetUnsignedS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    unsigned *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) + 0.5);
                    //        var.SetUnits(Unit);
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize * asize2);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanUnsignedS3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    int use_space = 0;
    UnsignedS3D var = (*bv_ptr).GetUnsignedS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);
    unsigned *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) + 0.5);
                    //        var.SetUnits(Unit);
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                lcl_errno = EINVAL;
                return IntS(-1);
                }
            }
        }
    return IntS(asize * asize2 * asize3);    
    }
#endif

IntS Internal_ScanUnsignedM (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    int use_space = 0;
    UnsignedM var = (*bv_ptr).GetUnsignedM();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = unsigned(((double)val * scale) +  0.5);
                //        var.SetUnits(Unit);
                }
            
            var[*si1] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanUnsignedM1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    int use_space = 0;
    UnsignedM1D var = (*bv_ptr).GetUnsignedM1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) +  0.5);
                    //        var.SetUnits(Unit);
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanUnsignedM2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
     {
    int len, cnt = 0;
    unsigned val;
    int use_space = 0;
    UnsignedM2D var = (*bv_ptr).GetUnsignedM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, Format, &val)))
                    {
                    if (len < 0)
                        {
                        if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    cnt++;
                    if (Unit != NULL)
                        {
                        val = unsigned(((double)val * scale) +  0.5);
                        //        var.SetUnits(Unit);
                        }
                    
                    var[*si1][iloop2][iloop] = val;
                    }
                else    //bail
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                num_of_success++;
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanUnsignedM3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
    int len, cnt = 0;
    unsigned val;
    int use_space = 0;
    UnsignedM3D var = (*bv_ptr).GetUnsignedM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        {
                        // Look for a space for new string start
                        in_str = strstr(in_str, " ");
                        if (in_str)
                            in_str++;  //Bump it to one past space.
                        }
                    if ((in_str) && (len = sscanf (in_str, Format, &val)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        cnt++;
                        if (Unit != NULL)
                            {
                            val = unsigned(((double)val * scale) +  0.5);
                            //        var.SetUnits(Unit);
                            }
                        
                        var[*si1][iloop3][iloop2][iloop] = val;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }
#endif

IntS Internal_ScanUnsignedSL (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    int use_space = 0;
    UnsignedSL var = (*bv_ptr).GetUnsignedSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal = 0;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = unsigned(((double)val * scale) +  0.5);
                //        var.SetUnits(Unit);
                }
            
            var[iloop] = val;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanUnsignedML (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    int use_space = 0;
    UnsignedML var = (*bv_ptr).GetUnsignedML();
    IntM asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) +  0.5);
                    //        var.SetUnits(Unit);
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

//################################################################################
//                 FLOAT   
//################################################################################

// Get a modified format string for scan double
static char* GetFloatFormat (const char *Format)
    {
    static char format[14];
    int end;

    if (Format != NULL)
		{
        format[12] = 0;
        strncpy(format, Format, 12);
        end = strlen(format) - 1;
        if (end > 0 && format[end - 1] != 'l')
			{
        	format[end+1] = format[end];
        	format[end] = 'l';
        	format[end+2] = 0;
			}
		}
    else
    	format[0] = 0;
	return format;
    }

IntS Internal_ScanFloatS (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    FloatS var = (*bv_ptr).GetFloatS();

    if ((in_str) && (len = sscanf (in_str, format, &val)))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;
            return (IntS(-1));
            }
        if (Unit != NULL)
            {
        	val *= scale;
            var.SetUnits(Unit);
            }
        var = val;
        *bv_ptr = var;

        return IntS(len);
        }
    else    //bail
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    }

IntS Internal_ScanFloatS1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    int use_space = 0;
    FloatS1D var = (*bv_ptr).GetFloatS1D();
    int asize = var.GetSize();
    double *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    }
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize);    
    }

IntS Internal_ScanFloatS2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    int use_space = 0;
    FloatS2D var = (*bv_ptr).GetFloatS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    double *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    }
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize * asize2);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanFloatS3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    int use_space = 0;
    FloatS3D var = (*bv_ptr).GetFloatS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);
    double *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &val)))
                {
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    }
                *value_from = val;
                }
            else    //bail
                {
                lcl_errno = EINVAL;
                return IntS(-1);
                }
            }
        }
    return IntS(asize * asize2 * asize3);    
    }
#endif


IntS Internal_ScanFloatM (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    int use_space = 0;
    FloatM var = (*bv_ptr).GetFloatM();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, format, &val)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val *= scale;
                var.SetUnits(Unit);
                }
            var[*si1] = val;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanFloatM1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    int use_space = 0;
    FloatM1D var = (*bv_ptr).GetFloatM1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    }
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanFloatM2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
     {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    int use_space = 0;
    FloatM2D var = (*bv_ptr).GetFloatM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, format, &val)))
                    {
                    if (len < 0)
                        {
                        if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    cnt++;
                    if (Unit != NULL)
                        {
                    	val *= scale;
                        var.SetUnits(Unit);
                        }
                    var[*si1][iloop2][iloop] = val;
                    }
                else    //bail
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                num_of_success++;
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


#ifdef ENABLE_3D
IntS Internal_ScanFloatM3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    int use_space = 0;
    FloatM3D var = (*bv_ptr).GetFloatM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        {
                        // Look for a space for new string start
                        in_str = strstr(in_str, " ");
                        if (in_str)
                            in_str++;  //Bump it to one past space.
                        }
                    if ((in_str) && (len = sscanf (in_str, format, &val)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        cnt++;
                        if (Unit != NULL)
                            {
                        	val *= scale;
                            var.SetUnits(Unit);
                            }
                        var[*si1][iloop3][iloop2][iloop] = val;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }
#endif


IntS Internal_ScanFloatSL (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    int use_space = 0;
    FloatSL var = (*bv_ptr).GetFloatSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, format, &val)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
            	val *= scale;
                var.SetUnits(Unit);
                }
            var[iloop] = val;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanFloatML (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    int use_space = 0;
    FloatML var = (*bv_ptr).GetFloatML();
    IntM asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    }
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

//################################################################################
//                 STRING  
//################################################################################

// Get a modified format string for scan string
//   in case of error format return NULL
static char* GetStringFormat (const char *Format)
    {
    static char format[8] = "%";
    char *pstr;
    int num;

    if (Format != NULL)
        {
    	if (Format[1] == 's')
    	    {
    		snprintf(format + 1, sizeof(format) - 1, "%is", TEMP_STR_SIZE - 1);
    		return format;
    	    }
    	else
    	    {
    		if (Format[1] == '*')
    		    return (char *)Format;
       	    else
       	        {
       	    	if (isdigit(int(Format[1])))
       	            {
       		        num = strtol(Format + 1, &pstr, 10);
       		        if (pstr[0] == 's')
       		            {
       			        if (num > TEMP_STR_SIZE - 1)
       				        num = TEMP_STR_SIZE - 1;
        		        snprintf(format + 1, sizeof(format) - 1, "%is", num);
        		        return format;
       		            }
       	            }
                }
       	    }
        }
  	return NULL;
	}

IntS Internal_ScanStringS (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len = -1;
    StringS var = (*bv_ptr).GetStringS();
    if ((in_str) && (format == NULL || (len = sscanf (in_str, format, &str))))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;   
            return (IntS(-1));
            }
        var = str;
        *bv_ptr = var;

        return IntS(1);
        }
    else    //bail
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    }

IntS Internal_ScanStringS1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    StringS1D var = (*bv_ptr).GetStringS1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            var[iloop] = str;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(asize);    
    }

IntS Internal_ScanStringS2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    StringS2D var = (*bv_ptr).GetStringS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                var[iloop2][iloop] = str;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2);
    }

#ifdef ENABLE_3D
IntS Internal_ScanStringS3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    StringS3D var = (*bv_ptr).GetStringS3D();

    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (int iloop3 = 0; iloop3 < asize3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, format, &str)))
                    {
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    var[iloop3][iloop2][iloop] = str;
                    }
                else    //bail
                    {
                    lcl_errno = EINVAL;
                    return IntS(-1);
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2 * asize3);
    }
#endif


IntS Internal_ScanStringM (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    StringM var = (*bv_ptr).GetStringM();
    int iloop = 0;
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, ++iloop)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            var[*si1] = str;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(iloop);
    }

IntS Internal_ScanStringM1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    StringM1D var = (*bv_ptr).GetStringM1D();
    int asize = var.GetSize();
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                var[*si1][iloop] = str;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            total++;
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }


IntS Internal_ScanStringM2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
     {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    StringM2D var = (*bv_ptr).GetStringM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, format, &str)))
                    {
                    if (len < 0)
                        {
                        if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    var[*si1][iloop2][iloop] = str;
                    }
                else    //bail
                    {
                    if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                total++;
                }
            }
        }

    *bv_ptr = var;
    return IntS(total);
    }


#ifdef ENABLE_3D
IntS Internal_ScanStringM3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    StringM3D var = (*bv_ptr).GetStringM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        {
                        // Look for a space for new string start
                        in_str = strstr(in_str, " ");
                        if (in_str)
                            in_str++;  //Bump it to one past space.
                        }
                    if ((in_str) && (len = sscanf (in_str, format, &str)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        var[*si1][iloop3][iloop2][iloop] = str;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    total++;
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }
#endif


IntS Internal_ScanStringSL (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    StringSL var = (*bv_ptr).GetStringSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            var[iloop] = str;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(asize);    
    }


IntS Internal_ScanStringML (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    StringML var = (*bv_ptr).GetStringML();
    IntM asize = var.GetSize();
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                var[*si1][iloop] = str;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            total++;
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }


//################################################################################
//                 BOOL     
//################################################################################


IntS Internal_ScanBoolS (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    BoolS var = (*bv_ptr).GetBoolS();

    if ((in_str) && (len = sscanf (in_str, Format, &str)))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;   
            return (IntS(-1));
            }
        if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
            var = true;
        else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
            var = false;
        else
            {
            lcl_errno = EINVAL;
            return IntS(-1);
            }
        }
    else    //bail
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    *bv_ptr = var;
    return IntS(1);    
    }

IntS Internal_ScanBoolS1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    BoolS1D var = (*bv_ptr).GetBoolS1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, Format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                var[iloop] = true;
            else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                var[iloop] = false;
            else
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(asize);    
    }

IntS Internal_ScanBoolS2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    BoolS2D var = (*bv_ptr).GetBoolS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                    var[iloop2][iloop] = true;
                else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                    var[iloop2][iloop] = false;
                else
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanBoolS3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    int use_space = 0;
    BoolS3D var = (*bv_ptr).GetBoolS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (int iloop3 = 0; iloop3 < var.GetSize(3); iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, Format, &str)))
                    {
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                        var[iloop3][iloop2][iloop] = true;
                    else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                        var[iloop3][iloop2][iloop] = false;
                    else
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                else    //bail
                    {
                    lcl_errno = EINVAL;
                    return IntS(-1);
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2);    
    }
#endif


IntS Internal_ScanBoolM (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    BoolM var = (*bv_ptr).GetBoolM();
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (use_space++ > 0)  // Only false the 1st time
            {
            // Look for a space for new string start
            in_str = strstr(in_str, " ");
            if (in_str)
                in_str++;  //Bump it to one past space.
            }
        if ((in_str) && (len = sscanf (in_str, Format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                var[*si1] = true;
            else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                var[*si1] = false;
            else
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        total++;
        }
    *bv_ptr = var;
    return IntS(total);
    }


IntS Internal_ScanBoolM1D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    BoolM1D var = (*bv_ptr).GetBoolM1D();
    int asize = var.GetSize();
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if (use_space++ > 0)  // Only false the 1st time
                {
                // Look for a space for new string start
                in_str = strstr(in_str, " ");
                if (in_str)
                    in_str++;  //Bump it to one past space.
                }
            if ((in_str) && (len = sscanf (in_str, Format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                    var[*si1][iloop] = true;
                else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                    var[*si1][iloop] = false;
                else
                    {
                    if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            total++;
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }


IntS Internal_ScanBoolM2D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    BoolM2D var = (*bv_ptr).GetBoolM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if (use_space++ > 0)  // Only false the 1st time
                    {
                    // Look for a space for new string start
                    in_str = strstr(in_str, " ");
                    if (in_str)
                        in_str++;  //Bump it to one past space.
                    }
                if ((in_str) && (len = sscanf (in_str, Format, &str)))
                    {
                    if (len < 0)
                        {
                        if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                        var[*si1][iloop2][iloop] = true;
                    else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                        var[*si1][iloop2][iloop] = false;
                    else
                        {
                        if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    }
                else    //bail
                    {
                    if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                total++;
                }
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }

#ifdef ENABLE_3D
IntS Internal_ScanBoolM3D (const char *&in_str, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    int use_space = 0;
    int use_space = 0;
    BoolM3D var = (*bv_ptr).GetBoolM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if (use_space++ > 0)  // Only false the 1st time
                        {
                        // Look for a space for new string start
                        in_str = strstr(in_str, " ");
                        if (in_str)
                            in_str++;  //Bump it to one past space.
                        }
                    if ((in_str) && (len = sscanf (in_str, Format, &str)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                            var[*si1][iloop3][iloop2][iloop] = true;
                        else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                            var[*si1][iloop3][iloop2][iloop] = false;
                        else
                            {
                            lcl_errno = EINVAL;
                            return IntS(-1);
                            }
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    total++;
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }
#endif


//################################################################################
//##
//##    FILE SCAN
//##
//################################################################################

IntS Internal_ScanIntS (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, val;
    IntS var = (*bv_ptr).GetIntS();

    len = fscanf (file_no, Format, &val);

    if (len > 0)
        {
        if (Unit != NULL)
            {
            val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
            //        Value.SetUnits(Unit);
            len = fscanf (file_no, "%*s");
            if (len < 0)
                {
                lcl_errno = E2BIG;
                return (IntS(-1));
                }
            }
        
        var = val;
        *bv_ptr = var;
        
        return IntS(1);
        }
    else if (len < 0)
        {
        lcl_errno = E2BIG;   
        return (IntS(-1));
        }
    else  // len == 0
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    }

IntS Internal_ScanIntS1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, val;
    IntS1D var = (*bv_ptr).GetIntS1D();
    int asize = var.GetSize();
    int *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize);    
    }

IntS Internal_ScanIntS2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, val;
    IntS2D var = (*bv_ptr).GetIntS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize * asize2);
    }

#ifdef ENABLE_3D
IntS Internal_ScanIntS3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, val;
    IntS3D var = (*bv_ptr).GetIntS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);
    int *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                lcl_errno = EINVAL;
                return IntS(-1);
                }
            }
        }
    return IntS(asize * asize2 * asize3);
    }
#endif

IntS Internal_ScanIntM (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    IntM var = (*bv_ptr).GetIntM();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if ((len = fscanf (file_no, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                //        var.SetUnits(Unit);
                len = fscanf (file_no, "%*s");
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                }
            
            var[*si1] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanIntM1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    IntM1D var = (*bv_ptr).GetIntM1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanIntM2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    IntM2D var = (*bv_ptr).GetIntM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, Format, &val)))
                    {
                    if (len < 0)
                        {
                        if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    cnt++;
                    if (Unit != NULL)
                        {
                        val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                        //        var.SetUnits(Unit);
                        len = fscanf (file_no, "%*s");
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        }
                    
                    var[*si1][iloop2][iloop] = val;
                    }
                else    //bail
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                num_of_success++;
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanIntM3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    IntM3D var = (*bv_ptr).GetIntM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if ((len = fscanf (file_no, Format, &val)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        cnt++;
                        if (Unit != NULL)
                            {
                            val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                            //        var.SetUnits(Unit);
                            len = fscanf (file_no, "%*s");
                            if (len < 0)
                                {
                                lcl_errno = E2BIG;   
                                return (IntS(-1));
                                }
                            }
                        
                        var[*si1][iloop3][iloop2][iloop] = val;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }
#endif


IntS Internal_ScanIntSL (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    int val;
    IntSL var = (*bv_ptr).GetIntSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if ((len = fscanf (file_no, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                //        var.SetUnits(Unit);
                len = fscanf (file_no, "%*s");
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                }
            
            var[iloop] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanIntML (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    IntML var = (*bv_ptr).GetIntML();
    int len, cnt = 0;
    int val;
    IntM asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = int(((double)val * scale) + ((val < 0) ? -0.5 : 0.5));
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

//################################################################################
//                 UNSIGNED
//################################################################################

IntS Internal_ScanUnsignedS (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    UnsignedS var = (*bv_ptr).GetUnsignedS();
    
    len = fscanf (file_no, Format, &val);

    if (len > 0)
        {
        if (Unit != NULL)
            {
            val = unsigned(((double)val * scale) +  0.5);
            //        Value.SetUnits(Unit);
            len = fscanf (file_no, "%*s");
            if (len < 0)
                {
                lcl_errno = E2BIG;
                return (IntS(-1));
                }
            }

        var = val;
        *bv_ptr = var;

        return IntS(1);
        }
    else if (len < 0)
        {
        lcl_errno = E2BIG;   
        return (IntS(-1));
        }
    else  // len == 0
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    }

IntS Internal_ScanUnsignedS1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    UnsignedS1D var = (*bv_ptr).GetUnsignedS1D();
    int asize = var.GetSize();
    unsigned *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) + 0.5);
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                   }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize);    
    }

IntS Internal_ScanUnsignedS2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    UnsignedS2D var = (*bv_ptr).GetUnsignedS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    unsigned *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) + 0.5);
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize * asize2);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanUnsignedS3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len;
    unsigned val;
    UnsignedS3D var = (*bv_ptr).GetUnsignedS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);
    unsigned *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) + 0.5);
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                *value_from = val;
                }
            else    //bail
                {
                lcl_errno = EINVAL;
                return IntS(-1);
                }
            }
        }
    return IntS(asize * asize2 * asize3);    
    }
#endif

IntS Internal_ScanUnsignedM (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    UnsignedM var = (*bv_ptr).GetUnsignedM();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if ((len = fscanf (file_no, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = unsigned(((double)val * scale) +  0.5);
                //        var.SetUnits(Unit);
                len = fscanf (file_no, "%*s");
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                }
            
            var[*si1] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanUnsignedM1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    UnsignedM1D var = (*bv_ptr).GetUnsignedM1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) +  0.5);
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanUnsignedM2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
     {
    int len, cnt = 0;
    unsigned val;
    UnsignedM2D var = (*bv_ptr).GetUnsignedM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, Format, &val)))
                    {
                    if (len < 0)
                        {
                        if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    cnt++;
                    if (Unit != NULL)
                        {
                        val = unsigned(((double)val * scale) +  0.5);
                        //        var.SetUnits(Unit);
                        len = fscanf (file_no, "%*s");
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        }
                    
                    var[*si1][iloop2][iloop] = val;
                    }
                else    //bail
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                num_of_success++;
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanUnsignedM3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
    int len, cnt = 0;
    unsigned val;
    UnsignedM3D var = (*bv_ptr).GetUnsignedM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if ((len = fscanf (file_no, Format, &val)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        cnt++;
                        if (Unit != NULL)
                            {
                            val = unsigned(((double)val * scale) +  0.5);
                            //        var.SetUnits(Unit);
                            len = fscanf (file_no, "%*s");
                            if (len < 0)
                                {
                                lcl_errno = E2BIG;   
                                return (IntS(-1));
                                }
                            }
                        
                        var[*si1][iloop3][iloop2][iloop] = val;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }
#endif

IntS Internal_ScanUnsignedSL (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    UnsignedSL var = (*bv_ptr).GetUnsignedSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if ((len = fscanf (file_no, Format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
                val = unsigned(((double)val * scale) +  0.5);
                //        var.SetUnits(Unit);
                len = fscanf (file_no, "%*s");
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                }
            
            var[iloop] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanUnsignedML (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    int len, cnt = 0;
    unsigned val;
    UnsignedML var = (*bv_ptr).GetUnsignedML();
    IntM asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if ((len = fscanf (file_no, Format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                    val = unsigned(((double)val * scale) +  0.5);
                    //        var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    }
                
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

//################################################################################
//                 FLOAT   
//################################################################################

IntS Internal_ScanFloatS (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    FloatS var = (*bv_ptr).GetFloatS();

    len = fscanf (file_no, format, &val);

    if (len > 0)
        {
        if (Unit != NULL)
            {
            val *= scale;
            var.SetUnits(Unit);
            len = fscanf (file_no, "%*s");
            if (len < 0)
                {
                lcl_errno = E2BIG;
                return (IntS(-1));
                }
            }
        var = val;
        *bv_ptr = var;
        return IntS(1);
        }
    else if (len < 0)
        {
        lcl_errno = E2BIG;   
        return (IntS(-1));
        }
    else  // len == 0
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    }

IntS Internal_ScanFloatS1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    FloatS1D var = (*bv_ptr).GetFloatS1D();
    int asize = var.GetSize();
    double *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                    }
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize);    
    }

IntS Internal_ScanFloatS2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    FloatS2D var = (*bv_ptr).GetFloatS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    double *value_from, *value_to;
    int num_of_success = 0;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, format, &val)))
                {
                if (len < 0)
                    {
                    return Scanned_Elements_Count(num_of_success, E2BIG);
                    }
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                    }
                *value_from = val;
                }
            else    //bail
                {
                return Scanned_Elements_Count(num_of_success, EINVAL);
                }
            num_of_success++;
            }
        }
    return IntS(asize * asize2);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanFloatS3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len;
    double val;
    FloatS3D var = (*bv_ptr).GetFloatS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);
    double *value_from, *value_to;

    if ((UTL_SV_Helpers::GetPointers(var, value_from, value_to)))
        {
        for( ;value_from != value_to;  value_from++ )
            {
            if ((len = fscanf (file_no, format, &val)))
                {
                if (len < 0)
                    {
                    lcl_errno = E2BIG;
                    return (IntS(-1));
                    }
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                    }
                *value_from = val;
                }
            else    //bail
                {
                lcl_errno = EINVAL;
                return IntS(-1);
                }
            }
        }
    return IntS(asize * asize2 * asize3);    
    }
#endif


IntS Internal_ScanFloatM (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    FloatM var = (*bv_ptr).GetFloatM();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if ((len = fscanf (file_no, format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
            	val *= scale;
                var.SetUnits(Unit);
                len = fscanf (file_no, "%*s");
                if (len < 0)
                    {
                    lcl_errno = E2BIG;   
                    return (IntS(-1));
                    }
                }
            var[*si1] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

IntS Internal_ScanFloatM1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    FloatM1D var = (*bv_ptr).GetFloatM1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                    }
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanFloatM2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
     {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    FloatM2D var = (*bv_ptr).GetFloatM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, format, &val)))
                    {
                    if (len < 0)
                        {
                        if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    cnt++;
                    if (Unit != NULL)
                        {
                    	val *= scale;
                        var.SetUnits(Unit);
                        len = fscanf (file_no, "%*s");
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        }
                    var[*si1][iloop2][iloop] = val;
                    }
                else    //bail
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                num_of_success++;
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


#ifdef ENABLE_3D
IntS Internal_ScanFloatM3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    FloatM3D var = (*bv_ptr).GetFloatM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    len = fscanf (file_no, format, &val);
                    if (len < 0)
                    {
                        cnt++;
                        if (Unit != NULL)
                            {
                        	val *= scale;
                            var.SetUnits(Unit);
                            len = fscanf (file_no, "%*s");
                            if (len < 0)
                                {
                                lcl_errno = E2BIG;
                                return (IntS(-1));
                                }
                            }
                        var[*si1][iloop3][iloop2][iloop] = val;
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                }
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }
#endif


IntS Internal_ScanFloatSL (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    FloatSL var = (*bv_ptr).GetFloatSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if ((len = fscanf (file_no, format, &val)))
            {
            if (len < 0)
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            cnt++;
            if (Unit != NULL)
                {
            	val *= scale;
                var.SetUnits(Unit);
                len = fscanf (file_no, "%*s");
                if (len < 0)
                    {
                    lcl_errno = E2BIG;
                    return (IntS(-1));
                    }
                }
            var[iloop] = val;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }


IntS Internal_ScanFloatML (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetFloatFormat(Format);
    int len, cnt = 0;
    double val;
    FloatML var = (*bv_ptr).GetFloatML();
    IntM asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if ((len = fscanf (file_no, format, &val)))
                {
                if (len < 0)
                    {
                    if((returnVal = Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                cnt++;
                if (Unit != NULL)
                    {
                	val *= scale;
                    var.SetUnits(Unit);
                    len = fscanf (file_no, "%*s");
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;
                        return (IntS(-1));
                        }
                    }
                var[*si1][iloop] = val;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    
    return IntS(cnt);    
    }

//################################################################################
//                 STRING  
//################################################################################


IntS Internal_ScanStringS (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    StringS var = (*bv_ptr).GetStringS();
    if ((len = fscanf (file_no, format, &str)))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;   
            return (IntS(-1));
            }
        var = str;
        }
    else    //bail
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    *bv_ptr = var;

    return IntS(1);
    }

IntS Internal_ScanStringS1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    StringS1D var = (*bv_ptr).GetStringS1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal = 0;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if ((len = fscanf (file_no, format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            var[iloop] = str;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(asize);    
    }

IntS Internal_ScanStringS2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    StringS2D var = (*bv_ptr).GetStringS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal = 0;

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                var[iloop2][iloop] = str;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2);
    }

#ifdef ENABLE_3D
IntS Internal_ScanStringS3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    StringS3D var = (*bv_ptr).GetStringS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (int iloop3 = 0; iloop3 < var.GetSize(3); iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, format, &str)))
                    {
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    var[iloop3][iloop2][iloop] = str;
                    }
                else    //bail
                    {
                    lcl_errno = EINVAL;
                    return IntS(-1);
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2 * asize3);
    }
#endif


IntS Internal_ScanStringM (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    int iloop = 0;
    StringM var = (*bv_ptr).GetStringM();
    int num_of_success = 0;
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, ++iloop)
        {
        if ((len = fscanf (file_no, format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            var[*si1] = str;
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(iloop);
    }

IntS Internal_ScanStringM1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    StringM1D var = (*bv_ptr).GetStringM1D();
    int asize = var.GetSize();
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                var[*si1][iloop] = str;
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            total++;
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }


IntS Internal_ScanStringM2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
     {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    StringM2D var = (*bv_ptr).GetStringM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, format, &str)))
                    {
                    if (len < 0)
                        {
                        if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    var[*si1][iloop2][iloop] = str;
                    }
                else    //bail
                    {
                    if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                total++;
                }
            }
        }

    *bv_ptr = var;
    return IntS(total);
    }


#ifdef ENABLE_3D
IntS Internal_ScanStringM3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    StringM3D var = (*bv_ptr).GetStringM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if ((len = fscanf (file_no, format, &str)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;
                            return (IntS(-1));
                            }
                        var[*si1][iloop3][iloop2][iloop] = str;
                        
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    total++;
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }
#endif


IntS Internal_ScanStringSL (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len;
    StringSL var = (*bv_ptr).GetStringSL();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal = 0;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if ((len = fscanf (file_no, format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            var[iloop] = str;
            }
        else    //bail
            {
            if((returnVal = Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(asize);    
    }


IntS Internal_ScanStringML (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
	const char *format = GetStringFormat(Format);
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    StringML var = (*bv_ptr).GetStringML();
    IntM asize = var.GetSize();
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize[*si1]; iloop++)
            {
            if ((len = fscanf (file_no, format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                var[*si1][iloop] = str;
                }
            else    //bail
                {
                if((returnVal = Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            total++;
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }


//################################################################################
//                 BOOL     
//################################################################################


IntS Internal_ScanBoolS (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    BoolS var = (*bv_ptr).GetBoolS();

    if ((len = fscanf (file_no, Format, &str)))
        {
        if (len < 0)
            {
            lcl_errno = E2BIG;   
            return (IntS(-1));
            }
        if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
            var = true;
        else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
            var = false;
        else
            {
            lcl_errno = EINVAL;
            return IntS(-1);
            }
        }
    else    //bail
        {
        lcl_errno = EINVAL;
        return IntS(-1);
        }
    *bv_ptr = var;
    return IntS(1);    
    }

IntS Internal_ScanBoolS1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    BoolS1D var = (*bv_ptr).GetBoolS1D();
    int asize = var.GetSize();
    int num_of_success = 0;
    IntS returnVal = 0;

    for (int iloop = 0; iloop <asize; iloop++)
        {
        if ((len = fscanf (file_no, Format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                var[iloop] = true;
            else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                var[iloop] = false;
            else
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        num_of_success++;
        }
    *bv_ptr = var;
    return IntS(asize);    
    }

IntS Internal_ScanBoolS2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    BoolS2D var = (*bv_ptr).GetBoolS2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int num_of_success = 0;
    IntS returnVal = 0;

    for (int iloop2 = 0; iloop2 < asize2; iloop2++)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, Format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                    var[iloop2][iloop] = true;
                else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                    var[iloop2][iloop] = false;
                else
                    {
                    if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(num_of_success, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            num_of_success++;
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2);    
    }

#ifdef ENABLE_3D
IntS Internal_ScanBoolS3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len;
    bool val;
    BoolS3D var = (*bv_ptr).GetBoolS3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (int iloop3 = 0; iloop3 < var.GetSize(3); iloop3++)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, Format, &str)))
                    {
                    if (len < 0)
                        {
                        lcl_errno = E2BIG;   
                        return (IntS(-1));
                        }
                    if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                        var[iloop3][iloop2][iloop] = true;
                    else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                        var[iloop3][iloop2][iloop] = false;
                    else
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    }
                else    //bail
                    {
                    lcl_errno = EINVAL;
                    return IntS(-1);
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(asize * asize2 * asize3);
    }
#endif


IntS Internal_ScanBoolM (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    BoolM var = (*bv_ptr).GetBoolM();
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if ((len = fscanf (file_no, Format, &str)))
            {
            if (len < 0)
                {
                if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                var[*si1] = true;
            else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                var[*si1] = false;
            else
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            }
        else    //bail
            {
            if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                *bv_ptr = var;
            return returnVal;
            }
        total++;
        }
    *bv_ptr = var;
    return IntS(total);
    }


IntS Internal_ScanBoolM1D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    BoolM1D var = (*bv_ptr).GetBoolM1D();
    int asize = var.GetSize();
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop <asize; iloop++)
            {
            if ((len = fscanf (file_no, Format, &str)))
                {
                if (len < 0)
                    {
                    if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                    var[*si1][iloop] = true;
                else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                    var[*si1][iloop] = false;
                else
                    {
                    if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                }
            else    //bail
                {
                if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                    *bv_ptr = var;
                return returnVal;
                }
            total++;
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }


IntS Internal_ScanBoolM2D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
    {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    BoolM2D var = (*bv_ptr).GetBoolM2D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    IntS returnVal = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (int iloop = 0; iloop <asize; iloop++)
                {
                if ((len = fscanf (file_no, Format, &str)))
                    {
                    if (len < 0)
                        {
                        if((returnVal =  Scanned_Elements_Count(total, E2BIG)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                        var[*si1][iloop2][iloop] = true;
                    else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                        var[*si1][iloop2][iloop] = false;
                    else
                        {
                        if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                            *bv_ptr = var;
                        return returnVal;
                        }
                    }
                else    //bail
                    {
                    if((returnVal =  Scanned_Elements_Count(total, EINVAL)) > 0)
                        *bv_ptr = var;
                    return returnVal;
                    }
                total++;
                }
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }

#ifdef ENABLE_3D
IntS Internal_ScanBoolM3D (FILE *file_no, const char * Format, const char * Unit, double scale, BasicVar *bv_ptr)
   {
    char str[TEMP_STR_SIZE];
    int len, total = 0;
    bool val;
    BoolM3D var = (*bv_ptr).GetBoolM3D();
    int asize = var.GetSize(1);
    int asize2 = var.GetSize(2);
    int asize3 = var.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (int iloop2 = 0; iloop2 <asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    if ((len = fscanf (file_no, Format, &str)))
                        {
                        if (len < 0)
                            {
                            lcl_errno = E2BIG;   
                            return (IntS(-1));
                            }
                        if ((strstr (str, "true")) || (strstr (str, "True")) || (strstr (str, "TRUE")))
                            var[*si1][iloop3][iloop2][iloop] = true;
                        else if ((strstr (str, "false")) || (strstr (str, "False")) || (strstr (str, "FALSE")))
                            var[*si1][iloop3][iloop2][iloop] = false;
                        else
                            {
                            lcl_errno = EINVAL;
                            return IntS(-1);
                            }
                        }
                    else    //bail
                        {
                        lcl_errno = EINVAL;
                        return IntS(-1);
                        }
                    total++;
                    }
                }
            }
        }
    *bv_ptr = var;
    return IntS(total);
    }
#endif


static DSP_HDR dspbuffer;
static DSP_HDR *dsp_buf   = {&dspbuffer}; 

IntS Get_Stdin_Data (StringS& stdin_str)
    {
    extern MT_SOCK_IPC *nicif_sock_ptr;
    char msg_data[MAX_MBUF];
            
    //dget the environment variables from envif and set it
    //    IPC_MSG msg;
    STS sts;

    //setup hdr
    int obj_pos = 0;
    int buf_siz = MAX_MBUF;

    memset (msg_data, 0, sizeof(msg_data));
    
    if (nicif_sock_ptr == NULL)
        {
    	    char format[8] = "%";
    	    sprintf(format + 1, "%is", static_cast<int>(MAX_MBUF) - 1);
            fscanf(stdin, format, msg_data);
    	    stdin_str = StringS(msg_data);
            return (IntS(0));
        }

    LockFd lock(nicif_sock_ptr);
    nicif_sock_ptr->lock();
    tc_msg.write_msg(nicif_sock_ptr, DEV_STDIN, IO_READ, 1, STS_OK, sts);
    tc_msg.write_data (&obj_pos, sizeof (int), sts);
    tc_msg.write_data (&buf_siz, sizeof (int), sts);
    tc_msg.close_write(sts);
    nicif_sock_ptr->unlock();

    //check sts
    if (!sts.ok())
        {
        lcl_errno = errno;
        UTL_ErrorValueList  value_list;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Error writing IO_READ to envif", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return (IntS(-1));
        }

    tc_msg.read_reply(IO_R_READ, sts);

    // Just sift through the invalid replies.
    while (sts.code() == STS_BAD_REPLY)
        tc_msg.read_reply(IO_R_READ, sts);
        
    if (!sts.ok())
        {
        lcl_errno = errno;
        UTL_ErrorValueList  value_list;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Error reading reply of IO_READ from envif", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return (IntS(-1));
        }
    *dsp_buf = *tc_msg.rhdr(); 
    tc_msg.read_data (msg_data, dsp_buf->len, sts);
//     tc_msg.close_read(sts);
    
    if (!sts.ok())
        {
        lcl_errno = errno;
        UTL_ErrorValueList  value_list;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Error reading stdin data", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
        return (IntS(-1));
        }

    stdin_str = StringS(msg_data);
    return (IntS(0));
    }


// Check match format and file text
//-----  return true when match -------
static bool MatchFormatFile (FILE *&file_no, char *&format)
    {
   	char str[TEMP_STR_SIZE];
   	int len, status, tmp;
   	char *fmt_start = format;

   	len = strlen(format);
   	while (len > TEMP_STR_SIZE)
   	    {
   	    tmp = TEMP_STR_SIZE;
   	    status = fread(str, sizeof(char), tmp, file_no);
        if (status <= 0 || strncmp(str, fmt_start, tmp) != 0)
            return false;
   	    len -= tmp;
   	    fmt_start += tmp;
   	    }

    status = fread(str, sizeof(char), len, file_no);
    if (status <= 0 || strncmp(str, fmt_start, len) != 0)
        return false;
    else
    	return true;
    }


IntS Internal_Scan (const IntS& FileDescriptor, const StringS& Format, int count, BasicVar **BV_array)
    {
    IntS         retval(0);
    IntS         retval_tot(0);
    // 32_to_64_porting
    intptr_t     file_tmp;
    SV_TYPE      bv_type;
    SV_CONFIG    bv_config;
    BasicVar     bv, *bv_ptr;
    const char   *fmt_str, *tmp;
    const char   *fmt_str_tmp;
    char         *fmt, *fmt_start, *unit_str_start, *unit_str_end, *unit_tmp;
    char         *fmt_end, *Format_end;
    char         save;
    UNIT_VAL     unit;
    double       scale;
    bool         decimal_fmt = false;
    bool         hexadecimal_fmt = false;
    bool         ptr_arg = false;
    bool         copied_format = false;
    StringS      stdin_str("");
    IntS         stdin_res(0);
    StringS      cFormat;
    
    // Check for the occurance of '%%' in the format string and copy it if we find one because a '%%'
    // will result in modifying the format.
    int pos = Format.Find("%%");
    if (pos > 0)
        { 
	int slen = Format.Length() + 1; 
	fmt_str = new char[slen];
	fmt_str_tmp = Format;
	tmp = (char *)fmt_str_tmp;
	fmt = (char *)fmt_str;
	strncpy(fmt, tmp, slen);
	copied_format = true;
        }
    else 
        {
        fmt_str = Format;
	}

    lcl_errno = 0;
    errno = 0;
    
    file_tmp = FileDescriptor;

    if (file_tmp == IO.Stdin)
        {
        stdin_res = Get_Stdin_Data(stdin_str);
        retval_tot = Internal_Scan (stdin_str, Format, count, BV_array);
	if (copied_format)
	    delete[] fmt_str;
        return (retval_tot);
        }
    
    FILE* file_no = getFilePtr(file_tmp);
    fmt_start = (char *)fmt_str;
    Format_end = strchr(fmt_start, 0);
    fmt = strchr(fmt_start, '%');
    while ((fmt != NULL) && (*(fmt + 1) == '%'))  // Treat %% as ascii
        {
	// Have to remove one of the %'s and compress the string
	strcpy((fmt + 1), (fmt + 2));
	fmt = strchr((fmt + 2), '%');             // Skip over both and look for next %
	}  
    
    // Quick out for no format or data
    if ((count == 0) || (fmt == NULL))
        {
        if (!MatchFormatFile(file_no, fmt_start))
            {
	    if (copied_format)
		delete[] fmt_str;
	    lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Format", Format));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "No format specifications",
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            return (IntS(-1));
            }
	if (copied_format)
	    delete[] fmt_str;
        return (IntS(0));
        }

    // Match any non_space text before format
    if (fmt > fmt_start)
        {
        if (has_nonspace_text(fmt, fmt_start))  // See if the extra stuff is whitespace
            {
            *fmt = 0;
            if (!MatchFormatFile(file_no, fmt_start))
                {
                lcl_errno = EINVAL;
                *fmt = '%';
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Failed to match text before format",
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                }
            *fmt = '%';
            }
        fmt_start = fmt;  // Skip either the stuff matched or the whitespace
        }

    for (int iloop = 0; iloop < count; iloop++)
        {
        if (fmt == NULL)
            {
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Format", Format));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Incorrect or too short",
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	    if (copied_format)
	        delete[] fmt_str;
            return (IntS(-1));
            }

        // At this point fmt should point to the % in a format spec. fmt_end needs to point to
        // the char after the full format definition.
        IO_SPECIFIER_ERR fmt_error;
	decimal_fmt = hexadecimal_fmt = ptr_arg = FALSE;
        fmt_end = find_format_end (fmt, decimal_fmt, hexadecimal_fmt, ptr_arg, fmt_error);

        if (fmt_end == NULL)  // The format string ended before the format or unsupported specifier
            {
            lcl_errno = EINVAL;
            fmtErrorMsg(Format,fmt_error);
	    if (copied_format)
	        delete[] fmt_str;
            return (IntS(-1));
            }

        fmt_end++;   //Skip the last char of the format
        
        if (decimal_fmt && (*fmt_end == '['))
            {
            unit_str_start = unit_tmp = fmt_end;
            unit_str_start++;  // Incr past the '['
            unit_str_end = strchr(unit_str_start, ']');
            if (unit_str_end == NULL)
                {
                lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Missing closing units bracket", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                }

            *unit_tmp = 0;      // Terminate the format string
            *unit_str_end = 0;  // Terminate the string before ']'
            
            unit = unit_code(unit_str_start);
            scale = unit_scale(unit);
            unit_str_start = (char *)(baseunit_text(unit));

            fmt_end = unit_str_end + 1;  // 1 past the units ']'
            save = *fmt_end;             // So I can unconditionally restore it.
            }
        else
            {
            unit_str_start = unit_tmp = NULL;
            scale = 1.0;
            save = *fmt_end;
            *fmt_end = 0;
            }

        bv_ptr = BV_array[iloop];
        bv = *bv_ptr;
        bv_type = bv.GetType();
        bv_config = bv.GetConfig();

        // Make sure variable type is int
        if ((hexadecimal_fmt) && !((bv_type == SV_INT) || (bv_type == SV_UINT)))
            {
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Hex formats require int arguments",
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	    if (copied_format)
	        delete[] fmt_str;
            return (IntS(-1));
            }

        // Make sure variable type is string if a %s format was used
        if ((ptr_arg) && !((bv_type == SV_STRING) || (bv_type == SV_BOOL)))
            {
	    if (copied_format)
		delete[] fmt_str;
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "%s formats require string arguments", 
                             0, __FILE__, __LINE__);
            return (IntS(-1));
            }

        switch (bv_type)
            {
            case SV_INT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //IntS
                        retval = (Internal_ScanIntS (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //IntM
                        retval = (Internal_ScanIntM (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //IntS1D
                        retval = (Internal_ScanIntS1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //IntM1D
                        retval = (Internal_ScanIntM1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //IntS2D
                        retval = (Internal_ScanIntS2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //IntM2D
                        retval = (Internal_ScanIntM2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //IntS3D
                        retval = (Internal_ScanIntS3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //IntM3D
                        retval = (Internal_ScanIntM3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //IntSL
                        retval = (Internal_ScanIntSL (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //IntML
                        retval = (Internal_ScanIntML (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal Int config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported integer config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str; 
                        return (IntS(-1));
                        break;
                    }
                break;

            case SV_UINT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //UnsignedS
                        retval = (Internal_ScanUnsignedS (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //UnsignedM
                        retval = (Internal_ScanUnsignedM (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //UnsignedS1D
                        retval = (Internal_ScanUnsignedS1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //UnsignedM1D
                        retval = (Internal_ScanUnsignedM1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //UnsignedS2D
                        retval = (Internal_ScanUnsignedS2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //UnsignedM2D
                        retval = (Internal_ScanUnsignedM2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //UnsignedS3D
                        retval = (Internal_ScanUnsignedS3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //UnsignedM3D
                        retval = (Internal_ScanUnsignedM3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //UnsignedSL
                        retval = (Internal_ScanUnsignedSL (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //UnsignedML
                        retval = (Internal_ScanUnsignedML (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal Unsigned config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported unsigned config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_FLOAT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //FloatS
                        retval = (Internal_ScanFloatS (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //FloatM
                        retval = (Internal_ScanFloatM (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //FloatS1D
                        retval = (Internal_ScanFloatS1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //FloatM1D
                        retval = (Internal_ScanFloatM1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //FloatS2D
                        retval = (Internal_ScanFloatS2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //FloatM2D
                        retval = (Internal_ScanFloatM2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //FloatS3D
                        retval = (Internal_ScanFloatS3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //FloatM3D
                        retval = (Internal_ScanFloatM3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //FloatSL
                        retval = (Internal_ScanFloatSL (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //FloatML
                        retval = (Internal_ScanFloatML (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal Float config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported float config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_BOOL:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //BoolS
                        retval = (Internal_ScanBoolS (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //BoolM
                        retval = (Internal_ScanBoolM (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //BoolS1D
                        retval = (Internal_ScanBoolS1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //BoolM1D
                        retval = (Internal_ScanBoolM1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //BoolS2D
                        retval = (Internal_ScanBoolS2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //BoolM2D
                        retval = (Internal_ScanBoolM2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //BoolS3D
                        retval = (Internal_ScanBoolS3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //BoolM3D
                        retval = (Internal_ScanBoolM3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    default:
                        // Error - Illegal Bool config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported boolean config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_STRING:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //StringS
                        retval = (Internal_ScanStringS (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //StringM
                        retval = (Internal_ScanStringM (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //StringS1D
                        retval = (Internal_ScanStringS1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //StringM1D
                        retval = (Internal_ScanStringM1D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //StringS2D
                        retval = (Internal_ScanStringS2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //StringM2D
                        retval = (Internal_ScanStringM2D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //StringS3D
                        retval = (Internal_ScanStringS3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //StringM3D
                        retval = (Internal_ScanStringM3D (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //StringSL
                        retval = (Internal_ScanStringSL (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //StringML
                        retval = (Internal_ScanStringML (file_no, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal String config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported string config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;

            default:
                // Error - Illegal type for Scan
                lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported variable type for Scan", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                break;
            }
        if (retval == -1)
	    {
	    if (copied_format)
	        delete[] fmt_str;
            return (retval);
	    }

        retval_tot += retval;

        // Recover format string
        *fmt_end = save;
        if (unit_tmp != NULL)
	    {
            *unit_tmp = '[';
            *unit_str_end = ']';
	    }

        // New format string starts at fmt_end
        fmt_start = fmt_end;

        fmt = strchr(fmt_start, '%');
	while ((fmt != NULL) && (*(fmt + 1) == '%'))  // Treat %% as ascii
	    {
	    // Have to remove one of the %'s and compress the string
	    strcpy((fmt + 1), (fmt + 2));
	    fmt = strchr((fmt + 2), '%');             // Skip over both and look for next %
	    }  
    
        // No more % formats, match what's left
        if ((fmt == NULL) && (fmt_start < Format_end))
            {
            if (!MatchFormatFile(file_no, fmt_start))
                {
                lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Failed to match text after format",
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                }
            }

        // Match any text before next format
        else if (fmt > fmt_start)
            {
            if (has_nonspace_text(fmt, fmt_start))  // See if the extra stuff is whitespace
                {
                *fmt = 0;
                if (!MatchFormatFile(file_no, fmt_start))
                    {
                    lcl_errno = EINVAL;
                    *fmt = '%';
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Failed to match text before format",
                                     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		    if (copied_format)
		        delete[] fmt_str;
                    return (IntS(-1));
                    }
                *fmt = '%';
                }
            fmt_start = fmt;  // Skip either the stuff matched or the whitespace
            }

        unit_str_start = NULL;
        unit_str_end = NULL;
        }
    if (copied_format)
        delete[] fmt_str;
    return (retval_tot);
    }


////////////////////////////////////////////////////////////////////////////////
// Skips the matched data.  It does this by finding the next non-whitespace
//                          then the first whitespace after that.  It presumes
//                          the matched data contains no whitespace
//
//                          Since the sscanf works, this should not fail
////////////////////////////////////////////////////////////////////////////////

void skip_match_data(const char** start)
    {
    if(*start == 0)
        return;

	const char *cur = *start;   // Skip the %
    char  c;
    
    // Move to the first non-whitespace.
    for (c = *cur; isspace(int(c)); c = *++cur)
        ;

    if (c == 0)  // If we hit the end of the string, we are done.
        {
        *start = cur;
        return;
        }

    // Now the next whitespace char or end of string  
    for ( ; (!isspace(int(c)) && (c != 0)); c = *++cur)
        ;

    *start = cur;
    }


IntS Internal_Scan (const StringS& InputString, const StringS& Format, int count, BasicVar **BV_array)
    {
    IntS         retval(0);
    IntS         retval_tot(0);
    SV_TYPE      bv_type;
    SV_CONFIG    bv_config;
    BasicVar     bv, *bv_ptr;
    bool         decimal_fmt = false;
    bool         hexadecimal_fmt = false;    
    bool         ptr_arg = false;
    bool         copied_format = false;
    const char   *fmt_str, *in_str, *tmp;
    const char   *fmt_str_tmp;
    char         *fmt, *fmt_start, *unit_str_start, *unit_str_end, *unit_tmp;
    char         *fmt_end, *Format_end, *match_str;
    char         save;
    UNIT_VAL     unit;
    double       scale;
    char         c;
    
    // Check for the occurance of '%%' in the format string and copy it if we find one because a '%%'
    // will result in modifying the format.
    int pos = Format.Find("%%");
    if (pos > 0)
        { 
	int slen = Format.Length() + 1; 
	fmt_str = new char[slen];
	fmt_str_tmp = Format;
	tmp = (char *)fmt_str_tmp;
	fmt = (char *)fmt_str;
	strncpy(fmt, tmp, slen);
        }
    else 
        {
        fmt_str = Format;
	}

    lcl_errno = 0;
    errno = 0;
    
    in_str = InputString;
    
    fmt_start = (char *)fmt_str;
    Format_end = strchr(fmt_start, 0);
    fmt = strchr(fmt_start, '%');
    while ((fmt != NULL) && (*(fmt + 1) == '%'))  // Treat %% as ascii
        {
	// Have to remove one of the %'s and compress the string
	strcpy((fmt + 1), (fmt + 2));
	fmt = strchr((fmt + 2), '%');             // Skip over both and look for next %
	}  

    // Quick out for no format or data - Just return no matches.
    if ((count == 0) || (fmt == NULL))
        {
        lcl_errno = EINVAL;
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Format", Format));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "No format specifications", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	if (copied_format)
	    delete[] fmt_str;
        return (IntS(-1));
        }

    // Match any text before format
    if (fmt > fmt_start)
        {
        if (has_nonspace_text(fmt, fmt_start))  // See if the extra stuff is whitespace
            {
            *fmt = 0;
            match_str = (char *) strstr (in_str, fmt_start);  // Match_str points to beginning of matched text
            if (match_str == NULL) // Didn't match the text before format
                {
                lcl_errno = EINVAL;
                *fmt = '%';
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Failed to match text before format", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                }
            match_str += strlen (fmt_start); // Now it points to after the matched text
            *fmt = '%';
            in_str = match_str;  // Skip to the next part of the input string
            }
        fmt_start = fmt;     // Skip to the next part of the format
        }

    for (int iloop = 0; iloop < count; iloop++)
        {
        if (fmt == NULL)
            {
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Format", Format));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Incorrect or too short",
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	    if (copied_format)
	        delete[] fmt_str;
            return (IntS(-1));
            }

        // At this point fmt should point to the % in a format spec. fmt_end needs to point to
        // the char after the full format definition.
        IO_SPECIFIER_ERR fmt_error;
	decimal_fmt = hexadecimal_fmt = ptr_arg = FALSE;
        fmt_end = find_format_end (fmt, decimal_fmt, hexadecimal_fmt, ptr_arg, fmt_error);

        if (fmt_end == NULL)  // The format string ended before the format or unsupported specifier
            {
            lcl_errno = EINVAL;
            fmtErrorMsg(Format,fmt_error);
	    if (copied_format)
	        delete[] fmt_str;
            return (IntS(-1));
            }

        fmt_end++;   //Skip the last char of the format
        
        if (decimal_fmt && (*fmt_end == '['))
            {
            unit_str_start = unit_tmp = fmt_end;
            unit_str_start++;  // Incr past the '['
            unit_str_end = strchr(unit_str_start, ']');
            if (unit_str_end == NULL)
                {
                lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Missing closing units bracket", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                }

            *unit_tmp = 0;      // Terminate the format string
            *unit_str_end = 0;  // Terminate the string before ']'
            
            unit = unit_code(unit_str_start);
            scale = unit_scale(unit);
            unit_str_start = (char *)(baseunit_text(unit));

            fmt_end = unit_str_end + 1;  // 1 past the units ']'
            save = *fmt_end;             // So I can unconditionally restore it.
            }
        else
            {
            unit_str_start = unit_tmp = NULL;
            scale = 1.0;
            save = *fmt_end;
            *fmt_end = 0;
            }

        bv_ptr = BV_array[iloop];
        bv = *bv_ptr;
        bv_type = bv.GetType();
        bv_config = bv.GetConfig();

        // Make sure variable type is int
        if ((hexadecimal_fmt) && !((bv_type == SV_INT) || (bv_type == SV_UINT)))
            {
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Hex formats require int arguments", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	    if (copied_format)
	        delete[] fmt_str;
            return (IntS(-1));
            }

        // Make sure variable type is string or bool if a %s format was used
        if ((ptr_arg) && !((bv_type == SV_STRING) || (bv_type == SV_BOOL)))
            {
	    if (copied_format)
		delete[] fmt_str;
            lcl_errno = EINVAL;
            UTL_ErrorValueList  value_list;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "%s formats require string arguments", 
                             UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
            return (IntS(-1));
            }

        // Move to the first non-whitespace
        for (c = *in_str; isspace(int(c)); c = *++in_str);

        switch (bv_type)
            {
            case SV_INT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //IntS
                        retval = (Internal_ScanIntS (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //IntM
                        retval = (Internal_ScanIntM (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //IntS1D
                        retval = (Internal_ScanIntS1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //IntM1D
                        retval = (Internal_ScanIntM1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //IntS2D
                        retval = (Internal_ScanIntS2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //IntM2D
                        retval = (Internal_ScanIntM2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //IntS3D
                        retval = (Internal_ScanIntS3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //IntM3D
                        retval = (Internal_ScanIntM3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //IntSL
                        retval = (Internal_ScanIntSL (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //IntML
                        retval = (Internal_ScanIntML (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal Int config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported integer config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;

            case SV_UINT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //UnsignedS
                        retval = (Internal_ScanUnsignedS (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //UnsignedM
                        retval = (Internal_ScanUnsignedM (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //UnsignedS1D
                        retval = (Internal_ScanUnsignedS1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //UnsignedM1D
                        retval = (Internal_ScanUnsignedM1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //UnsignedS2D
                        retval = (Internal_ScanUnsignedS2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //UnsignedM2D
                        retval = (Internal_ScanUnsignedM2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //UnsignedS3D
                        retval = (Internal_ScanUnsignedS3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //UnsignedM3D
                        retval = (Internal_ScanUnsignedM3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //UnsignedSL
                        retval = (Internal_ScanUnsignedSL (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //UnsignedML
                        retval = (Internal_ScanUnsignedML (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal Unsigned config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported unsigned config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_FLOAT:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //FloatS
                        retval = (Internal_ScanFloatS (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //FloatM
                        retval = (Internal_ScanFloatM (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //FloatS1D
                        retval = (Internal_ScanFloatS1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //FloatM1D
                        retval = (Internal_ScanFloatM1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //FloatS2D
                        retval = (Internal_ScanFloatS2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //FloatM2D
                        retval = (Internal_ScanFloatM2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //FloatS3D
                        retval = (Internal_ScanFloatS3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //FloatM3D
                        retval = (Internal_ScanFloatM3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //FloatSL
                        retval = (Internal_ScanFloatSL (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //FloatML
                        retval = (Internal_ScanFloatML (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal Float config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported float config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_BOOL:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //BoolS
                        retval = (Internal_ScanBoolS (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //BoolM
                        retval = (Internal_ScanBoolM (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //BoolS1D
                        retval = (Internal_ScanBoolS1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //BoolM1D
                        retval = (Internal_ScanBoolM1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //BoolS2D
                        retval = (Internal_ScanBoolS2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //BoolM2D
                        retval = (Internal_ScanBoolM2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //BoolS3D
                        retval = (Internal_ScanBoolS3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //BoolM3D
                        retval = (Internal_ScanBoolM3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    default:
                        // Error - Illegal Bool config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported boolean config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;
            case SV_STRING:
                switch (bv_config)
                    {
                    case SV_SCALAR_S:
                        {
                        //StringS
                        retval = (Internal_ScanStringS (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_SCALAR_M:
                        {
                        //StringM
                        retval = (Internal_ScanStringM (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S1D:
                        {
                        //StringS1D
                        retval = (Internal_ScanStringS1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M1D:
                        {
                        //StringM1D
                        retval = (Internal_ScanStringM1D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_S2D:
                        {
                        //StringS2D
                        retval = (Internal_ScanStringS2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M2D:
                        {
                        //StringM2D
                        retval = (Internal_ScanStringM2D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#ifdef ENABLE_3D
                    case SV_ARRAY_S3D:
                        {
                        //StringS3D
                        retval = (Internal_ScanStringS3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_ARRAY_M3D:
                        {
                        //StringM3D
                        retval = (Internal_ScanStringM3D (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
#endif
                    case SV_LIST_S:
                        {
                        //StringSL
                        retval = (Internal_ScanStringSL (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    case SV_LIST_M:
                        {
                        //StringML
                        retval = (Internal_ScanStringML (in_str, fmt, unit_str_start, scale, bv_ptr));
                        }
                        break;
                    default:
                        // Error - Illegal String config
                        lcl_errno = EINVAL;
                        UTL_ErrorValueList  value_list;
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported string config", 
                                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
			if (copied_format)
			    delete[] fmt_str;
                        return (IntS(-1));
                        break;
                    }
                break;

            default:
                // Error - Illegal type for Scan
                lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported variable type for Scan", 
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                break;
            }
        if (retval == -1)  // Bail out on error.
	    {
	    if (copied_format)
	        delete[] fmt_str;
            return (retval);
	    }

        retval_tot += retval;

        // Recover format string
        *fmt_end = save;
        if (unit_tmp != NULL)
	    {
            *unit_tmp = '[';
            *unit_str_end = ']';
	    }

        // New format string starts at fmt_end
        fmt_start = fmt_end;

        // Move the input string ptr to after the result just matched.
        skip_match_data (&in_str);

        fmt = strchr(fmt_start, '%');
	while ((fmt != NULL) && (*(fmt + 1) == '%'))  // Treat %% as ascii
	    {
	    // Have to remove one of the %'s and compress the string
	    strcpy((fmt + 1), (fmt + 2));
	    fmt = strchr((fmt + 2), '%');             // Skip over both and look for next %
	    }

        // No more % formats, match what's left
        if ((fmt == NULL) && (fmt_start < Format_end))
            {
            match_str = (char *) strstr (in_str, fmt_start);  // Match_str points to beginning of matched text
            if (match_str == NULL) // Didn't match the text before format
                {
                lcl_errno = EINVAL;
                UTL_ErrorValueList  value_list;
                value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Failed to match text after format",
                                 UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		if (copied_format)
		    delete[] fmt_str;
                return (IntS(-1));
                }
            }
        
        // Match any text before next format
        else if (fmt > fmt_start)
            {
            if (has_nonspace_text(fmt, fmt_start))  // See if the extra stuff is whitespace
                {
                *fmt = 0;
                match_str = (char *) strstr (in_str, fmt_start);  // Match_str points to beginning of matched text
                if (match_str == NULL) // Didn't match the text before format
                    {
                    lcl_errno = EINVAL;
                    *fmt = '%';
                    UTL_ErrorValueList  value_list;
                    value_list.push_back (UTL_ErrorValueInfo("Format", Format));
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Failed to match text before format", 
                                     UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
		    if (copied_format)
		        delete[] fmt_str;
                    return (IntS(-1));
                    }
                match_str += strlen (fmt_start); // Now it points to after the matched text
                *fmt = '%';
                in_str = match_str;  // Skip to the next part of the input string
                }
            fmt_start = fmt;     // Skip to the next part of the format
            }

        unit_str_start = NULL;
        unit_str_end = NULL;
        }
    if (copied_format)
        delete[] fmt_str;
    return (retval_tot);
    }


//##############################################################################
//
//      S C A N   (top level)
//
//##############################################################################

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1};
    IntS rval = Internal_Scan (FileDescriptor, Format, 1, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2};
    IntS rval = Internal_Scan (FileDescriptor, Format, 2, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3};
    IntS rval = Internal_Scan (FileDescriptor, Format, 3, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4};
    IntS rval = Internal_Scan (FileDescriptor, Format, 4, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5};
    IntS rval = Internal_Scan (FileDescriptor, Format, 5, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6};
    IntS rval = Internal_Scan (FileDescriptor, Format, 6, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7};
    IntS rval = Internal_Scan (FileDescriptor, Format, 7, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7,
                  BasicVar& Variable8)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8};
    IntS rval = Internal_Scan (FileDescriptor, Format, 8, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7,
                  BasicVar& Variable8, BasicVar& Variable9)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9};
    IntS rval = Internal_Scan (FileDescriptor, Format, 9, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7,
                  BasicVar& Variable8, BasicVar& Variable9, BasicVar& Variable10)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9, &Variable10};
    IntS rval = Internal_Scan (FileDescriptor, Format, 10, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }


////////////////////////////////////////////////////////////////////////////////
//  Scan String
////////////////////////////////////////////////////////////////////////////////

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1};
    IntS rval = Internal_Scan (InputString, Format, 1, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2};
    IntS rval = Internal_Scan (InputString, Format, 2, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3};
    IntS rval = Internal_Scan (InputString, Format, 3, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4};
    IntS rval = Internal_Scan (InputString, Format, 4, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5};
    IntS rval = Internal_Scan (InputString, Format, 5, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6};
    IntS rval = Internal_Scan (InputString, Format, 6, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7};
    IntS rval = Internal_Scan (InputString, Format, 7, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7,
                  BasicVar& Variable8)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8};
    IntS rval = Internal_Scan (InputString, Format, 8, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7,
                  BasicVar& Variable8, BasicVar& Variable9)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9};
    IntS rval = Internal_Scan (InputString, Format, 9, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }

IntS UTL_IO::Scan (const StringS& InputString, const StringS& Format, BasicVar& Variable1, BasicVar& Variable2,
                  BasicVar& Variable3, BasicVar& Variable4, BasicVar& Variable5, BasicVar& Variable6, BasicVar& Variable7,
                  BasicVar& Variable8, BasicVar& Variable9, BasicVar& Variable10)
    {
    UTL_TRACE_BIFS_SSITE();
    lcl_errno = 0;
    BasicVar *BV_array[] = {&Variable1, &Variable2, &Variable3, &Variable4, &Variable5, &Variable6, &Variable7,
                            &Variable8, &Variable9, &Variable10};
    IntS rval = Internal_Scan (InputString, Format, 10, BV_array);
    if (!io_errorno)
        io_errorno = lcl_errno;
    return (rval);
    }


////////////////////////////////////////////////////////////////////////////////
//
//   Class Methods
//
////////////////////////////////////////////////////////////////////////////////

IntS UTL_IO::Open (const StringS& FileName, const StringS& AccessType)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         filevar (0);
    FILE         *file_no;
    const        char *s = "s";
    struct sockaddr server;
    int sock, port=0;
    FILE *socketFP=NULL;
    char hostname[257], string[257];
    
    io_errorno = 0;
    errno = 0;

    // Open regular file
    if (AccessType != s)
    {
        if(stgcore::Encryption::IsProtectedProgram())
        {
            if (AccessType == "r") // use FileStream only if read-only and file is encrypted
            {
                try {
                    if (stgcore::Encryption::IsEncryptedFile((const char*)FileName))
                    {
                        int idx = addFile(stgcore::FileAPI::IFileStream((const char*)FileName, stgcore::Encryption::StreamKey::UserData));
                        FileOpenData& data = getFileData(idx);
                        data.filePtr = GetStreamFilePtr(data.fileIStrm);
                        if (data.filePtr)
                            return idx;
                        FileList.pop_back(); // remove the added if failed
                        return filevar;
                    }
                }
                catch (std::exception&)
                {
                }
            }
            else if (AccessType == "w") 
            {
                try {
                    if (!fs::exists((const char*)FileName) || stgcore::Encryption::IsEncryptedFile((const char*)FileName))
                    {
                        int idx = addFile(stgcore::FileAPI::OFileStream((const char*)FileName, stgcore::Encryption::StreamKey::UserData));
                        FileOpenData& data = getFileData(idx);
                        data.filePtr = GetStreamFilePtr(data.fileOStrm);
                        if (data.filePtr)
                            return idx;
                        FileList.pop_back(); // remove the added if failed
                        return filevar;
                    }
                }
                catch (std::exception&)
                {
                }
            }
            else if (stgcore::Encryption::IsEncryptedFile((const char*)FileName))
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unable to open the encrypted file '"+ FileName +"' with '" + AccessType +"'");
                return filevar;
            }
        }

        file_no = fopen(FileName, AccessType);
        if (file_no == NULL) {
            io_errorno = errno;
            return filevar;
        }
        else
            return addFile(file_no);
        }
    
    // Otherwise its a socket
    
    file_no = fopen(FileName, "r");
    if (file_no == NULL)
        {
        io_errorno = errno;
        fprintf(stdout, "Socket open failed\n");
        return filevar;
        }
    
    fgets(hostname, 256, file_no);
    fgets(string, 256, file_no);
    port=atoi(string);
    fclose(file_no);
    hostname[strlen(hostname)-1]='\0';  // Eliminate newline read in by fgets.

    if ((sock=socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
        io_errorno = errno;
        fprintf(stdout, "Socket open failed\n");
        return filevar;
        }

    char buf_host[1024];
    int rc, err;
    struct hostent hbuf;
    struct hostent *hp;

    rc = gethostbyname_r(hostname, &hbuf, buf_host, 1024, &hp, &err);

    if (0 != rc || NULL == hp)
    {
        perror("UTL_IO::Open : gethostbyname_r");
        return filevar;
    }

    server.sa_family=AF_INET;
    *(u_short *)(&server.sa_data[0])=htons(port);
    memcpy(&(server.sa_data[2]), hp->h_addr_list[0], hp->h_length);

    if (connect(sock, &server, sizeof(server)) < 0)
        {
        io_errorno = errno;
        fprintf(stdout, "Socket open failed\n");
        return filevar;
        }

    socketFP=fdopen(sock, "w+");
    return addFile(socketFP);
    }
    

IntS UTL_IO::Close (const IntS& FileDescriptor)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    int          file_tmp;
    int          status = 0;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    auto& data = getFileData(file_tmp);

    status = fclose(data.filePtr);
    data.filePtr = 0; // clear

    if (status == EOF)
        io_errorno = errno;

    retval = status;
    return retval;
    }

FILE *UTL_IO::GetFilePointer(const IntS& FileDescriptor)
    {
    UTL_TRACE_BIFS_SSITE();
    
    io_errorno = 0;
    errno = 0;

    return getFilePtr(FileDescriptor);
    }


//######################################################################
//###########    Write           #######################################
//######################################################################

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp, val_tmp;
    int          status ;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    val_tmp = Value;
    
    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
    if (status != 1)
        io_errorno = errno;
    else
    retval = status * sizeof(val_tmp);

    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  int   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize();
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(int), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
        retval = status * sizeof(int);
        }
    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  int   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(int), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(int);
        }
    return retval;
    }

#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const IntS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  int   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(int), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(int);
        }
    return retval;
    }
#endif

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          val_tmp;
    int          file_tmp, status, size;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        val_tmp = Value[*si1];
    
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
		    {
            io_errorno = errno;
            return retval;
		    }
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
		        {
            	io_errorno = errno;
                return retval;
		        }
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          val_tmp;
    int          file_tmp, status, size;
    int  iloop, iloop2;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop = 0; iloop < asize; iloop++)
                {
                val_tmp = Value[*si1][iloop2][iloop];
                
                status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                if (status != 1)
					{
                    io_errorno = errno;
					return retval;
					}
                else
                    size += sizeof(val_tmp);
                }
            }
        }
    retval = size;

    return retval;
    }

#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const IntM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          val_tmp;
    int          file_tmp, status, size;
    int          iloop, iloop2, iloop3;
    int          asize = Value.GetSize(1);
    int          asize2 = Value.GetSize(2);
    int          asize3 = Value.GetSize(3);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (iloop2 = 0; iloop2 < asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    val_tmp = Value[*si1][iloop3][iloop2][iloop];
                
                    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                    if (status != 1)
					    {
                    	io_errorno = errno;
                    	return retval;
					    }
                    else
                        size += sizeof(val_tmp);
                    }
                }
            }
        }
    retval = size;

    return retval;
    }
#endif

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntSL& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (iloop = 0; iloop < asize; iloop++)
        {
        val_tmp = Value[iloop];
        
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
			{
            io_errorno = errno;
            return retval;
			}
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const IntML& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize;
    IntM asizeM = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        asize = asizeM[*si1];
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
			    {
            	io_errorno = errno;
            	return retval;
			    }
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }

/*****************************************************************/
/*    UNSIGNED                                                   */
/*****************************************************************/

IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status ;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    val_tmp = Value;
    
    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
    if (status != 1)
        io_errorno = errno;
    else
    retval = status * sizeof(val_tmp);

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  unsigned   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize();
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(unsigned), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
        retval = status * sizeof(unsigned);
        }
    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  unsigned   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(unsigned), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(unsigned);
        }
    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  unsigned   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(unsigned), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(unsigned);
        }
    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        val_tmp = Value[*si1];
    
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
			{
            io_errorno = errno;
            return retval;
			}
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
			    {
                io_errorno = errno;
                return retval;
				}
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    int  iloop, iloop2;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop = 0; iloop < asize; iloop++)
                {
                val_tmp = Value[*si1][iloop2][iloop];
                
                status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                if (status != 1)
				    {
                    io_errorno = errno;
                    return retval;
				    }
                else
                    size += sizeof(val_tmp);
                }
            }
        }
    retval = size;

    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    int          iloop, iloop2, iloop3;
    int          asize = Value.GetSize(1);
    int          asize2 = Value.GetSize(2);
    int          asize3 = Value.GetSize(3);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (iloop2 = 0; iloop2 < asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    val_tmp = Value[*si1][iloop3][iloop2][iloop];
                
                    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                    if (status != 1)
				        {
                        io_errorno = errno;
                        return retval;
				        }
                    else
                        size += sizeof(val_tmp);
                    }
                }
            }
        }
    retval = size;

    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedSL& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (iloop = 0; iloop < asize; iloop++)
        {
        val_tmp = Value[iloop];
        
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
		    {
            io_errorno = errno;
            return retval;
		    }
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const UnsignedML& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    unsigned     val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize;
    IntM asizeM = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        asize = asizeM[*si1];
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
		        {
                io_errorno = errno;
                return retval;
		        }
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }

/*****************************************************************/
/*    Float                                                      */
/*****************************************************************/

IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double          val_tmp;
    int          file_tmp, status ;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    val_tmp = Value;
    
    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
    if (status != 1)
        io_errorno = errno;
    else
    retval = status * sizeof(val_tmp);

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  double   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize();
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(double), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
        retval = status * sizeof(double);
        }
    return retval;
    }

IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  double   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(double), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(double);
        }
    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  double   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(double), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(double);
        }
    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double          val_tmp;
    int          file_tmp, status, size;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        val_tmp = Value[*si1];
    
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
		    {
            io_errorno = errno;
            return retval;
		    }
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
		        {
                io_errorno = errno;
                return retval;
		        }
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double          val_tmp;
    int          file_tmp, status, size;
    int  iloop, iloop2;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop = 0; iloop < asize; iloop++)
                {
                val_tmp = Value[*si1][iloop2][iloop];
                
                status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                if (status != 1)
				    {
                    io_errorno = errno;
                    return retval;
				    }
                else
                    size += sizeof(val_tmp);
                }
            }
        }
    retval = size;

    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double          val_tmp;
    int          file_tmp, status, size;
    int          iloop, iloop2, iloop3;
    int          asize = Value.GetSize(1);
    int          asize2 = Value.GetSize(2);
    int          asize3 = Value.GetSize(3);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (iloop2 = 0; iloop2 < asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    val_tmp = Value[*si1][iloop3][iloop2][iloop];
                
                    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                    if (status != 1)
				        {
                        io_errorno = errno;
                        return retval;
				        }
                    else
                        size += sizeof(val_tmp);
                    }
                }
            }
        }
    retval = size;

    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatSL& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (iloop = 0; iloop < asize; iloop++)
        {
        val_tmp = Value[iloop];
        
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
		    {
            io_errorno = errno;
            return retval;
		    }
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const FloatML& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    double     val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize;
    IntM asizeM = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        asize = asizeM[*si1];
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
		        {
                io_errorno = errno;
                return retval;
		        }
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }


/*****************************************************************/
/*    String                                                     */
/*****************************************************************/

IntS UTL_IO::Write (const IntS& FileDescriptor, const StringS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, llen;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    val_tmp = Value;
    llen = Value.Length();

    status = fwrite(&llen, sizeof(llen), 1,  file_no);
    if (status != 1)
        {
        io_errorno = errno;
        return retval;
        }
    
    status = fwrite((void *)val_tmp, llen, 1,  file_no);
    if (status != 1 && llen != 0)
        {
        io_errorno = errno;
        return retval;
        }

    retval = llen + sizeof(llen);

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    IntS1D       len;
    FILE         *file_no;
    int          file_tmp;
    const char *       val_tmp;
    int          status, count, llen, size;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    count = Value.GetSize();
    len = Value.Length();
    
    for (int iloop = 0; iloop <count; iloop++)
        {
        val_tmp = Value[iloop];
        llen = len[iloop];
    
        status = fwrite(&llen, sizeof(llen), 1,  file_no);
        if (status != 1)
            {
            io_errorno = errno;
            return retval;
            }
        
        status = fwrite((void *)val_tmp, llen, 1,  file_no);
        if (status != 1 && llen != 0)
            {
            io_errorno = errno;
            return retval;
            }
        
        size += llen + sizeof(llen);
        }
    retval = size;
    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    IntS2D       len;
    FILE         *file_no;
    int          file_tmp, iloop, iloop2;
    int          status, count, count2, llen, size;
    const char *       val_tmp;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    len = Value.Length();
    
    for (iloop2 = 0; iloop2 < count2; iloop2++)
        {
        for (iloop = 0; iloop < count; iloop++)
            {
            val_tmp = Value[iloop2][iloop];
            llen = len[iloop2][iloop];
            
            status = fwrite(&llen, sizeof(llen), 1,  file_no);
            if (status != 1)
                {
                io_errorno = errno;
                return retval;
                }
            
            status = fwrite((void *)val_tmp, llen, 1,  file_no);
            if (status != 1 && llen != 0)
                {
                io_errorno = errno;
                return retval;
                }
            
            size += llen + sizeof(llen);
            }
        }
    retval = size;
    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const StringS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    IntS3D       len;
    FILE         *file_no;
    int          file_tmp;
    int          status, count, count2, count3, llen, size;
    const char *       val_tmp;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    count3 = Value.GetSize(3);
    len = Value.Length();
    
    for (int iloop3 = 0; iloop3 < count3; iloop3++)
        {
        for (int iloop2 = 0; iloop2 < count2; iloop2++)
            {
            for (int iloop = 0; iloop < count; iloop++)
                {
                val_tmp = Value[iloop3][iloop2][iloop];
                llen = len[iloop3][iloop2][iloop];
                
                status = fwrite(&llen, sizeof(llen), 1,  file_no);
                if (status != 1)
                    {
                    io_errorno = errno;
                    return retval;
                    }
                
                status = fwrite((void *)val_tmp, llen, 1,  file_no);
                if (status != 1 && llen != 0)
                    {
                    io_errorno = errno;
                    return retval;
                    }
                
                size += llen + sizeof(llen);
                }
            }
        }
    retval = size;
    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    IntM         len;
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, size, llen;
    
    io_errorno = 0;
    errno = 0;
    size = 0;
    len = Value.Length();
    
    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        val_tmp = Value[*si1];
        
        llen = len[*si1];
        
        status = fwrite(&llen, sizeof(llen), 1,  file_no);
        if (status != 1)
            {
            io_errorno = errno;
            return retval;
            }
        
        status = fwrite((void *)val_tmp, llen, 1,  file_no);
        if (status != 1 && llen != 0)
            {
            io_errorno = errno;
            return retval;
            }
        
        size += llen + sizeof(llen);
        }
    retval = size;
    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    IntM1D       len;
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, size, count, llen;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    count = Value.GetSize();
    len = Value.Length();
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop = 0; iloop < count; iloop++)
            {
            val_tmp = Value[*si1][iloop];
            llen = len[*si1][iloop];
    
            status = fwrite(&llen, sizeof(llen), 1,  file_no);
            if (status != 1)
                {
                io_errorno = errno;
                return retval;
                }
            
            status = fwrite((void *)val_tmp, llen, 1,  file_no);
            if (status != 1 && llen != 0)
                {
                io_errorno = errno;
                return retval;
                }
            
            size += llen + sizeof(llen);
            }
        }
    retval = size;
    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    IntM2D       len;
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, size, count, count2, llen;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    len = Value.Length();
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (int iloop2 = 0; iloop2 < count2; iloop2++)
            {
            for (int iloop = 0; iloop < count; iloop++)
                {
                val_tmp = Value[*si1][iloop2][iloop];
                llen = len[*si1][iloop2][iloop];
                
                status = fwrite(&llen, sizeof(llen), 1,  file_no);
                if (status != 1)
                    {
                    io_errorno = errno;
                    return retval;
                    }
                
                status = fwrite((void *)val_tmp, llen, 1,  file_no);
                if (status != 1 && llen != 0)
                    {
                    io_errorno = errno;
                    return retval;
                    }
                
                size += llen + sizeof(llen);
                }
            }
        }
    retval = size;
    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const StringM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    IntM3D       len;
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, size, count, count2, count3, llen;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    count3 = Value.GetSize(3);
    len = Value.Length();

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop = 3; iloop3 < count3; iloop3++)
            {
            for (iloop2 = 0; iloop2 < count2; iloop2++)
                {
                for (iloop = 0; iloop < count; iloop++)
                    {
                    val_tmp = Value[*si1][iloop3][iloop2][iloop];
                    llen = len[*si1][iloop3][iloop2][iloop];
                    
                    status = fwrite(&llen, sizeof(llen), 1,  file_no);
                    if (status != 1)
                        {
                        io_errorno = errno;
                        return retval;
                        }
                    
                    status = fwrite((void *)val_tmp, llen, 1,  file_no);
                    if (status != 1 && llen != 0)
                        {
                        io_errorno = errno;
                        return retval;
                        }
            
                    size += llen + sizeof(llen);
                    }
                }
            }
        }
    retval = size;
    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringSL& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, size, count, llen;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    count = Value.GetSize();

    for (int iloop = 0; iloop <count; iloop++)
        {
        val_tmp = Value[iloop];
        llen = Value[iloop].Length();
    
        status = fwrite(&llen, sizeof(llen), 1,  file_no);
        if (status != 1)
            {
            io_errorno = errno;
            return retval;
            }
        
        status = fwrite((void *)val_tmp, llen, 1,  file_no);
        if (status != 1 && llen != 0)
            {
            io_errorno = errno;
            return retval;
            }
        
        size += llen + sizeof(llen);
        }
    retval = size;
    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const StringML& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    IntM        len;
    FILE         *file_no;
    const char *       val_tmp;
    int          file_tmp, status, size, count, llen;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        count = Value[*si1].GetSize();
        for (int iloop = 0; iloop <count; iloop++)
            {
            val_tmp = Value[*si1][iloop];
            llen = Value[*si1][iloop].Length();
            
            status = fwrite(&llen, sizeof(llen), 1,  file_no);
            if (status != 1)
                {
                io_errorno = errno;
                return retval;
                }
            
            status = fwrite((void *)val_tmp, llen, 1,  file_no);
            if (status != 1 && llen != 0)
                {
                io_errorno = errno;
                return retval;
                }
            
            size += llen + sizeof(llen);
            }
        }
    retval = size;
    return retval;
    }


/*****************************************************************/
/*    Bool                                                       */
/*****************************************************************/

IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolS& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    bool          val_tmp;
    int          file_tmp, status ;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    val_tmp = Value;
    
    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
    if (status != 1)
        io_errorno = errno;
    else
    retval = status * sizeof(val_tmp);

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolS1D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  bool   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize();
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(bool), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
        retval = status * sizeof(bool);
        }
    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolS2D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  bool   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(bool), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(bool);
        }
    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolS3D& Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    FILE         *file_no;
    int          file_tmp;
    int          status, count;
    const  bool   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fwrite((void *)val_from, sizeof(bool), count,  file_no);
        if (status != count)
            io_errorno = errno;
        else
            retval = status * sizeof(bool);
        }
    return retval;
    }
#endif


IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolM& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    bool          val_tmp;
    int          file_tmp, status, size;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        val_tmp = Value[*si1];
    
        status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
            {
            io_errorno = errno;
            return retval;
            }
        else
            size += sizeof(val_tmp);
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolM1D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    bool          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop = 0; iloop < asize; iloop++)
            {
            val_tmp = Value[*si1][iloop];
    
            status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
		        {
                io_errorno = errno;
                return retval;
		        }
            else
                size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }


IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolM2D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    bool          val_tmp;
    int          file_tmp, status, size;
    int  iloop, iloop2;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop = 0; iloop < asize; iloop++)
                {
                val_tmp = Value[*si1][iloop2][iloop];
                
                status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1, file_no);
                if (status != 1)
			        {
                    io_errorno = errno;
                    return retval;
			        }
                else
                    size += sizeof(val_tmp);
                }
            }
        }
    retval = size;

    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Write (const IntS& FileDescriptor, const BoolM3D& Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(-1);
    FILE         *file_no;
    bool          val_tmp;
    int          file_tmp, status, size;
    int          iloop, iloop2, iloop3;
    int          asize = Value.GetSize(1);
    int          asize2 = Value.GetSize(2);
    int          asize3 = Value.GetSize(3);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (iloop2 = 0; iloop2 < asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    val_tmp = Value[*si1][iloop3][iloop2][iloop];
                
                    status = fwrite((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
                    if (status != 1)
				        {
                        io_errorno = errno;
                        return retval;
				        }
                    else
                        size += sizeof(val_tmp);
                    }
                }
            }
        }
    retval = size;

    return retval;
    }
#endif


//######################################################################
//###########    Read            #######################################
//######################################################################

static int bigendianint32(int *fourbytes)
{
    unsigned int buf;
    memcpy((void*)&buf, (void*)fourbytes, sizeof(int));
    unsigned int rev_buf = ((((unsigned int)(buf) & 0xff000000) >> 24) | // ntohl(buf)
                            (((unsigned int)(buf) & 0x00ff0000) >> 8)  |
                            (((unsigned int)(buf) & 0x0000ff00) << 8)  |
                            (((unsigned int)(buf) & 0x000000ff) << 24));

	int ret_val;
	memcpy((void*)&ret_val, (void*)&rev_buf, sizeof(int));
	return ret_val;
}

static short bigendianint16(short *twobytes)
{
	unsigned short buf;
	memcpy((void*)&buf, (void*)twobytes, sizeof(short));
    unsigned short rev_buf =  (((unsigned short)(buf) & 0xff00) >> 8)  | // ntohs(buf)
                              (((unsigned short)(buf) & 0x00ff) << 8)  ;

	short ret_val;
	memcpy((void*)&ret_val, (void*)&rev_buf, sizeof(short));
	return ret_val;
}

static int ReadInt(const IntS& FileDescriptor, int *arr, int count, ConvertFromS Convert)
{
    int     file_tmp;
	int 	status = 0;
    int 	retval = -1;

    int var_size = sizeof(int);
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    if (Convert == BIG_ENDIAN_INT16)
    {	
    	short val_tmp;
    	int i = 0;
    	for (; i < count; i++)
        {
    		status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        
    		if (status != 1)
    		{	
    			break;
    		}	
    		else
    		{
    			*arr = (int)bigendianint16(&val_tmp);
    			arr++;
    		}
        }
        var_size = sizeof(short);
    	status = i;
    }	
    else if (Convert == BIG_ENDIAN_INT32)
    {	
    	int	val_tmp;
    	int i = 0;
    	for (; i < count; i++)
        {
    		status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        
    		if (status != 1)
    		{	
    			break;
    		}	
    		else
    		{
    			*arr = bigendianint32(&val_tmp);
    			arr++;
    		}
        }
    	status = i;
    }	
    else
    {	
    	status = fread((char *)arr, sizeof(int), count, file);
    }	
    if (status > 0 && !ferror(file))
    	retval = status * var_size;
    else
        io_errorno = errno;
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, IntSRef Value, ConvertFromS Convert)
{
	IntS1D Value1D(1);
    IntS retval = Read(FileDescriptor, Value1D, Convert);
    Value = Value1D[0];
    return retval;
}


IntS UTL_IO::Read(const IntS& FileDescriptor, IntS1DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    int          count;
    int    	     *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize();
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadInt(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, IntS2DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    int          count;
    int   		*val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize(1) * Value.GetSize(2);
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadInt(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}


#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, IntS3DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS     retval(0);
    int      count;
    int     *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadInt(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}
#endif


static void readint_m(UTL_MT_StackS &stack)
{
	const IntS FileDescriptor = stack.PopConstIntS();
	int *val_from, *val_to;
	stack.PopInt(val_from, val_to);
	IntS Convert = stack.PopIntS();
	IntS& Retval = stack.PopIntS();
	// Call the actual algorithm to do the real work.
   	Retval = ReadInt(FileDescriptor, val_from, val_to - val_from, (UTL::ConvertFromS)Convert);
}

IntS UTL_IO::Read(const IntS& FileDescriptor, IntMRef Value, ConvertFromS Convert)
{
	IntM1D Value1D(1);
    IntS retval = Read(FileDescriptor, Value1D, Convert);
    Value = Value1D[0];
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, IntM1DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);

   	UTL_MT_Execute (readint_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, IntM2DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);
   	
   	UTL_MT_Execute (readint_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (RetvalM[*si1] != -1)
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}

#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, IntM3DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);
   	
   	UTL_MT_Execute (readint_m, stack);
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (RetvalM[*si1] != -1)
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}
#endif

IntS UTL_IO::Read(const IntS& FileDescriptor, IntSLRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (iloop = 0; iloop < asize; iloop++)
        {
        status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        if (status != 1)
			{
            io_errorno = errno;
			retval = -1;
		    return retval;
			}
        else
            {
            Value[iloop] = val_tmp;
            size += sizeof(val_tmp); 
            }
       }
    retval = size;

    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, IntMLRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    FILE         *file_no;
    int          file_tmp, val_tmp;
    int          status, size;
    int  iloop;
    int asize;
    IntM asizeM = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        asize = asizeM[*si1];
        for (iloop = 0; iloop < asize; iloop++)
            {
            status = fread((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
                {
                io_errorno = errno;
				retval = -1;
			    return retval;
                }
            else
                {
                Value[*si1][iloop] = val_tmp;
                size += sizeof(val_tmp);
                }

            }
        }
    retval = size;

    return retval;
    }

/*****************************************************************/
/*    UNSIGNED                                                   */
/*****************************************************************/

static unsigned int bigendian_uint32(unsigned int fourbytes)
{
    unsigned int ret_val = (((fourbytes & 0xff000000) >> 24) | 
                            ((fourbytes & 0x00ff0000) >> 8)  |
                            ((fourbytes & 0x0000ff00) << 8)  |
                            ((fourbytes & 0x000000ff) << 24));
	return ret_val;
}

static unsigned short bigendian_uint16(unsigned short twobytes)
{
    unsigned short ret_val =  ((twobytes & 0xff00) >> 8)  | 
                              ((twobytes & 0x00ff) << 8)  ;
	return ret_val;
}

static int ReadUnsigned(const IntS& FileDescriptor, unsigned int *arr, int count, ConvertFromS Convert)
{
    int     file_tmp;
	int 	status = 0;
    int 	retval = -1;

    unsigned int var_size = sizeof(unsigned int);
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    if (Convert == BIG_ENDIAN_UNS16)
    {	
    	unsigned short val_tmp;
    	int i = 0;
    	for (; i < count; i++)
        {
    		status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        
    		if (status != 1)
    		{	
    			break;
    		}	
    		else
    		{
    			*arr = (unsigned int)bigendian_uint16(val_tmp);
    			arr++;
    		}
        }
        var_size = sizeof(unsigned short);
    	status = i;
    }	
    else if (Convert == BIG_ENDIAN_UNS32)
    {	
    	unsigned int val_tmp;
    	int i = 0;
    	for (; i < count; i++)
        {
    		status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        
    		if (status != 1)
    		{	
    			break;
    		}	
    		else
    		{
    			*arr = bigendian_uint32(val_tmp);
    			arr++;
    		}
        }
    	status = i;
    }	
    else
    {	
    	status = fread((char *)arr, sizeof(unsigned int), count, file);
    }	
    if (status > 0 && !ferror(file))
    	retval = status * var_size;
    else
        io_errorno = errno;
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedSRef Value, ConvertFromS Convert)
{
	UnsignedS1D Value1D(1);
    IntS retval = Read(FileDescriptor, Value1D, Convert);
    Value = Value1D[0];
    return retval;
}


IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedS1DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    int          count;
    unsigned int      *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize();
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadUnsigned(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedS2DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    int          count;
    unsigned int *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize(1) * Value.GetSize(2);
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadUnsigned(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}


#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedS3DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS     retval(-1);
    int      count;
    unsigned int *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadUnsigned(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}
#endif


static void read_uint_m(UTL_MT_StackS &stack)
{
	const IntS FileDescriptor = stack.PopConstIntS();
	unsigned int *val_from, *val_to;
	stack.PopUnsigned(val_from, val_to);
	IntS Convert = stack.PopIntS();
	IntS& Retval = stack.PopIntS();
	// Call the actual algorithm to do the real work.
   	Retval = ReadUnsigned(FileDescriptor, val_from, val_to - val_from, (UTL::ConvertFromS)Convert);
}

IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedMRef Value, ConvertFromS Convert)
{
	UnsignedM1D Value1D(1);
    IntS retval = Read(FileDescriptor,Value1D,Convert);
    Value = Value1D[0];
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedM1DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);

   	UTL_MT_Execute (read_uint_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedM2DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);
   	
   	UTL_MT_Execute (read_uint_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}

#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedM3DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);
   	
   	UTL_MT_Execute (read_uint_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}
#endif


IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedSLRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (iloop = 0; iloop < asize; iloop++)
        {
        status = fread((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
        if (status != 1)
		    {
            io_errorno = errno;
			retval = -1;
		    return retval;
		    }
        else
            {
            Value[iloop] = val_tmp;
            size += sizeof(val_tmp); 
            }
       }
    retval = size;

    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, UnsignedMLRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    FILE         *file_no;
    unsigned          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize;
    IntM asizeM = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        asize = asizeM[*si1];
        for (iloop = 0; iloop < asize; iloop++)
            {
            status = fread((void *)&val_tmp, sizeof(val_tmp), 1,  file_no);
            if (status != 1)
		        {
                io_errorno = errno;
                retval = -1;
                return retval;
		        }
            else
                {
                Value[*si1][iloop] = val_tmp;
                size += sizeof(val_tmp);
                }

            }
        }
    retval = size;

    return retval;
    }

/*****************************************************************/
/*    Float                                                      */
/*****************************************************************/

static double bigendiandouble(double *eightbytes)
{
	static unsigned long long  mask1 = ((unsigned long long)0xff000000)<<32; // 0xff00000000000000
	static unsigned long long  mask2 = ((unsigned long long)0x00ff0000)<<32; // 0x00ff000000000000
	static unsigned long long  mask3 = ((unsigned long long)0x0000ff00)<<32; // 0x0000ff0000000000
	static unsigned long long  mask4 = ((unsigned long long)0x000000ff)<<32; // 0x000000ff00000000

	unsigned long long buf;
	memcpy((void*)&buf, (void*)eightbytes, sizeof(double));
	unsigned long long rev_buf = ((((unsigned long long)(buf) & mask1) >> 56) |
                         (((unsigned long long)(buf) & mask2) >> 40) |
                         (((unsigned long long)(buf) & mask3) >> 24) |
                         (((unsigned long long)(buf) & mask4) >> 8)  |
                         (((unsigned long long)(buf) & 0x00000000ff000000) << 8)  |
                         (((unsigned long long)(buf) & 0x0000000000ff0000) << 24) |
                         (((unsigned long long)(buf) & 0x000000000000ff00) << 40) |
                         (((unsigned long long)(buf) & 0x00000000000000ff) << 56));
	double ret_val;
	memcpy((void*)&ret_val, (void*)&rev_buf, sizeof(double));
	return ret_val;
}

static float bigendianfloat(float *fourbytes)
{
	unsigned int buf;
	memcpy((void*)&buf, (void*)fourbytes, sizeof(float));
	unsigned int rev_buf = ((((unsigned int)(buf) & 0xff000000) >> 24) |
                            (((unsigned int)(buf) & 0x00ff0000) >> 8)  |
                            (((unsigned int)(buf) & 0x0000ff00) << 8)  |
                            (((unsigned int)(buf) & 0x000000ff) << 24));
	float ret_val;
	memcpy((void*)&ret_val, (void*)&rev_buf, sizeof(float));
	return ret_val;
}

static int ReadFloat(const IntS& FileDescriptor,double *arr,int count,ConvertFromS Convert)
{
    int     file_tmp;
	int 	status = 0;
    int 	retval = -1;

    int var_size = sizeof(double);
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    if (Convert == BIG_ENDIAN_FLOAT)
    {	
    	float 	val_tmp;
    	int i = 0;
    	for (; i < count; i++)
        {
    		status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        
    		if (status != 1)
    		{	
    			break;
    		}	
    		else
    		{
    			*arr = (double)bigendianfloat(&val_tmp);
    			arr++;
    		}
        }
        var_size = sizeof(float);
    	status = i;
    }	
    else if (Convert == BIG_ENDIAN_DOUBLE)
    {	
    	double 	val_tmp;
    	int i = 0;
    	for (; i < count; i++)
        {
    		status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        
    		if (status != 1)
    		{	
    			break;
    		}	
    		else
    		{
    			*arr = bigendiandouble(&val_tmp);
    			arr++;
    		}
        }
    	status = i;
    }	
    else
    {	
    	status = fread((char *)arr, sizeof(double), count, file);
    }	
    if (status > 0 && !ferror(file))
    	retval = status * var_size;
    else
        io_errorno = errno;
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, FloatSRef Value, ConvertFromS Convert)
{
    FloatS1D Value1D(1);
    IntS retval = Read(FileDescriptor, Value1D, Convert);
    Value = Value1D[0];
    return retval;
}


IntS UTL_IO::Read(const IntS& FileDescriptor, FloatS1DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    int          count;
    double  	 *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize();
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadFloat(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, FloatS2DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    int          count;
    double   	*val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize(1) * Value.GetSize(2);
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadFloat(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}


#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, FloatS3DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_SSITE();
    IntS     retval(0);
    int      count;
    double   *val_from, *val_to;

    io_errorno = 0;
    errno = 0;

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
    {
    	retval = ReadFloat(FileDescriptor, val_from, count, Convert);
    }
    return retval;
}
#endif

static void readfloat_m(UTL_MT_StackS &stack)
{
	const IntS FileDescriptor = stack.PopConstIntS();
	double *val_from, *val_to;
	stack.PopFloat(val_from, val_to);
	IntS Convert = stack.PopIntS();
	IntS& Retval = stack.PopIntS();
	// Call the actual algorithm to do the real work.
   	Retval = ReadFloat(FileDescriptor, val_from, val_to - val_from, (UTL::ConvertFromS)Convert);
}

IntS UTL_IO::Read(const IntS& FileDescriptor, FloatMRef Value, ConvertFromS Convert)
{
    FloatM1D Value1D(1);
    IntS retval = Read(FileDescriptor, Value1D, Convert);
    Value = Value1D[0];
    return retval;
}

IntS UTL_IO::Read(const IntS& FileDescriptor, FloatM1DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);

   	UTL_MT_Execute (readfloat_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}
    

IntS UTL_IO::Read(const IntS& FileDescriptor, FloatM2DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);
   	
   	UTL_MT_Execute (readfloat_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}

#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, FloatM3DRef Value, ConvertFromS Convert)
{
    UTL_TRACE_BIFS_MSITE();
    IntM   RetvalM;
    IntS   retval(0);

    io_errorno = 0;
    errno = 0;

   	UTL_MT_Stack stack;
   	stack.Push (FileDescriptor);
   	stack.Push (Value);
   	IntS ConvertS((int)Convert);
   	stack.Push (ConvertS);
   	stack.Push (RetvalM);
   	
   	UTL_MT_Execute (readfloat_m, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if(RetvalM[*si1] != -1)			 
			retval += RetvalM[*si1];
		else
		{	
			retval = -1;
			break;
		}	
	}			
   	return retval;
}
#endif


IntS UTL_IO::Read(const IntS& FileDescriptor, FloatSLRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    double          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (iloop = 0; iloop < asize; iloop++)
        {
        status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        if (status != 1)
            {
            io_errorno = errno;
			retval = -1;
            return retval;
            }
        else
            {
            Value[iloop] = val_tmp;
            size += sizeof(val_tmp); 
            }
       }
    retval = size;

    return retval;
    }


IntS UTL_IO::Read(const IntS& FileDescriptor, FloatMLRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    double          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize;
    IntM asizeM = Value.GetSize();
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        asize = asizeM[*si1];
        for (iloop = 0; iloop < asize; iloop++)
            {
            status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
            if (status != 1)
                {
                io_errorno = errno;
    			retval = -1;
                return retval;
                }
            else
                {
                Value[*si1][iloop] = val_tmp;
                size += sizeof(val_tmp);
                }

            }
        }
    retval = size;

    return retval;
    }


/*****************************************************************/
/*    String                                                     */
/*****************************************************************/

// Read StringS from file
//   if successful, return true and retval=the number of bytes read
//   in case of failure return false and retval=-1
//--------------------------------------------------------------------
static bool ReadStringFromFile(FILE* file, IntS &retval, StringS &Value)
    {
    char  val_tmp[TEMP_STR_SIZE];
    int   status, size;

    status = fread((char *)&size, sizeof(size), 1, file);
    if (status != 1)
        {
        io_errorno = errno;
		retval = -1;
        return false;
        }

    if (size < 0)
        {
		retval = -1;
        return false;
        }

    if (size > TEMP_STR_SIZE - 1)
        {
        int  tmp, ncycle = 0;
	    retval += sizeof(size);

	    while (size > 0)
    	    {
    	    if (size > TEMP_STR_SIZE - 1)
				{
				tmp = TEMP_STR_SIZE - 1;
				size -= tmp;
				}
			else
				{
				tmp = size;
				size = 0;
				}
			status = fread((char *)&val_tmp, tmp, 1, file);
			if (status != 1)
				{
				io_errorno = errno;
    			retval = -1;
				return false;
				}
			val_tmp[tmp] = 0;
			if (ncycle++ > 0)
				Value += val_tmp;
			else
				Value = val_tmp;
			retval += tmp;
			}
        }
    else
        {
	    status = fread((char *)&val_tmp, size, 1, file);
	    if (status != 1 && size != 0)
	        {
	        io_errorno = errno;
			retval = -1;
	        return false;
	        }
	    val_tmp[size] = 0;
	    Value = val_tmp;

	    retval += size + sizeof(size);
        }
    return true;
    }


IntS UTL_IO::Read(const IntS& FileDescriptor, StringSRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);

    ReadStringFromFile(file, retval, Value);
    return retval;
    }


IntS UTL_IO::Read(const IntS& FileDescriptor, StringS1DRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp, count;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize();
    
    for (int iloop = 0; iloop <count; iloop++)
        {
        if (!ReadStringFromFile(file, retval, Value[iloop]))
            break;
        }
    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, StringS2DRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp, count, count2;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    
    for (int iloop2 = 0; iloop2 < count2; iloop2++)
        for (int iloop = 0; iloop < count; iloop++)
            if (!ReadStringFromFile(file, retval, Value[iloop2][iloop]))
                return retval;

    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, StringS3DRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp, count, count2, count3;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    count3 = Value.GetSize(3);
    
    for (int iloop3 = 0; iloop3 < count3; iloop3++)
        for (int iloop2 = 0; iloop2 < count2; iloop2++)
            for (int iloop = 0; iloop < count; iloop++)
                if (!ReadStringFromFile(file, retval, Value[iloop3][iloop2][iloop]))
                    return retval;

    return retval;
    }
#endif


IntS UTL_IO::Read(const IntS& FileDescriptor, StringMRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    StringS      ValueS;
    int          file_tmp;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        if (!ReadStringFromFile(file, retval, ValueS))
            break;
        else
        	Value[*si1] = ValueS;
        }
    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, StringM1DRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    int          file_tmp, count;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize();
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < count; iloop++)
            if (!ReadStringFromFile(file, retval, Value[*si1][iloop]))
                return retval;

    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, StringM2DRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    int          file_tmp, count, count2;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop2 = 0; iloop2 < count2; iloop2++)
            for (int iloop = 0; iloop < count; iloop++)
                if (!ReadStringFromFile(file, retval, Value[*si1][iloop2][iloop]))
                    return retval;

    return retval;
    }


#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, StringM3DRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    int          file_tmp, count, count2, count3;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize(1);
    count2 = Value.GetSize(2);
    count3 = Value.GetSize(3);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < count3; iloop3++)
            for (iloop2 = 0; iloop2 < count2; iloop2++)
                for (iloop = 0; iloop < count; iloop++)
                    if (!ReadStringFromFile(file, retval, Value[*si1][iloop3][iloop2][iloop]))
                        return retval;

    return retval;
    }
#endif

IntS UTL_IO::Read(const IntS& FileDescriptor, StringSLRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp, count;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    count = Value.GetSize();

    for (int iloop = 0; iloop <count; iloop++)
	    {
        if (!ReadStringFromFile(file, retval, Value[iloop]))
            break;
        }
    return retval;
    }


IntS UTL_IO::Read(const IntS& FileDescriptor, StringMLRef Value)
     {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    int          file_tmp, count;
    
    io_errorno = 0;
    errno = 0;
    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        count = Value[*si1].GetSize();
        for (int iloop = 0; iloop <count; iloop++)
            if (!ReadStringFromFile(file, retval, Value[*si1][iloop]))
                return retval;
        }
    return retval;
    }

/*****************************************************************/
/*    Bool                                                       */
/*****************************************************************/

IntS UTL_IO::Read(const IntS& FileDescriptor, BoolSRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(-1);
    bool     val_tmp;
    int          file_tmp, status;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    
    status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
    if (status != 1)
        io_errorno = errno;
    else
        {
        Value = val_tmp;
        retval = sizeof(val_tmp);
        }
    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, BoolS1DRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          status, count, file_tmp;
    const  bool   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);

    count = Value.GetSize();
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
      {
        status = fread((char *)val_from, sizeof(bool), count, file);
        if (status != count)
            {
            io_errorno = errno;
            retval = -1;
      }
        else
            retval = count * sizeof(bool);
        }
    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, BoolS2DRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp;
    int          status, count;
    const  bool   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fread((char *)val_from, sizeof(bool), count, file);
        if (status != count)
            {
            io_errorno = errno;
            retval = -1;
            }
        else
            retval = count * sizeof(bool);
        }
    return retval;
    }

#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, BoolS3DRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    int          file_tmp;
    int          status, count;
    const  bool   *val_from, *val_to;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);

    count = Value.GetSize(1) * Value.GetSize(2) * Value.GetSize(3);
    
    if (UTL_SV_Helpers::GetPointers(Value, val_from, val_to))
        {
        status = fread((char *)val_from, sizeof(bool), count, file);
        if (status != count)
            {
            io_errorno = errno;
            retval = -1;
            }
        else
            retval = count * sizeof(bool);
        }
    return retval;
    }
#endif

IntS UTL_IO::Read(const IntS& FileDescriptor, BoolMRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    bool          val_tmp;
    int          file_tmp, status, size;
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
        if (status != 1)
            {
            io_errorno = errno;
            retval = -1;
            return retval;
            }
        else
            {
            Value[*si1] = val_tmp;
            size += sizeof(val_tmp);
            }
        }
    retval = size;

    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, BoolM1DRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    bool          val_tmp;
    int          file_tmp, status, size;
    int  iloop;
    int asize = Value.GetSize();
    int tmp = asize * sizeof(val_tmp);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop = 0; iloop < asize; iloop++)
            {
            status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
            if (status != 1)
                {
                io_errorno = errno;
                retval = -1;
                return retval;
                }
            else
                {
                Value[*si1][iloop] = val_tmp;
                }
            }
        size += tmp;
        }
    retval = size;

    return retval;
    }

IntS UTL_IO::Read(const IntS& FileDescriptor, BoolM2DRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    bool          val_tmp;
    int          file_tmp, status, size;
    int  iloop, iloop2;
    int asize = Value.GetSize(1);
    int asize2 = Value.GetSize(2);
    int tmp = asize * asize2 * sizeof(val_tmp);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            {
            for (iloop = 0; iloop < asize; iloop++)
                {
                status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
                if (status != 1)
                    {
                    io_errorno = errno;
                    retval = -1;
                    return retval;
                    }
                else
                    {
                    Value[*si1][iloop2][iloop] = val_tmp;
                    }
                }
            }
        size += tmp;
        }
    retval = size;

    return retval;
    }

#ifdef ENABLE_3D
IntS UTL_IO::Read(const IntS& FileDescriptor, BoolM3DRef Value)
    {
    UTL_TRACE_BIFS_MSITE();
    IntS         retval(0);
    bool          val_tmp;
    int          file_tmp, status, size;
    int          iloop, iloop2, iloop3;
    int          asize = Value.GetSize(1);
    int          asize2 = Value.GetSize(2);
    int          asize3 = Value.GetSize(3);
    int          tmp = asize3 * asize * asize2 * sizeof(val_tmp);
    
    io_errorno = 0;
    errno = 0;
    size = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
            {
            for (iloop2 = 0; iloop2 < asize2; iloop2++)
                {
                for (iloop = 0; iloop < asize; iloop++)
                    {
                    status = fread((char *)&val_tmp, sizeof(val_tmp), 1, file);
                    if (status != 1)
                        {
                        io_errorno = errno;
                        retval = -1;
                        return retval;
                        }
                    else
                        {
                        Value[*si1][iloop3][iloop2][iloop] = val_tmp;
                        }
                    }
                }
            }
        size += tmp;
        }
    retval = size;

    return retval;
    }
#endif


//######################################################################
//###########    Misc            #######################################
//######################################################################

IntS UTL_IO::Flush (const IntS& FileDescriptor)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    FILE         *file_no;
    int          file_tmp;
    int          status;

    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    file_no = getFilePtr(file_tmp);
    
    status = fflush(file_no);
    if (status == EOF)
        io_errorno = errno;

    retval = status;

    return retval;
    }

IntS UTL_IO::Inquire (const IntS& FileDescriptor)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    int          pos_cur, pos_end;
    int          file_tmp, status;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    
    pos_cur = ftell(file);
    if (pos_cur == EOF)
        {
        io_errorno = errno;
        retval = pos_cur;
        return retval;
        }

    status = fseek(file, 0, SEEK_END);

    if (status == EOF)
        {
        io_errorno = errno;
        retval = status;
        return retval;
        }

    pos_end = ftell(file);
    if (pos_end == EOF)
        {
        io_errorno = errno;
        retval = pos_end;
        return retval;
        }
    
    retval = pos_end - pos_cur;

    // Put it back
    status = fseek(file, pos_cur, SEEK_SET);
    if (status == EOF)
        {
        io_errorno = errno;
        retval = status;
        return retval;
        }

    return retval;
    }

IntS UTL_IO::SetPosition (const IntS& FileDescriptor, IntS Position)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    int          file_tmp, pos_tmp;
    int          status;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    pos_tmp = Position;
    FILE* file = getFilePtr(file_tmp);
    
    if (pos_tmp < 0)
        {
        // First go to end of file
        status = fseek(file, 0, SEEK_END);
        if (status == EOF)
            {
            io_errorno = errno;
            retval = status;
            return retval;
            }
        status = ftell(file);
        if (status == EOF)
            {
            io_errorno = errno;
            retval = status;
            return retval;
            }
        pos_tmp += (status + 1);
        if (pos_tmp < 0)
            pos_tmp = 0;
        }
        status = fseek(file, pos_tmp, SEEK_SET);
    if (status == EOF)
        io_errorno = errno;

    retval = status;

    return retval;
    }

IntS UTL_IO::GetPosition (const IntS& FileDescriptor)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    int          file_tmp;
    int          status;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);
    
    status = ftell(file);
    if (status == EOF)
        io_errorno = errno;

    retval = status;

    return retval;
    }

IntS UTL_IO::Truncate(const IntS& FileDescriptor, UnsignedSRef Length)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    FILE         *file_no;
    int          file_tmp, len_tmp;
    int          status;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;  // Grab the int
    file_no = getFilePtr(file_tmp); // Convert to File*
    file_tmp = fileno(file_no); // Then to filedes
    len_tmp = Length;
    
    status = ftruncate(file_tmp, len_tmp);
    if (status == EOF)
        io_errorno = errno;

    retval = status;

    return retval;
    }

IntS UTL_IO::Delete (const StringS& FileName)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval;
    int          status;
    
    io_errorno = 0;
    errno = 0;

    status = remove(FileName);
    if (status == -1)
        io_errorno = errno;

    retval = status;
    
    return retval;
    }

BoolS UTL_IO::Exist (const StringS& FileName)
    {
    UTL_TRACE_BIFS_SSITE();
    BoolS tmp_bool;
    const char *file = FileName;
    int status = access(file, F_OK);
    if (status)
        {
        io_errorno = status;
        return false;
        }
    return true;
    }

IntS UTL_IO::GetErrorNumber ()
    {
    UTL_TRACE_BIFS_SSITE();
    return IntS(io_errorno);
    }

void UTL_IO::ClearError ()
    {
    UTL_TRACE_BIFS_SSITE();
    io_errorno = 0;
    }

StringS UTL_IO::GetErrorText (const IntS& ErrorNumber)
    {
    UTL_TRACE_BIFS_SSITE();
    char szError[1024];
    StringS result (strerror_r(ErrorNumber, szError, 1024));
    return result;
    }

IntS UTL_IO::ReadLine (const IntS& FileDescriptor, StringSRef Value)
    {
    UTL_TRACE_BIFS_SSITE();
    IntS         retval(0);
    char         val_tmp[TEMP_LINE_SIZE + 1];
    int          file_tmp, size;
    char         *ret_str = nullptr;
    
    io_errorno = 0;
    errno = 0;

    file_tmp = FileDescriptor;
    FILE* file = getFilePtr(file_tmp);

    // SPR 166380
    if (file == stdin)
    {
        StringS stdin_str("");
        retval = Get_Stdin_Data(stdin_str);
        Value = stdin_str;
        return(retval);
    }

    if (!file)
    {
        io_errorno = errno;
        retval = -1;
        return retval;
    }

    ret_str = fgets(val_tmp, TEMP_LINE_SIZE, file);

    if (ret_str == nullptr)
        {
        io_errorno = errno;
        retval = -1;
        return retval;
        }

    size = strlen(val_tmp);          // find the last char read

    if ((size > 0) && (val_tmp[size - 1] == '\n'))
        {
        val_tmp[size-1] = '\0';      // replace the newline with null if it's there.
        size -= 1;
        }

    Value = val_tmp;

    retval = size;

    return retval;
    }
