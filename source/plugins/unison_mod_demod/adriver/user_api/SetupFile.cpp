///////////////////////////////////////////////////////////////////
// Name:          SetupFile.cpp
// Purpose:       Unison RF Setup File Interface
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Dec 6 , 2011   Created
///////////////////////////////////////////////////////////////////
// This library reads compressed RF setup files
//  Compression/decompression is based on a repackaging of Info-Zip
//  (www.info-zip.org)
//  The repackaging was done by Lucian Wischik. See zip.h and unzip.h for more
//  details
/////////////////////////////////////////////////////////////////////

#include "SetupFile.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include "ModDemodMath.h"


namespace UTL {
    namespace APPS {

SetupFile::SetupFile()
{
    name_to_entry_map.clear();
    file_zip_handle = NULL;
    filename.clear();
}

SetupFile::~SetupFile()
{

    JAMES_DEBUG { printf("Destroying file!\n"); }
    name_to_entry_map.clear();
    filename.clear();
    CloseFile();
}

void SetupFile::CloseFile()
{
    if (file_zip_handle)
    {
        CloseZip(file_zip_handle);
    }
    file_zip_handle = NULL;
}

void SetupFile::ClearFileEntry(FileEntry Fentry)
{
    Fentry.index = 0;
    Fentry.name.clear();
    Fentry.attributes = 0;
    Fentry.comp_size  = 0;
    Fentry.unc_size   = 0;
}
int SetupFile::GetEntryIndex(string entry_name)
{
    if (name_to_entry_map.count(entry_name))
    {
        JAMES_DEBUG printf("Entry: %s    Found!\n", entry_name.c_str());
        return (name_to_entry_map[entry_name].index);
    }

    JAMES_DEBUG printf("Entry:  %s   Not Found!\n", entry_name.c_str());
    return (ENTRY_NOT_FOUND);
}
long SetupFile::GetEntrySizeBytes(string entry_name)
{

    if (name_to_entry_map.count(entry_name))
    {
        // JAMES_DEBUG printf("Entry: %s    Found!\n", entry_name.c_str());
        return (name_to_entry_map[entry_name].unc_size);
    }

    //	JAMES_DEBUG printf("Entry:  %s   Not Found!\n",entry_name.c_str());
    return (ENTRY_NOT_FOUND);
}
int SetupFile::UnCompressToBuff(string entry_name, void *data, unsigned long data_size_bytes)
{
    int indexval = GetEntryIndex(entry_name);
    if (indexval < 0)
        return (ENTRY_NOT_FOUND);

    if (file_zip_handle)
        UnzipItem(file_zip_handle, indexval, data, data_size_bytes);
    else
        return FILE_OPEN_ERROR;

    return (0);
}

int SetupFile::UnCompressToTemp(string entry_name)
{

    int EntryIndex = GetEntryIndex(entry_name);
    if (EntryIndex == ENTRY_NOT_FOUND)
    {
        fprintf(stderr, "UnCompressToTemp, ENTRY NOT FOUND!\n");
        return (ENTRY_NOT_FOUND);
    }
    if (file_zip_handle != NULL)
    {
        UnzipItem(file_zip_handle, EntryIndex, "/tmp/unc_file.txt");
    }
    else
    {
        fprintf(stderr, "File Handle Was Null!\n");
        return (FILE_OPEN_ERROR);
    }

    return 0;
}

// This function opens the file and stores information
// about what files are located inside the file
int SetupFile::OpenFile(string file_name)
{
    filename = file_name;

    file_zip_handle = OpenZip(filename.c_str(), LTXC_FILE_PASSWORD);
    if (file_zip_handle == 0)
    {
        fprintf(stderr, "File open error\n");
        return (FILE_OPEN_ERROR);
    }

    ZIPENTRY ze;
    GetZipItem(file_zip_handle, -1,
               &ze); // -1 gives overall information about the zipfile
    int numitems = ze.index;

    FileEntry Fentry;
    ClearFileEntry(Fentry);

    // Lets look at some attributes of all the elements in the file
    // For this file format we assume that all files are within the top
    // level directory and that there are no duplicate filenames.
    // sub directories aren't supported here...
    for (int zi = 0; zi < numitems; zi++)
    {
        GetZipItem(file_zip_handle, zi, &ze); // Get the details

        if (ze.unc_size > 0) // If size is zero we assume its a directory, and ignore it
        {

            string entry_name_orig = ze.name;
            string filename, foldername;

            // Strip off everything but the actual file name
            size_t splitchar_found;
            splitchar_found = entry_name_orig.find_last_of("/\\");
            foldername      = entry_name_orig.substr(0, splitchar_found);
            filename        = entry_name_orig.substr(splitchar_found + 1);

            ClearFileEntry(Fentry);
            Fentry.index      = ze.index;
            Fentry.name       = filename;
            Fentry.comp_size  = ze.comp_size;
            Fentry.unc_size   = ze.unc_size;
            Fentry.attributes = ze.attr; // where we can find out if this entry is a directory or not

            // Only store File entries, not directories.

            name_to_entry_map[Fentry.name] = Fentry;

            JAMES_DEBUG
            {
                printf("%s \n", ze.name);
                printf("Stored Name = %s\n", filename.c_str());
                printf("	index	%i\n", ze.index); // index of file within the
                                                      // zip
                printf("	attr	%li\n", ze.attr);
                printf("	compSize %li\n", ze.comp_size);
                printf("	uncSinze %li\n", ze.unc_size);
            }
        }
        else
        {

            JAMES_DEBUG
            {
                printf("DIRECTORY FOUND, Not storing it \n");
                printf("%s \n", ze.name);
                printf("	index	%i\n", ze.index); // index of file within the
                                                      // zip
                printf("	attr	%li\n", ze.attr);
                printf("	compSize %li\n", ze.comp_size);
                printf("	uncSinze %li\n", ze.unc_size);
            }
        }
    }
    return (0);
}

int SetupFile::GetNumEntries() { return (name_to_entry_map.size()); }

// Searches for an entry in the file and returns the uncompressed size
// So that the caller can then allocate memory appropriately.
bool SetupFile::FindEntry(string entry_name)
{

    if (name_to_entry_map.count(entry_name))
    {
        // JAMES_DEBUG printf("Entry: %s    Found!\n", entry_name.c_str());
        return (true);
    }

    // JAMES_DEBUG printf("Entry:  %s   Not Found!\n",entry_name.c_str());
    return (false);
}

void SetupFile::ByteSwapSpFloat(float *data, unsigned long nelm)
{

    unsigned long i;
    for (i = 0; i < nelm; i++)
        data[i] = byteswapper_float(data[i]);
}
void SetupFile::ByteSwapDpFloat(double *data, unsigned long nelm)
{

    unsigned long i;
    for (i = 0; i < nelm; i++)
        data[i] = byteswapper_double(data[i]);
}
float SetupFile::byteswapper_float(float data)
{
    union {
        float         f_data;
        unsigned char MyByte[sizeof(float)];
    } indata, outdata;

    indata.f_data     = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return (outdata.f_data);
}
double SetupFile::byteswapper_double(double data)
{
    union {
        double        f_data;
        unsigned char MyByte[sizeof(double)];
    } indata, outdata;

    indata.f_data     = data;
    outdata.MyByte[7] = indata.MyByte[0];
    outdata.MyByte[6] = indata.MyByte[1];
    outdata.MyByte[5] = indata.MyByte[2];
    outdata.MyByte[4] = indata.MyByte[3];
    outdata.MyByte[3] = indata.MyByte[4];
    outdata.MyByte[2] = indata.MyByte[5];
    outdata.MyByte[1] = indata.MyByte[6];
    outdata.MyByte[0] = indata.MyByte[7];
    return (outdata.f_data);
}

//////////////////////////////////////////////////////////
// Setup File Write Stuff down here
/////////////////////////////////////////////////////////
SetupFileWrite::SetupFileWrite()
{
    m_filename      = "";
    m_fileZipHandle = NULL;
}
SetupFileWrite::~SetupFileWrite()
{
    m_filename = "";
    if (m_fileZipHandle)
        CloseFile();
}
void SetupFileWrite::CloseFile() { CloseZip(m_fileZipHandle); }

int SetupFileWrite::CreateFile(const std::string &file_name) { return (CreateFile(file_name, false)); }
int SetupFileWrite::CreateFile(const std::string &file_name, const bool &encrypted)
{
    if (m_fileZipHandle)
        CloseFile();

    if (encrypted)
        m_fileZipHandle = CreateZip(file_name.c_str(), LTXC_FILE_PASSWORD);
    else
        m_fileZipHandle = CreateZip(file_name.c_str(), NULL);

    if (m_fileZipHandle == 0)
    {
        fprintf(stderr, "Error Creating File: %s\n", file_name.c_str());
        return (FILE_OPEN_ERROR);
    }
    m_filename = file_name;
    return (FILE_STATUS_OK);
}
std::string SetupFileWrite::buildEname(const std::string &entryName)
{
    // delimit by /\, use the last one
    vector<std::string> tokenz = SplitPath(m_filename);

    if (tokenz.size() == 0)
        tokenz.push_back("SavedDataArray");

    std::string subdir = tokenz[tokenz.size() - 1] + "_unc"; // create the subdirectory starting with the filename
    return (subdir + "\\" + entryName);
}
int SetupFileWrite::AddBufferToFile(const std::string &entryName, void *data, const unsigned long &dataSizeBytes)
{
    if (m_fileZipHandle)
    {
        return (ZipAdd(m_fileZipHandle, buildEname(entryName).c_str(), data, dataSizeBytes));
    }
    return (FILE_OPEN_ERROR);
}

int SetupFileWrite::AddFileToFile(const std::string &fileName)
{
    if (m_fileZipHandle)
    {
        return (ZipAdd(m_fileZipHandle, buildEname(fileName).c_str(), fileName.c_str()));
    }
    return (FILE_OPEN_ERROR);
}
std::vector<std::string> SetupFileWrite::SplitPath(const std::string &st)
{
    vector<string> tokens;
    size_t         comment_found   = 0;
    size_t         delimiter_found = 0;
    unsigned long  string_stop     = st.size() - 1; // This marks the last element of the string that we can use
    unsigned long  string_start    = 0;

    const char *delims            = "/\n";
    string      no_comment_string = st.substr(string_start, string_stop - string_start + 1);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while (delimiter_found != string::npos)
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start,
        // string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));

        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());

        string_start    = delimiter_found + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    unsigned num_tokens = tokens.size();
    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.

    for (int i = 0; i < num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if (delimiter_found == string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    if (1)
    {
        // Debug print this stuff off
        num_tokens = tokens.size();
        for (int i = 0; i < num_tokens; i++)
        {

            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return (tokens);
}

    }; // namespace APPS
};     // namespace UTL         
