///////////////////////////////////////////////////////////////////
//Name:          SetupFile.h
//Purpose:       Unison RF Setup File Interface
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Dec 6 , 2011   Created
///////////////////////////////////////////////////////////////////
// This library reads compressed RF setup files
//  Compression/decompression is based on a repackaging of Info-Zip (www.info-zip.org)
//  The repackaging was done by Lucian Wischik. See zip.h and unzip.h for more details
/////////////////////////////////////////////////////////////////////

#pragma once

#include <map>
#include <vector>
#include <string>
#include "unzip.h"
#include "zip.h"

namespace UTL {
    namespace APPS {

        #define LTXC_FILE_PASSWORD "@)(&!%@"
        #define LTXC_FILE_EXTENSION ".urf"		//rf setup
        
        
        #define JAMES_DEBUG if(false)
        #define FILE_STATUS_OK 0
        #define FILE_OPEN_ERROR -1
        #define ENTRY_NOT_FOUND -2
        
        using namespace std;
        
        typedef struct
        { 		
        	int index;                 // index of this file within the zip
        	string name;     
        	long attributes; 
        	long comp_size;            // sizes of item, compressed and uncompressed. These
        	long unc_size;             // may be -1 if not yet known (e.g. being streamed in)
        	
        } FileEntry;
        
        //Class for reading an existing file
        class SetupFile	
        {
        	
        	public:
        		SetupFile();
        		~SetupFile(); 
        		
        		
        		//Open an existing wave file to read
        		int OpenFile(string file_name);
        		void CloseFile();	//Close the wave file after reading it
                
            //Get the number of entries found in the file
            //NOTE that this only includes the filename, not the pathname
            //So directories aren't supported.
        		int GetNumEntries();
                
            //See if an entry exists or not
        	  bool FindEntry(string entry_name);		//Finds an entry with a matching name 
        	  
            //Uncompress an entry to /tmp/unc_file.txt
        	  int UnCompressToTemp(string entry_name);
              
            //Uncompress an entry to data buffer
            //Up to the caller to first get the entry size and allocate an appropriate amount of memory
            int UnCompressToBuff(string entry_name, void *data, unsigned long data_size_bytes);  
              
            //Get an index value for an entry
        		int GetEntryIndex(string entry_name);
            //Get the size of an entry in bytes
            long GetEntrySizeBytes(string entry_name);
               
            //Swap bytes within single precision float array
             void ByteSwapSpFloat(float *data, unsigned long nelm);
             
             //Swap bytes within double precision float array
        		 void ByteSwapDpFloat(double *data, unsigned long nelm);
        		
        	
        	private:
        	
        		//Maps a file name to a FileEntry
        		//FileEntry stores a bunch of information about
        		//The file within the zip
        		map <string, FileEntry> name_to_entry_map;	
        		string filename;
        		HZIP file_zip_handle;
        	
        		void ClearFileEntry(FileEntry Fentry);
        		
        		float byteswapper_float(float data);	
        		double byteswapper_double(double data);
        
        };
        
        //Class for creating a file
        class SetupFileWrite
        {
        	
        	public:
        		SetupFileWrite();
        		~SetupFileWrite();
        		
        		
        		//Create the file
        		int CreateFile(const std::string &file_name);
        		int CreateFile(const std::string &file_name, const bool &encrypted); 
        		int AddBufferToFile(const std::string &entryName, void *data, const unsigned long &dataSizeBytes);  
        		int AddFileToFile(const std::string &fileName);
        		
        		void CloseFile();	//Close the wave file after reading it
                
            std::vector<std::string> SplitPath(const std::string &st );
        	
        	private:
        	
        	 
        		string m_filename;
        		HZIP m_fileZipHandle;
        		
        		std::string buildEname(const std::string &entryName);
            
        
        };
        
    }; // namespace APPS
};     // namespace UTL
