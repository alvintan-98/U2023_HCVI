#pragma once
// ***************************************************************************** 
// phx_event_folder_manager.h
// ***************************************************************************** 

#include <vector>
#include <stack>
#include <string>

namespace LTXC {
  namespace Core {
    class EventFolder;
    class Resource;
  }

    class PhxEventFolderMgr
    {
        public:
            enum EventFolderType {
                GlobalEvents,
                GlobalFail,
                PerSiteFail,
                SysDefault
            };
            enum EventFolderSlot {
                MainEvents,
                FailEvents,
                NumEventSlots
            };
            ~PhxEventFolderMgr() noexcept(false);
    
            static PhxEventFolderMgr* Instance(); 
    
            bool CreateSysEvtFolder(int digSetupId);
            bool RegisterSysEvtFolder(int digSetupId);
            bool UnregisterSysEvtFolder(int digSetupId);
            LTXC::Core::EventFolder const *registerDiagEventFolder(const char *folderName = 0);
            void unregisterDiagEventFolder();
            bool SetFolderFailType(EventFolderType type);
            bool EnableSysEvtFolder(int digSetupId);
            void ClearSysEvtFolderStacks();
            void ClearDiagEvtFolderStacks();
            bool UnregisterCurrentSyncTableFolder();
            const char * GetSysEvtFolderName();
    
        private:
            PhxEventFolderMgr() : _defaultSysEvtFolder(NULL), diagEventFolder(0)
              {} // singleton and no copies
            PhxEventFolderMgr(const PhxEventFolderMgr &);
            PhxEventFolderMgr & operator=(const PhxEventFolderMgr &);
    
            typedef std::vector<std::pair<std::vector<Core::EventFolder *>, int> > EventFoldersByDigSetupId;
            EventFoldersByDigSetupId _sysEvtFoldersByDigSetupId;
    
            typedef std::stack<std::pair<std::vector<Core::EventFolder *>, int> > EventFolderStack;
            typedef std::vector<EventFolderStack *> EventFolderStackBySectionId;
            EventFolderStackBySectionId _activeFolderStacks;
    
            Core::EventFolder* CreateSysEvtFolder(const char* name, const Core::Resource& digRsrcs, EventFolderType type = SysDefault, bool is_mtd = false);
            EventFolderStack& GetSectionFolderStack(int sectionNum);
    
            Core::EventFolder* _defaultSysEvtFolder;
            Core::EventFolder const * diagEventFolder;
            std::string _sysEvtFolderName;
    };
};		// namespace LTXC
