#pragma once
#include <wx/stc/stc.h>
#include <string>
#include <memory>
#include <mutex>
#include <set>
#include <vector>
#include <atomic>

class IdeFrame;
class ewView;

namespace stgcore { namespace LSP {
    struct LSPCompletionItem;
    struct LSPSignatureItem;
    struct FileLocation;
    class GuiImpl;

    struct LSPOptions
    {
        bool disableEverything; // Disables everything - no calls to LSPInterface will be made
        bool enable; // only appears to toggle code completion
        bool enableToolTips;
        int  toolTipDelay;
        bool completeOnlyOnKeyCode;
        bool enableListTips; // don't see this doing much (working??) in GP implementation
        int  completionKeyCode;
        int  completionKeyFlags;
        bool parseIncludeFiles; // don't know what this should do
        LSPOptions();
    };

    class LSPManager
    {
    public:
        LSPManager(wxStyledTextCtrl* win);
        ~LSPManager();

        void SendCompletionRequest(int position);
        void SendHoverRequest(int position);
        void SendSignatureHelpRequest(int position, bool queueCompleteOnFail = false);
        void SendSymbolInfoRequest(int position, int command, std::string filename = "");
        void SendDefinitionRequestt(int position, int cmd, std::string filename = "");

        void FlushNotificationEvents();
        bool Load(const wxString& filename);
        bool Save(const wxString& filename);
        void Close();
        bool LineHasInclude(int pos);

        void OnCommand(wxCommandEvent& event);
        void OnChange(wxStyledTextEvent& event);
        void UpdateGui();
        void ReadConfig(IdeFrame* frame, ewView* viewx);

        void InterfaceAddSelectedText();
        void InterfaceAddText(wxString selTxt);
        void InterfaceAddSelectedArg();
        bool InterfaceHandleKeyDownEvents(wxKeyEvent& event);
        void SetUserSignatureHelp(const int& index);

        std::unique_ptr<GuiImpl>& GetGui() { return m_lspGui; }

        void                TryObjectName(int position);
        static FileLocation GetFileLoc(void* data);
        static const char*  GetErrorMessage(int id);
        std::set<std::string> GetEnumList(const std::string& paramType);

        LSPOptions lspOptions;

        static bool IsIndexing();
        static void SetIndexing(bool value);

    private:
        static std::atomic<bool> indexing;

        wxStyledTextCtrl* m_win;

        wxTimer                        m_lspUpdateNotificationTimer; ///< Timer to holdoff on sending change notifications to the languageServer
        bool                           m_notificationRequired;
        std::vector<LSPCompletionItem> completionItems;
        std::vector<LSPSignatureItem>  signatureHelpItems;
        int                            m_documentVersion;
        std::string                    m_documentName;
        std::unique_ptr<GuiImpl>       m_lspGui;
        std::mutex                     m_lspMutex; // protect the above structures
        int                            m_lastSignaturePosition;
        bool                           m_queueCompleteOnSigFail;
        int                            activeSignature;
        std::string                    lastUserSignature;
        int                            activeSignatureParam;
        bool                           m_needToUpdateGui;

        bool OpenWebHelp(const std::string& info, int pos, long cmd);
        void CheckEnumList(const FuncSignatures& signatures);
        std::pair<int,int> GetLineColumnFromPos(const int position);
    };
}
}
