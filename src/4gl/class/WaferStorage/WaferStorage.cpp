////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sys/param.h> // required centos6 include file 
#include "WaferStorage.h"
#include "WaferDescriptor.hxx"

#include <algorithm>
#include <errno.h>
#include <map>
#include <stdlib.h>
// hnalband: SPR148569 - necessary to get current date and time.
#include <sys/time.h>

struct BinCountQuality
{
    int binCount;
    ev_wfr_TestState binQuality;
};

static char* TranslatePath(const char* path)
{
    const char *TESTPROGDATA = "TestProgData.";
    char client_buffer[MAXPATHLEN+1];
    char expr_name[MAXPATHLEN+1];
    char scratch_buffer[MAXPATHLEN+1];
    char* ptr1 = client_buffer;
    char* ptr2 = NULL;
    char* expr_ptr = NULL;
    int diff;

    strncpy(client_buffer, path, MAXPATHLEN);
    client_buffer[MAXPATHLEN] = '\0';

    if((client_buffer[0] == '.') && (expr_ptr = getenv("PWD")))
    {
        // Support working directory (".") translations at this level
        strcpy(scratch_buffer, &client_buffer[1]);
        snprintf(client_buffer, MAXPATHLEN+1, "%s%s", expr_ptr, scratch_buffer);
    }

    while((ptr1 = strstr(client_buffer, "${"))) 
    {
        // Check for '${variable}' strings and translate as needed
        ptr2 = strstr(ptr1, "}");

        if(ptr2 == NULL)
        {
            // The input has a "${", but no trailing "}". Bail!
            fprintf(stderr, "WARNING: Found '${' but missing trailing '}' in string translation.(ltxc/dlog)\n");
            break;
        }

        if (ptr2 > ptr1)
            diff = (ptr2 - ptr1);
        else
            diff = (ptr1 - ptr2);

        diff = diff - 2;  // Ignore the "${" characters
        strncpy(expr_name, ptr1+2, diff);
        expr_name[diff] = '\0';

        // First, see if this is a normal expression. If so, get the value.
        Expr *ee = BaseSymbol::ExprLookup( expr_name );
        if (ee != NULL )
            expr_ptr = (char*)ee->DisplayCell((ev_ExprDisplayMode)EVX_SHOW_VALUE);
        else
            expr_ptr = NULL;

        if (!expr_ptr || *expr_ptr == '\0')
        {
            // expression lookup failed.  Now try it with the "TestProgData." prefix...
            snprintf(scratch_buffer, sizeof(scratch_buffer), "%s%s", TESTPROGDATA, expr_name);
            ee = BaseSymbol::ExprLookup( scratch_buffer );
            if( ee != NULL )
                expr_ptr = (char*)ee->DisplayCell((ev_ExprDisplayMode)EVX_SHOW_VALUE);
            else
                expr_ptr = NULL;
        }

        if (!expr_ptr || *expr_ptr == '\0')
            expr_ptr = getenv(expr_name);

      // Hack alert!! This function is usually called via UserDlog.evso/evtc. 
      // In this scope, HEAD is not defined as an env variable, although the
      // cals/chks still use $HEAD in their expression string. Since we only 
      // support 1 head moving forward, set this to 1 always.
        if (!expr_ptr && strcmp(expr_name, "HEAD")==0)
            expr_ptr = (char*)"1";

      // Copy the converted contents into the translated buffer
        sprintf(scratch_buffer, "%s%s", expr_ptr ? expr_ptr : "", (ptr2+1));
        strcpy(ptr1, scratch_buffer);
        ptr1 = strstr(client_buffer, "${");
    }

    // Remove any spaces in the string before returning 
    // This string will eventually be used to open a file client.
    ptr1 = client_buffer;
    while((ptr2 = strchr(ptr1, ' '))) 
    {
        // Handle if this is the last character
        if(*(ptr2+1) == '\0')
            *ptr2 = '\0';
        else
            strcpy(ptr2, ptr2 + 1);
    }

    return(strdup(client_buffer));
}

// hnalband: SPR148569 - necessary for "CreateDate" item. Returns string of current date and time in YYYYMMDDhhmmsscc format (year-month-date-hour-minute-second-centisecond).
const char* GetCurrentDate()
{
    const int bufLen = 255;

    timeval curDate;
    gettimeofday(&curDate, NULL);
    int centi = curDate.tv_usec / 10000;

    char buffer [bufLen];
    strftime(buffer, bufLen, "%Y%m%d%H%M%S", localtime(&curDate.tv_sec));

    static char curDateWithCenti[bufLen];
    snprintf(curDateWithCenti, sizeof(curDateWithCenti), "%s%02d", buffer, centi);
    
    return curDateWithCenti;
}

WaferStorage::
WaferStorage (EVO_WaferDescriptor* waferdescrptr, const char* path):
    m_WaferDescriptor (waferdescrptr),
    m_StoragePath (path)
{
}

EVW_WaferPoint*
WaferStorage::GetWaferPoint ( int xx, int yy )
{
    if (m_WaferDescriptor)
    {
        EVW_WaferPoint *PointArr = m_WaferDescriptor->GetPoints ();
        int NumPoints = m_WaferDescriptor->GetNumPoints();
        for (int index = 0; index < NumPoints; index++)
        {
            if ( PointArr[index].CheckCoord (xx, yy) )
            {
                return (EVW_WaferPoint*)&PointArr[index];
            }
        }
    }

    return NULL;
}

bool
WaferStorage::Write(std::string& strText, FILE* f, const char* filePath, std::string& strError) // service
{
    static const int write_bytes = 1;

    if(fwrite(strText.c_str(), strText.size(), write_bytes, f) != write_bytes)
    {
        strError = "Error writing to \"" + std::string(filePath) + "\" file.\n";
        return false;
    }

    // clean buffer
    strText.clear();

    return true;
}

// Works only for SOFTWARE_BIN report type. 
// HARDWARE_BIN and PASS_FAIL TBD (eReportType should be SOFTWARE_BIN)
// hnalband: SPR148569 - added two more arguments "productId", "lotId".
bool
WaferStorage::SaveInXml(const char* waferId, const char* productId, const char* lotId, ReportType eReportType, std::string& strError)
{
    if (m_StoragePath.empty())
    {
        strError = "Save error. File path is empty!";
        return false;
    }
    if (m_WaferDescriptor == NULL)
    {
        strError = "Save error. Wafer descriptor object is NULL!";
        return false;
    }

    // Remove single quotes if exist
    m_StoragePath.erase( std::remove( m_StoragePath.begin(), m_StoragePath.end(), '\'' ), m_StoragePath.end() );

    char* translatedPath = TranslatePath(m_StoragePath.c_str());
    bool bRetValue = true;
    bool bIsDecimal = true;
    char buf[255];
    std::map<int, BinCountQuality> binMap;

    std::string path(translatedPath),
                folder;

    if (path.find("?") != std::string::npos || path.find("*") != std::string::npos)
    {
        strError = "Can not create \"" + std::string(translatedPath) + "\" for writing:\n\n";
        strError += "File name contains one of wild card symbols (?, *).\n";
        return false;
    }

    size_t pos = path.find_last_of("/");
    if (pos != std::string::npos)
    {
        folder.assign(path.begin(), path.begin() + pos + 1);
        folder = "mkdir -p -m 777 " + folder;

        system(folder.c_str());
    }

    // Create the file
    FILE* fOut = fopen(translatedPath, "w");
    if(fOut == NULL)
    {
       strError = "Can not create \"" + std::string(translatedPath) + "\" for writing:\n\n";
       strError += strerror(errno);
       return false;
    }

    // Start to fill    
    std::string strText = "<?xml version=\"1.0\"?>\n"
                          "<Map\n"
                          "xmlns=\"http://www.semi.org\" SubstrateType=\"Wafer\"\n";
    sprintf(buf, "SubstrateId=\"%s\" FormatRevision=\"SEMI G85-0703\">\n", (waferId ? waferId : ""));
    strText += buf;

    // fill data
    int NumPoints = m_WaferDescriptor->GetNumPoints();
    EVW_WaferPoint *PointArr = m_WaferDescriptor->GetPoints ();

    // hnalband: SPR148727 - calculate min and max points.
    int xCordPosDif = m_WaferDescriptor->XCoord1stDie() - m_WaferDescriptor->XPosition1stDie(),
        yCordPosDif = m_WaferDescriptor->YCoord1stDie() - m_WaferDescriptor->YPosition1stDie();
    int min_x = PointArr[0].GetXCoord(),
        min_y = PointArr[0].GetYCoord(),
        max_x = PointArr[0].GetXCoord(),
        max_y = PointArr[0].GetYCoord ();
    for (int index = 0; index < NumPoints; ++index)
    {
        int Xcoord = PointArr[index].GetXCoord ();
        if (Xcoord < min_x)
            min_x = Xcoord;
        if (Xcoord > max_x)
            max_x = Xcoord;

        int Ycoord = PointArr[index].GetYCoord ();
        if (Ycoord < min_y)
            min_y = Ycoord;
        if (Ycoord > max_y)
            max_y = Ycoord;

        //SOFTWARE_BIN report type
        if(PointArr[index].GetSWBin() >= 0)
        {
            if (PointArr[index].GetSWBin() > 255)
            {   
                bIsDecimal = false;
            }
                
            binMap[PointArr[index].GetSWBin()].binCount++;
            binMap[PointArr[index].GetSWBin()].binQuality = PointArr[index].GetState();
        }
        //
    }

    // hnalband: SPR148727 - determine necessery part of wafer.
    if ((min_x >= xCordPosDif && xCordPosDif >= 0) || xCordPosDif < 0)
    {
        min_x = xCordPosDif;
    }
    
    if ((min_y >= yCordPosDif && yCordPosDif >= 0) || yCordPosDif < 0)
    {
        min_y = yCordPosDif;
    }

    // Device start
    strText += "<Device\n";

    // hnalband: SPR148569 - added ProductId and LotId.
    sprintf(buf, "ProductId=\"%s\"\nLotId=\"%s\"\n", (productId ? productId : ""), (lotId ? lotId : ""));
    strText += buf;

    const char* pFormat = (bIsDecimal ? "%03d " : "%04x");
    const char* pBinType = (eReportType == PASS_FAIL ? "ASCII" : (bIsDecimal ? "Decimal" : "Integer2"));
    const char* pNullBin = (eReportType == PASS_FAIL ? "0" : (bIsDecimal ? "000" : "0000"));
    sprintf(buf,"Rows=\"%d\" Columns=\"%d\" BinType=\"%s\" MapType=\"Array\"\n", max_y - min_y + 1, max_x - min_x + 1, pBinType);
    strText += buf;
    sprintf(buf,"NullBin=\"%s\"\n", pNullBin);
    strText += buf;
    strText += "OriginLocation=\"2\"\n";

    // hnalband: SPR148569 - added CreateDate.
    sprintf(buf, "CreateDate = \"%s\"\n", GetCurrentDate());
    strText += buf;
    
    const char *pOrientation = "";
    switch ( m_WaferDescriptor->Orientation() )
      {
        case Undefined_direction:  pOrientation = "";       break;
        case Left:                 pOrientation = "270";    break;
        case Right:                pOrientation = "90";     break;
        case Top:                  pOrientation = "0";      break;
        case Bottom:               pOrientation = "180";    break;
      }
    sprintf(buf,"Orientation=\"%s\"\n", pOrientation);
    strText += buf;

    // Device end
    strText += ">\n";

    sprintf(buf, "<ReferenceDevice ReferenceDeviceX=\"%d\" ReferenceDeviceY=\"%d\"/>\n", m_WaferDescriptor->XPosition1stDie(), m_WaferDescriptor->YPosition1stDie());
    strText += buf;

    //SOFTWARE_BIN report type
    std::map<int, BinCountQuality>::iterator it;
    for (it = binMap.begin(); it != binMap.end(); ++it)
    {
        if (bIsDecimal)
            sprintf(buf,"<Bin BinCode=\"%03d\" ", it->first);
        else
            sprintf(buf,"<Bin BinCode=\"%04x\" ", it->first);
        strText += buf;

        switch (it->second.binQuality)
        {
        case EV_WaferPass:
            sprintf(buf,"BinCount=\"%d\" BinQuality=\"%s\"/>\n", it->second.binCount, "Pass");
            strText += buf;
            break;
        case EV_WaferFail:
            sprintf(buf,"BinCount=\"%d\" BinQuality=\"%s\"/>\n", it->second.binCount, "Fail");
            strText += buf;
            break;
        default: break;
        }
    }
    //

    strText += "<Data>\n";
    for(int yy = min_y; yy <= max_y; ++yy)
    {
        strText += "<Row><![CDATA[";

        for(int xx = min_x; xx <= max_x; ++xx)
        {
            EVW_WaferPoint *pWaferPoint = GetWaferPoint(xx, yy);

            //SOFTWARE_BIN report type
            // If EVW_WaferPoint is null or SoftwareBin value is less than 0, then NullBin is being written instead of it in .xml file.
            if (pWaferPoint && pWaferPoint->GetSWBin() >= 0)
                sprintf(buf, pFormat, pWaferPoint->GetSWBin());
            else
            {
                if (bIsDecimal)
                    sprintf(buf, "%s ", pNullBin);
                else
                    sprintf(buf, "%s", pNullBin);
            }            
            
            strText += buf;
            //
        }

        strText += "]]></Row>\n";

        if(!Write(strText, fOut, translatedPath, strError))
        {
            fclose(fOut);
            return false;
        }
    }

    strText += "</Data>\n";
    strText += "</Device>\n";
    strText += "</Map>\n";

    if(!Write(strText, fOut, translatedPath, strError))
    {
        bRetValue = false;
    }

    if(translatedPath != NULL)
    {
        free(translatedPath);
    }

    fclose(fOut);

    return bRetValue;

}
