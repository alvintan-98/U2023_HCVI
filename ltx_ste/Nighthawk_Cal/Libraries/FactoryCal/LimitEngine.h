///////////////////////////////////////////////////////////////////
//Name:          LimitEngine.h
//Purpose:       Nighthawk Calibration Limit File Management
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct 22, 2013   Created          JPK
///////////////////////////////////////////////////////////////////


#pragma once
#ifndef _LIMIT_ENGINE_H_
#define _LIMIT_ENGINE_H_

#include <string>
#include <vector>
#include <map>

typedef struct
{
    double high;
    double low;
}LimitPair;
    
class LimitFileParser
{
    public:
        LimitFileParser();
        LimitFileParser(std::string filename);
        ~LimitFileParser();
        
        void SetFilename(std::string &filename){m_filename = filename;};
        int Parse();

        int GetNumTokenLists(){return(m_tokenStore.size());};
        std::vector<double> GetTokensAtIndex(const int &idx);
        
        void ClearTokenStore(){m_tokenStore.clear();};
        

    private:
       std::string m_filename;
       std::vector<std::string> split_string(const std::string &st );
       double string_to_double( const char *string_val);

       std::vector<std::vector<double> > m_tokenStore;
};

class GenericLimits: public LimitFileParser
{
    public:
        GenericLimits();
        GenericLimits(std::string filename):LimitFileParser(filename){};

        ~GenericLimits();
        
        void ClearLimitMap();

        virtual int LoadLimits();
        virtual int LoadLimits(std::string filename);

        virtual LimitPair GetLimits(const double &dblKeyValue);
        
    private:
        std::map<double, LimitPair> m_dblToLimitMap;

};


//These are just here in case I want to modify how the limits are handled for the various sections of calibration
class ReceiverPathLimits: public GenericLimits     
{
    public:
        ReceiverPathLimits();
        ReceiverPathLimits(std::string filename):GenericLimits(filename){};

        ~ReceiverPathLimits();
        
};

class ReceiverIfDsaLimits: public GenericLimits     
{
    public:
        ReceiverIfDsaLimits();
        ReceiverIfDsaLimits(std::string filename):GenericLimits(filename){};

        ~ReceiverIfDsaLimits();
        
};

class SourcePathLimits: public LimitFileParser
{
    public:
        SourcePathLimits();
        SourcePathLimits(std::string filename):LimitFileParser(filename){};

        ~SourcePathLimits();
        
        void ClearLimits();
        
        
        virtual int LoadLimits();
        virtual int LoadLimits(std::string filename);
        
        virtual LimitPair GetLimits(const double &dblFreqValue, const double &dblAttenValue);

        
        
        private:
            std::map<double, std::map<double, LimitPair> > m_FreqToAttenToLimitMap;

};

 











#endif
