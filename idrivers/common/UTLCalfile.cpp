////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, Todor Petrov
// This infrastructure supports calibration file input an output. 
////////////////////////////////////////////////////////////////////////////////

#include "dev/UTLCalfile.h"
#include <climits>
#include <stdint.h>
#include <cstdlib>
#include <cstdio>
#include <time.h>
#include <stdio.h>
using namespace std;

// This needs to be implemented to port the code to Visual ATE:
extern void UTL_ReportFatalError (const char* message);
extern void UTL_ReportCriticalError (const char* message);

// This text indent grows as scope records are GetText-ed and shrinks when
// end-of-scope records are GetText-ed.
string UTL_CALFILE_REC::TextIndent;

void UTL_CALFILE::ReportError (const char* message)
{
	// Add the file name to the message:
    string txt = message;
    txt += "(file ";
    txt += FileName;
    txt += ")";
    
    ErrorFlag = true;
	UTL_ReportCriticalError (txt.c_str());
}

UTL_CALFILE::UTL_CALFILE(const char* file_name, 
						uint8_t major_rev, uint8_t minor_rev,
    	      			UTL_CALFILE_MODE mode, uint32_t buff_size, 
                        void* storage_detail)
{
	FileName = file_name;
    Mode = mode;
    BufferSize = buff_size;
    BufferOrigin = BufferOffset = BufferTopOffset = CurrentScope = 0;
    StorageDetail = storage_detail;
    MasterRec = NULL;
    LastRec = NULL;
    ErrorFlag = false;
    
    // Allocate the buffer:
    Buffer = (int8_t*) malloc(buff_size);
    if (!Buffer)
    {
    	ReportError ("Insufficient memory for a calfile buffer");
    	return;
    }
    
    switch (mode)
    {
    	case UTL_CALFILE_MODE_WRITE_WITH_BACKUP:
        {
        	string backup_name = file_name;
            backup_name += ".bak";
            rename (file_name, backup_name.c_str());
            // Fall through here:
		}
    	case UTL_CALFILE_MODE_WRITE:
        {
        	// Create a master record:
        	MasterRec = new UTL_CALFILE_MASTER_REC (major_rev, minor_rev);
            
            // Open the file:
            File = fopen (file_name, "w+");
            if (!File)
		    {
    			ReportError ("Cannot open a calfile for writing");
    			return;
    		}
            
            // Add the master record although it's incomplete:
            uint32_t master_size = MasterRec->GetSize();
            if (master_size > buff_size)
		    {
    			ReportError ("Insufficient calfile buffer size");
    			return;
    		}
            MasterRec->GetBinary (Buffer);
            BufferTopOffset = master_size;
        	break;
		}
    	case UTL_CALFILE_MODE_READ:
        {
            // Open the file:
            File = fopen (file_name, "r");
            if (!File)
		    {
    			ReportError ("Cannot open a calfile for reading");
    			return;
    		}
            
        	// Create a dummy master rec so that we can get its size:
            MasterRec = new UTL_CALFILE_MASTER_REC (1, 0);
            uint32_t master_size = MasterRec->GetSize();
            delete MasterRec;
            
            // Read the master rec to find out the file size. We are storing
            // the file size in it, because the file may be in an EEPROM.
    		if (!ReadBlock (0, master_size, Buffer, StorageDetail))
		    {
    			ReportError ("Calfile reading error");
    			return;
    		}
            BufferOffset = master_size;
            MasterRec = new UTL_CALFILE_MASTER_REC (Buffer);
            uint32_t file_size = MasterRec->GetFileSize();

			// Check the major version:
            if (MasterRec->GetMajorRev() > major_rev)
		    {
    			ReportError ("Calfile version higher than expected");
    			return;
    		}

			// Read some more:
            BufferTopOffset = (file_size > BufferSize) ? BufferSize: file_size;
    		if (!ReadBlock (master_size, BufferTopOffset - master_size, 
            	Buffer + master_size, StorageDetail))
		    {
    			ReportError ("Calfile reading error");
    			return;
    		}
                
            // Set the main scope:
            ScopeOffsets.push_back(master_size);
        	break;
        }    
    }
}                 

UTL_CALFILE::~UTL_CALFILE ()
// Flush the buffer in write mode and clean up.
{
    // Fix the master record in the beginnning and flush in Write mode: 
    if ((Mode == UTL_CALFILE_MODE_WRITE || 
    	Mode == UTL_CALFILE_MODE_WRITE_WITH_BACKUP) && !ErrorFlag)
    {
		// Set the file size in the master record:
		MasterRec->SetFileSize (BufferOrigin + BufferTopOffset);
        
    	// Flush the buffer if not at the beginning of the file:
        if (BufferOrigin > 0)
		{
    		if (!WriteBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
    			ReportError ("Calfile writing error");
        	BufferOrigin = 0;
        	BufferTopOffset = MasterRec->GetSize();
        }
        
        // Regenerate the master record:
        MasterRec->GetBinary (Buffer);
        
        // Flush the buffer:
    	if (!WriteBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
    		ReportError ("Calfile writing error");
    }    

	fclose(File);
	if (MasterRec)
    	delete MasterRec;
	if (LastRec)
    	delete LastRec;
	if (Buffer)
    	free (Buffer);
}

bool UTL_CALFILE::AddRecord (const UTL_CALFILE_REC& rec)
// This adds a record to the file. If the buffer is full, it flushes it.
// It also updates the next-rec-size in the previous record. Returns true on
// success.
{
	// Can't do this in read mode
    if (Mode == UTL_CALFILE_MODE_READ)
	{
    	ReportError ("Cannot add a record in read mode");
    	return false;
    }

    // Need to flush the buffer if there isn't enough space to hold the rec:
	uint32_t rec_size = rec.GetSize();
    if (BufferTopOffset + rec_size > BufferSize)
    {
    	if (!WriteBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
		{
    		ReportError ("Calfile writing error");
    		return false;
    	}
        BufferOrigin += BufferTopOffset;
        BufferTopOffset = 0;
    }
    
    // Add the record:
    rec.GetBinary(Buffer + BufferTopOffset);
    BufferTopOffset += rec_size;
    return true;
}

const UTL_CALFILE_REC* UTL_CALFILE::NextRecord ()
// This reads the next record of the file. If its at the the buffer, it will
// load more. Returns NULL at the end of the file.
{
	// Can't do this in write mode
    if (Mode == UTL_CALFILE_MODE_WRITE || 
    	Mode == UTL_CALFILE_MODE_WRITE_WITH_BACKUP)
	{
    	ReportError ("Cannot read a record in write mode");
    	return NULL;
    }

    // See if we are at the end of the buffer and need to load more:
    if (BufferTopOffset - BufferOffset > sizeof(uint32_t))
    {
    	// Now that we are here, we can see at least the size of the next 
        // record. Need to reload the buffer if the record is not loaded
        // in its entirety.
	    if (BufferOffset + *(uint32_t*)(Buffer + BufferOffset + 1) > 
    		BufferTopOffset)
    	{
        	// The record is not completely loaded. We need to read more.
    		uint32_t file_size = GetSize();
        	BufferOrigin += BufferOffset;
            BufferOffset = 0;
            BufferTopOffset = (file_size - BufferOrigin > BufferSize) ? 
            	BufferSize: file_size - BufferOrigin;
    		if (!ReadBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
		    {
    			ReportError ("Calfile reading error");
    			return NULL;
    		}
        }
    }
    else
    {
    	// Being here means that we are very close to the end of the buffer to
        // know what's coming next and we need to check if by any chance we
        // are at the actual end of the file. 
    	uint32_t file_size = GetSize();
    	if (file_size > BufferOrigin + BufferOffset)
        {
        	BufferOrigin += BufferOffset;
            BufferOffset = 0;
            BufferTopOffset = (file_size - BufferOrigin > BufferSize) ? 
            	BufferSize: file_size - BufferOrigin;
    		if (!ReadBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
		    {
    			ReportError ("Calfile reading error");
    			return NULL;
    		}
        }
        else
            return NULL; // no more to read
    }

	// Delete the previously read record:
	if (LastRec)
    	delete LastRec;
        
    // Create the record object:
    int type = *(uint8_t*)(Buffer + BufferOffset) & ~UTL_CALFILE_REC_VALID_BIT;
    switch (type)
    {
    	case UTL_CALFILE_REC_TYPE_SCOPE:
		    LastRec = new UTL_CALFILE_SCOPE_REC (Buffer + BufferOffset);
            
            // Record the offset of the first record in the scope so that we can
            // come back to search for records:
            CurrentScope++;
            if (ScopeOffsets.size() == CurrentScope)
            	ScopeOffsets.push_back(BufferOrigin + BufferOffset +
                					   LastRec->GetSize());
            else
            	ScopeOffsets[CurrentScope] = BufferOrigin + BufferOffset +
                					   LastRec->GetSize();
            break;
    	case UTL_CALFILE_REC_TYPE_SCOPE_END:
		    LastRec = new UTL_CALFILE_SCOPE_END_REC (Buffer + BufferOffset);    
            CurrentScope--;    
            break;
    	case UTL_CALFILE_REC_TYPE_DOUBLE:
		    LastRec = new UTL_CALFILE_DOUBLE_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_DOUBLE_ARRAY:
		    LastRec = new UTL_CALFILE_DOUBLE_ARRAY_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_FLOAT:
		    LastRec = new UTL_CALFILE_FLOAT_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_FLOAT_ARRAY:
		    LastRec = new UTL_CALFILE_FLOAT_ARRAY_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_UNSIGNED:
		    LastRec = new UTL_CALFILE_UNSIGNED_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_UNSIGNED_ARRAY:
		    LastRec = new UTL_CALFILE_UNSIGNED_ARRAY_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_INT:
		    LastRec = new UTL_CALFILE_INT_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_INT_ARRAY:
		    LastRec = new UTL_CALFILE_INT_ARRAY_REC (Buffer + BufferOffset);    
            break;
    	case UTL_CALFILE_REC_TYPE_STRING:
		    LastRec = new UTL_CALFILE_STRING_REC (Buffer + BufferOffset);    
            break;
        default:	// Unknown record type
		    LastRec = new UTL_CALFILE_REC (Buffer + BufferOffset);    
    }    

	// Move the buffer pointer to the next object:
    BufferOffset += LastRec->GetSize();
    return LastRec;
}

const UTL_CALFILE_REC* UTL_CALFILE::FindRecord(const char* name,
	UTL_CALFILE_SEARCH_MODE mode)
// This finds the given scope within the current scope.
{
	uint32_t search_offset = BufferOrigin + BufferOffset;
    uint32_t search_scope_number = CurrentScope;
    bool need_loop = (search_offset > ScopeOffsets[search_scope_number]) ? 
    				 true: false;
    const UTL_CALFILE_REC* rec;
    do
    {
    	rec = NextRecord();
        // Must go to the beginning of the scope if reached the end of the file:
        if (!rec)
        {
        	if (!need_loop) break;
            
            // Check if the beginning of the scope is in the buffer:
            if (ScopeOffsets[search_scope_number] >= BufferOrigin)
            	BufferOffset = ScopeOffsets[search_scope_number] - BufferOrigin;
            else
            {    
	        	BufferOrigin = ScopeOffsets[search_scope_number];
    	        BufferOffset = 0;
        	    BufferTopOffset = (GetSize() - BufferOrigin > BufferSize) ? 
            		BufferSize: GetSize() - BufferOrigin;
    			if (!ReadBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
		    	{
    				ReportError ("Calfile reading error");
    				return NULL;
    			}
            }    
            CurrentScope = search_scope_number;
            continue;
        } 
        	
            
        // Must go to the beginning of the scope if reached the end of the scope,
        // unless that's what we are looking for:
        UTL_CALFILE_REC_TYPE rec_type = rec->GetType();
        if (rec_type == UTL_CALFILE_REC_TYPE_SCOPE_END && 
        	search_scope_number == CurrentScope + 1)
        {
			if (mode == UTL_CALFILE_SEARCH_SCOPE_END)
            	return rec;
        	if (!need_loop) break;
            
            // Check if the beginning of the scope is in the buffer:
            if (ScopeOffsets[search_scope_number] >= BufferOrigin)
            	BufferOffset = ScopeOffsets[search_scope_number] - BufferOrigin;
            else
            {    
        		BufferOrigin = ScopeOffsets[search_scope_number];
            	BufferOffset = 0;
            	BufferTopOffset = (GetSize() - BufferOrigin > BufferSize) ? 
            		BufferSize: GetSize() - BufferOrigin;
    			if (!ReadBlock (BufferOrigin, BufferTopOffset, Buffer, StorageDetail))
		    	{
    				ReportError ("Calfile reading error");
    				return NULL;
    			}
            }    
            CurrentScope = search_scope_number;
            continue;
        } 

		// Return if this is our record. It needs to be in the scope we started
        // in and the name must match.
        if (!strcmp (rec->GetName(), name))
        	if ((mode == UTL_CALFILE_SEARCH_NO_SCOPE && 
                rec_type != UTL_CALFILE_REC_TYPE_SCOPE &&
                search_scope_number == CurrentScope) ||
            	(mode == UTL_CALFILE_SEARCH_SCOPE && 
                rec_type == UTL_CALFILE_REC_TYPE_SCOPE &&
                search_scope_number == CurrentScope - 1))
				return rec;

        // Bail out if we have looped around and reached the starting point
        // without finding the record:
    } while (search_offset != BufferOrigin + BufferOffset);
    
    return NULL;
}

bool UTL_CALFILE::WriteBlock (uint32_t offset, uint32_t size, const int8_t* data,
    						 void* storage_detail)
{
	if (fseek (File, offset, SEEK_SET))
    	return false; 
    return fwrite (data, 1, size, File) == size;
}
                             
bool UTL_CALFILE::ReadBlock  (uint32_t offset, uint32_t size, int8_t* data,
        					 void* storage_detail)
{
	if (fseek (File, offset, SEEK_SET))
    	return false; 
	return fread (data, 1, size, File) == size;
}                             
