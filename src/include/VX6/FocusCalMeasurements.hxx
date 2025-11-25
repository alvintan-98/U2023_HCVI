////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Peter Reiter
// Module: FocusCalMeasurements.hxx
// Created: Jan 16, 2004
// Description:
//
// History:
//            040507  -mpb- SPR 86636  - Add LV and XOR measurement types.
//            040923  -mpb- SPR 84066  - Add include for VX6.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(FOCUSCALMEASUREMENTS_HXX)
#define FOCUSCALMEASUREMENTS_HXX

#if !defined(TIMECALDEFS_HXX)
#include <timecal_Defs.hxx>
#endif

#if !defined(EV_IOSTREAMS_HXX)
#endif

const char* ev_GetBuildId();

const int DRIVE_MARKER_COUNT = 4;
const int FLG_MUX  = 0x1;
const int FLG_DIFF = 0x2;
const int FLG_LV   = 0x4;
const int FLG_XOR  = 0x8;
const int FLG_IO_VTT  = 0x10;
const char *modeNames[] = { "DVH", "DVL", "ONH", "ONL", "", "", "OFFH", "OFFL" };

class FocusCalMeasurement;
class FocusCalMeasurement
{
   public:
      int flags;              // flags (Muxed, Differential)
      double level;           // level at which to measure
      double start_level;     // starting level of the voltage swing
      double search_result;   // the measurement
      int version;            // Revision level, used to track when to update measurements
      FocusCalMeasurement *next;
      
      FocusCalMeasurement() : flags(0), level(TR_NO_FLOAT), start_level(TR_NO_FLOAT), search_result(TR_NO_FLOAT), next(NULL), version(0) {};
      ~FocusCalMeasurement() {};
      FocusCalMeasurement(FocusCalMeasurement &val) : flags(val.flags), level(val.level), start_level(val.start_level), search_result(val.search_result), next(val.next), version(val.version) {};
      FocusCalMeasurement(int version_arg, int flags_arg, double level_arg, double start_level_arg, double search_result_arg) : version(version_arg), flags(flags_arg), level(level_arg), start_level(start_level_arg), search_result(search_result_arg), next(NULL) {};
      void set (int version_arg, int flags_arg, double level_arg, double start_level_arg, double search_result_arg) { version = version_arg, flags = flags_arg; level = level_arg; start_level = start_level_arg, search_result = search_result_arg; };
      double getMeasurement () { return (search_result); };
      void set_next (FocusCalMeasurement *val) { next = val; };
      FocusCalMeasurement &operator= (FocusCalMeasurement &val) { version = val.version; flags = val.flags; level = val.level; start_level = val.start_level, search_result = val.search_result; return *this;}
      boolean operator== (FocusCalMeasurement &val) { return ((version == val.version) && (flags == val.flags) && ((int)(level*100+.5) == (int)(val.level*100+.5)) && ((int)(start_level*100+.5) == (int)(val.start_level*100+.5))); } // rounded values to deal with floating point roundoff error
      boolean sameMeasurement (FocusCalMeasurement &val) { return ((flags == val.flags) && ((int)(level*100+.5) == (int)(val.level*100+.5)) && ((int)(start_level*100+.5) == (int)(val.start_level*100+.5))); } // rounded values to deal with floating point roundoff error
};

class FocusCalMeasurementTable
{
   public:
      bool modifiedFlag;
      time_t sys_cal_timestamp; // timestamp of the system cal file associated with this file

      FocusCalMeasurement *table[PINS_PER_TPA][EVc_MAX_DRIVE_SEARCH_INDEX][DRIVE_MARKER_COUNT];
      
      FocusCalMeasurementTable(time_t sys_cal_timestamp_arg)
      {
         modifiedFlag = FALSE;
         sys_cal_timestamp = sys_cal_timestamp_arg;
         for (int chan_idx = 0; chan_idx < PINS_PER_TPA; chan_idx++)
            for (int search_idx = 0; search_idx < EVc_MAX_DRIVE_SEARCH_INDEX; search_idx++)
               for (int mkr_idx = 0; mkr_idx < DRIVE_MARKER_COUNT; mkr_idx++)
                  table[chan_idx][search_idx][mkr_idx] = NULL;
      };
      ~FocusCalMeasurementTable()
      {
         for (int chan_idx = 0; chan_idx < PINS_PER_TPA; chan_idx++)
            for (int search_idx = 0; search_idx < EVc_MAX_DRIVE_SEARCH_INDEX; search_idx++)
               for (int mkr_idx = 0; mkr_idx < DRIVE_MARKER_COUNT; mkr_idx++)
               {
                  FocusCalMeasurement *ptr = table[chan_idx][search_idx][mkr_idx];
                  while (ptr != NULL)
                  {
                     FocusCalMeasurement *ptr_sav = ptr;
                     ptr = ptr->next;
                     delete ptr_sav;
                  }
               }
      };
      bool getModified() { return modifiedFlag; };
      void setModfifed(bool flag) { modifiedFlag = flag; };
      void add (int pin, int search_type, int marker, FocusCalMeasurement &val)
      {
         if (table[pin][search_type][marker] == NULL) {// empty list, start it
            table[pin][search_type][marker] = new FocusCalMeasurement(val);
            modifiedFlag = TRUE;
         }
         else
         {
            FocusCalMeasurement* ptr = table[pin][search_type][marker];
            while (ptr != NULL) {
               if (ptr->sameMeasurement(val))      // it exists, replace it
               {
                  *ptr = val;
                  modifiedFlag = TRUE;
                  return;
               }
               if (ptr->next == NULL) // end of the list, add this on
               {
                  ptr->next = new FocusCalMeasurement(val);
                  modifiedFlag = TRUE;
                  return;
               }
               ptr = ptr->next;
            }
         }
      };
      void add (int pin, int search_type, int marker, int version, int flags, double level, double start_level, double search_result)
      {
         FocusCalMeasurement val(version, flags, level, start_level, search_result);
         add (pin, search_type, marker, val);
      };
      double get (int pin, int search_type, int marker, int version, int flags, double level, double start_level)
      {
         FocusCalMeasurement* ptr = table[pin][search_type][marker];
         FocusCalMeasurement empty(version, flags, level, start_level, TR_NO_FLOAT);
         while (ptr != NULL)
         {
            if (*ptr ==  empty) {
               return ptr->getMeasurement();
            }
            ptr = ptr->next;
         }
         return TR_NO_FLOAT;
      };
      void remove (int pin, int search_type, int marker, int version, int flags, double level, double start_level)
      {
         FocusCalMeasurement* ptr = table[pin][search_type][marker];
         FocusCalMeasurement empty(version, flags, level, start_level, TR_NO_FLOAT);

         if (ptr == NULL)
            return;
         
         while (ptr->next != NULL)
         {
            if (*(ptr->next) == empty) {
               FocusCalMeasurement *ptr_sav = ptr->next;
               ptr->next = ptr->next->next;
               delete ptr_sav;
               modifiedFlag = TRUE;
               return;
            }
            ptr = ptr->next;
         }
      };
      friend std::ostream &operator<< (std::ostream &out, FocusCalMeasurementTable &table);
      friend class FocusCalMeasurementTableIter;
};

class FocusCalMeasurementTableIter {
   public:
      FocusCalMeasurementTable *table;
      int current_channel;
      int current_search;
      int current_marker;
      FocusCalMeasurement *current_measurement;

      FocusCalMeasurementTableIter (FocusCalMeasurementTable &table_arg) {
         table = &table_arg;
         current_channel = 0;
         current_search = 0;
         current_marker = -1;
         current_measurement = NULL;
      }
      boolean next (int &channel, int &search, int &marker, int &version, int &flags, double &level, double &start_level, double &result)
      {
         if (current_measurement != NULL)
         {
            current_measurement = current_measurement->next;
         }
         while (current_measurement == NULL)
         {
            current_marker++;
            if (current_marker == DRIVE_MARKER_COUNT)
            {
               current_marker = 0;
               current_search++;
            }
            if (current_search == EVc_MAX_DRIVE_SEARCH_INDEX)
            {
               current_search = 0;
               current_channel++;
            }
            if (current_channel == PINS_PER_TPA)
            {
               return FALSE;
            }
            current_measurement = table->table[current_channel][current_search][current_marker];
         }
         channel = current_channel;
         search = current_search;
         marker = current_marker;
         version = current_measurement->version;
         flags = current_measurement->flags;
         level = current_measurement->level;
         start_level = current_measurement->start_level;
         result = current_measurement->search_result;
         return TRUE;         
      }
};

std::ostream &operator<< (std::ostream &out, FocusCalMeasurementTable &table)
{
   char tb[32];
   FocusCalMeasurementTableIter iter(table);
   int channel, search, marker, flags, version;
   double level, start_level, search_result;
   time_t currentTime;
   time (&currentTime);

   // First write header
   out << "/*------------------------------------------------------------------*/" << std::endl;
   out << "/* Fusion FOCUS CAL MEASUREMENTS FILE                               */" << std::endl;
   out << "/*------------------------------------------------------------------*/" << std::endl;
   out << "/*****  Input file name: FocusCalMeasurements                       */" << std::endl;
   out << "/*------------------------------------------------------------------*/" << std::endl;
   out << "/*****  BuildId: " <<  EV_NS(ev_GetBuildId()) << std::endl;
   out << "/*------------------------------------------------------------------*/" << std::endl;
   out << "/*" << std::endl;
   out << "/*             Last update" << std::endl;
   out << "/*              " << EV_NS(ctime_r(&currentTime, tb));
   out << "/*" << std::endl;
   out << "/*------------------------------------------------------------------*/" << std::endl;
   out << std::endl;
   out << "File Revision 1.0" << std::endl;
   out << "System Cal timestamp: " << table.sys_cal_timestamp << std::endl;
   out << std::endl;
   // iterate over contents of focus cal measurement table
   while (iter.next (channel, search, marker, version, flags, level, start_level, search_result))
   {
      out << "CH" << channel
          << " MODE=" << modeNames[search]
          << " MKR=" << marker+1 // we usually number markers from 1-4 instead of the 0-3, so add 1
          << ((flags & FLG_MUX) ? " MUX":"")
          << ((flags & FLG_DIFF) ? " DIFF" : "")
          << ((flags & FLG_LV) ? " LV":"")
          << ((flags & FLG_XOR) ? " XOR":"")
          << ((flags & FLG_IO_VTT) ? " VTT":"")
          << " LVL=" << std::setprecision(5) << level
          << " VAL=" << std::setprecision(5) << search_result 
          << " STL=" << std::setprecision(5) << start_level
          << std::endl;
   }
   table.modifiedFlag = FALSE;
   return out;
}

std::istream &operator>> (std::istream &in, FocusCalMeasurementTable &table)
{
//Example line with max number of fields
//0    1        2     3   4    5  6   7           8              9
//CH17 MODE=DVH MKR=2 MUX DIFF LV XOR LVL=0.50022 VAL=1.6841e-08 STL=0.0
   const int MAX_IDX = 10;
   time_t timestamp;
   char lineString[256];	// line buffer
   char fields[MAX_IDX][256];
   do {
      int channel=-1;
      int search=-1;
      int marker=-1;
      int flags=0;
      tr_float_t level=TR_NO_FLOAT;
      tr_float_t start_level = TR_NO_FLOAT;
      tr_float_t value=TR_NO_FLOAT;
      for (int field_idx = 0; field_idx < MAX_IDX; field_idx++) 
         memset (fields[field_idx], 0, 256);

      // get a line of the file
      in.getline(lineString, 256);	      // get next 

      sscanf (lineString, "%s %s %s %s %s %s %s %s %s %s",
              fields[0], fields[1], fields[2], fields[3], fields[4], fields[5], fields[6], fields[7], fields[8], fields[9]);
      if (!strncmp (fields[0], "System", 6) && !strncmp (fields[1], "Cal", 3) && !strncmp (fields[2], "timestamp:", 10))
      {
         sscanf (fields[3], "%ld", &timestamp);
         if (timestamp != table.sys_cal_timestamp) {
            printf ("Measurement file timestamp does not match system cal timestamp\n");
            return in;
         }
      }
      if (!strncmp (fields[0], "CH", 2))
      {
         for (int field_idx = 0; field_idx < MAX_IDX; field_idx++) 
         {
            if (!strlen (fields[field_idx])) continue;
            if (!strncmp (fields[field_idx], "CH", 2)) sscanf (fields[field_idx], "CH%d", &channel);
            if (!strncmp (fields[field_idx], "MODE=", 5)) {
               for (int modeCnt = 0; modeCnt < EVc_MAX_DRIVE_SEARCH_INDEX; modeCnt++)
                  if (!strcmp (fields[field_idx]+5, modeNames[modeCnt]))
                     search = modeCnt;
            }
            if (!strncmp (fields[field_idx], "MKR=", 4)) {
               sscanf (fields[field_idx], "MKR=%d", &marker);
               marker--; // change marker from being from 1-4 to being from 0-3 to use as an index value.
            }
            if      (!strncmp (fields[field_idx], "LVL=", 4)) sscanf (fields[field_idx], "LVL=%f", &level);
            else if (!strncmp (fields[field_idx], "STL=", 4)) sscanf (fields[field_idx], "STL=%f", &start_level);
            else if (!strncmp (fields[field_idx], "MUX", 3))  flags |= FLG_MUX;    //MUX mode
            else if (!strncmp (fields[field_idx], "DIFF", 4)) flags |= FLG_DIFF;  //Differential mode
            else if (!strncmp (fields[field_idx], "LV", 2))   flags |= FLG_LV;      //Low Voltage mode
            else if (!strncmp (fields[field_idx], "XOR", 3))  flags |= FLG_XOR;    //XOR mode
            else if (!strncmp (fields[field_idx], "VTT", 3))  flags |= FLG_IO_VTT; //VTT IO mode
            else if (!strncmp (fields[field_idx], "VAL=", 4)) sscanf (fields[field_idx], "VAL=%f", &value);
         }
         if ((channel < 0) || (search < 0) || (marker < 0) || (level == TR_NO_FLOAT) || (value == TR_NO_FLOAT))
         {
            printf ("Error in Focus Cal Measurements file: %s\n", lineString);
            if (channel < 0)
               printf("Bad channel number of %d\n", channel);
            if (search < 0)
               printf("Bad search number of %d\n", search);
            if (marker < 0)
               printf("Bad marker number of %d\n", marker);
            if (level == TR_NO_FLOAT)
               printf("Bad level of %f\n", level);
            if (value == TR_NO_FLOAT)
               printf("Bad search value of %f\n", value);
         }
         else
         {
            table.add (channel, search, marker, 0, flags, level, start_level, value);
         }
      }
   } while (!in.eof());
   return in;
}

FocusCalMeasurementTable *focusCalMeasurementTable;

#endif

