///////////////////////////////////////////////////////////////////
//Name:          ModDemodRecorder.h
//Purpose:       Calibration Frequency Recorder for ModDemodLib
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0          Nov 11, 2014    Created
//
///////////////////////////////////////////////////////////////////
#pragma once

#include <vector>
#include <ctime>
#include <string>

namespace UTL {
    namespace APPS {

        class CalPoint
        {
        public:
             CalPoint();
             ~CalPoint();
                
             bool operator== (CalPoint &cpoint1 );
            
             void SetParams(const double &rfFreq, const std::string &pinName,  const unsigned &validityPeriodDays);
                
             bool IsExpired();
                
             double GetRfFreq();
             std::string GetPinName();
             time_t GetExpireTime(){return(m_expiresTimeStamp);};
            //    unsigned GetGenAwgId();
            
            void Print();
            
            int Write(std::string &stringToWrite);  //write the calpoint to a string that can be later written to file, printed,etc
            int Read(std::string &stringToRead);    //read the calpoint from a string
                
            
        private:
            time_t m_initialTimeStamp;
            time_t m_expiresTimeStamp;
            double m_rfFrequency;
            std::string m_rfPinName;
            //unsigned m_resolvedGenAwgId;
            std::vector<std::string> splitString(const std::string &st );
            std::string  DoubleToString(const double &value);
            std::string  UnsignedToString(const unsigned &value);
            double       StringToDouble( const char *string_val);
            unsigned long StringToUnsignedLong(const char *string_val);
        };
        
        
        class CalFreqRecorder
        {
        public:
            CalFreqRecorder();
            ~CalFreqRecorder();
                
            void SetFilePath(std::string filePathName){m_recorderPath = filePathName;};
                 
            int ReadFreqFile();
            int WriteFreqFile();
            
            void SetCalPointExpirationPeriod(const unsigned &days);
            void AddCalPoint(const double &rfFreq, const std::string &pinName );
            void AddCalPoint(CalPoint &calpoint );
                 
            int ReadCalPoint(const int &index, CalPoint &point);
            int GetNumCalpoints(){return(m_CalPoints.size());};
            
            void ClearCalPoints(){m_CalPoints.clear();};
                
            void PrintCalPoints();
        private:
            std::vector<CalPoint> m_CalPoints;
            unsigned m_expirePeriodDays;
            std::string m_idString;
                
            std::string    m_recorderPath;
        };
    }; // namespace APPS
};     // namespace UTL
        
