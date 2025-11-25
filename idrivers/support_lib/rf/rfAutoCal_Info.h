#pragma once
//------------------------------------------------------------------------------------
// derived from rf_lb_info.h 2018-04-26 jfulco
//------------------------------------------------------------------------------------
#include "rf_lb_main.h"

namespace RFS
{
    /// Reads and writes the LB_Info.txt file from the autocal fixture flash.
    /** This file contains the following type of information:
        - Board serial number
        - Calibration date and due date
        - Dates of replacement of worn-out components - switches and connectors   
        - Last insertion date/time and insertion count
        - Switch counts (not for manual loadboards)
        - Serial numbers for the power sensors (1 for manual, 2 for autocals)
    */    
    class AutoCal_Info : public LB_INFO {
        void _forceCompileErrorIfNotDefined() {}
    public:
        AutoCal_Info(); /// Constructor. The actual read happens in Open
        ~AutoCal_Info();
        bool Close(); /// Updates the file if any values have been changed
        bool Open(const std::string& path); /// Loads the file and builds a map for accessing the values
        bool Backup(); /// Produces a backup file
        void Dump();   /// Prints the content of the loaded structures

        /// Returns the value for the given key or an empty string if the is key not found.
        const std::string& Get(const std::string& key);

        /// Reads the file and returns true on success.
        //   It uses the creation date/time of /dev/nrpz0 to determine the insertion
        //   time and update the insertion count if that time differs from the one in the file. 
        bool Read();
        /// Sets the value for an existing key. Returns false if the key is not found.
        bool Set(const std::string& key, const std::string& value);

        /// Writes the content into the file if anything has changed and if the backup is successful.
        bool Write();

        AutoCal_Info(const AutoCal_Info&) = delete; // No copies
        AutoCal_Info &operator=(const AutoCal_Info&) = delete; // No assignment

    private:
        std::string _path; /// Path to the info file
        bool _updated;      /// A flag indicating if values have been updated since the last Open
        std::map<std::string,int> _keys; /// Map of value keys and line nimbers
      
        /// An array of lines with key/value strings
        /** For keys where the value is on the next line, this reflects the file such
            that there will be one item that has a key and an empty value and another
            that has an empty key and a value. The _keys map points to the line with the value. */    
        typedef std::pair<std::string,std::string> line_pair;
        std::vector<line_pair> _lines;
    };
};
