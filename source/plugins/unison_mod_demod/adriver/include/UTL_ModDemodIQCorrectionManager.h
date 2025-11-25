///////////////////////////////////////////////////////////////////
//Name:          UTL_ModDemodIQCorrection.h
//Purpose:       IQ Correction Manager
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep 30, 2014   Created
///////////////////////////////////////////////////////////////////
#pragma once

#ifndef _MD_IQ_CORR_MAN_H_
#define _MD_IQ_CORR_MAN_H_

#include <string>
#include <list>
#include <stdio.h>

namespace UTL {
    namespace APPS {

        //class IqCorrector;

        class IqCorrectorEntry
        {
        public:
            std::string implementationName;
            bool dirtyLibrary;

        };


        class IqCorrectorManager
        {
        public:
            static IqCorrectorManager* getInstance();
        
            int          RequestIqCorrectorStorage();
            bool         isDirty(const int& libIndex);
            //void DeleteIqCorrector(const int &index);
            void         MarkDirty(std::string implementationName);
            void         MarkClean(std::string implementationName, const int &libIndex);
     
        private:
            IqCorrectorManager(){
                m_IqCorrectorEntries.clear();
            };
            IqCorrectorManager(IqCorrectorManager const&);
            IqCorrectorManager &operator=(IqCorrectorManager const&);
            static IqCorrectorManager *m_iqmInstance;
        
            std::list<IqCorrectorEntry> m_IqCorrectorEntries;
        };
    }; // namespace APPS
};     // namespace UTL

#endif
