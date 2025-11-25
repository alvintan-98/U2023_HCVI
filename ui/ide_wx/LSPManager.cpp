#include <wx/accel.h>
#include "IdeIds.h"
#include "lsp/LSPInterface.h"
#include "IdeFrame.h"
#include "LSPSharedObjects.h"
#include "LSPGuiImpl.h"
#include "LSPManager.h"
#include "encryption/EncryptionInterface.h"

using namespace stgcore::LSP;
using namespace std;

namespace {
    const std::map<CompletionItemKind, GPElemType> LSPToGPItemTypeMap = {
        // { Text, },
        {CompletionItemKind::Method, LM_MEMB_PUBLIC_FUNC},
        {CompletionItemKind::Function, LM_GLB_FUNC},
        {CompletionItemKind::Constructor, LM_LOC_FUNC},
        {CompletionItemKind::Field, LM_MEMB_PUBLIC_VAR},
        {CompletionItemKind::Variable, LM_LOC_VAR},
        {CompletionItemKind::Class, LM_CLASS},
        // { CompletionItemKind::Interface, },
        // { CompletionItemKind::Module, },
        // { CompletionItemKind::Property, },
        // { CompletionItemKind::Unit, },
        // { CompletionItemKind::Value, },
        {CompletionItemKind::Enum, LM_ENUM},
        // { CompletionItemKind::Keyword, },
        // { CompletionItemKind::Snippet, },
        // { CompletionItemKind::Color, },
        // { CompletionItemKind::File, },
        // { CompletionItemKind::Reference, },
        // { CompletionItemKind::Folder, },
        {CompletionItemKind::EnumMember, LM_ENUM},
        // { CompletionItemKind::Constant, },
        {CompletionItemKind::Struct, LM_STRUCT},
        // { CompletionItemKind::Event, },
        // { CompletionItemKind::Operator, },
        // { CompletionItemKind::TypeParameter }
    };

    FileLocation* buildFileLoc(const FileLocation& fileloc)
    {
        return new FileLocation(fileloc);
    }


    std::mutex            activeManagerMutex;
    std::set<LSPManager*> activeManagers;
}

LSPOptions::LSPOptions()
    : disableEverything(false)
    , enable(true)
    , enableToolTips(true)
    , toolTipDelay(300)
    , completeOnlyOnKeyCode(false)
    , enableListTips(true)
    , completionKeyCode(' ')
    , completionKeyFlags(wxACCEL_CTRL)
    , parseIncludeFiles(true)
{
}

LSPManager::LSPManager(wxStyledTextCtrl* win)
    : m_win(win)
    , m_lspUpdateNotificationTimer(win, IDE_UPDATENOTIFICATIONTIMER)
    , m_notificationRequired(false)
    , m_documentVersion(0)
    , m_lspGui(new GuiImpl(win, this))
    , m_lastSignaturePosition(0)
    , m_queueCompleteOnSigFail(false)
    , activeSignature(0)
    , activeSignatureParam(0)
    , m_needToUpdateGui(false)
{
    lock_guard<mutex> amm(activeManagerMutex);
    activeManagers.emplace(this);

    

}

LSPManager::~LSPManager()
{
    lock_guard<mutex> amm(activeManagerMutex);
    activeManagers.erase(this);
}


std::pair<int, int> LSPManager::GetLineColumnFromPos(const int position)
{
    std::pair<int, int> ret;
    ret.first = m_win->LineFromPosition(position);
    // GetColumn expands tabs out to TabWidth for screen spacing, but the LSP treats them as one char
    // so don't use it and use PositionFromLine instead
    ret.second = position - m_win->PositionFromLine(ret.first); //m_win->GetColumn(position);
    return ret;
}

void LSPManager::SendCompletionRequest(int position)
{
    if (lspOptions.disableEverything)
        return;

    int line, column;
    std::tie(line, column) = GetLineColumnFromPos(position);
    FlushNotificationEvents();

    {
        LSPInterface::instance().CompletionRequest(m_documentName, line, column, [this](const std::vector<LSPCompletionItem>& items) {
            // check that 'this' is still an active manager and hasn't been deleted
            {
                lock_guard<mutex> amm(activeManagerMutex);
                auto              it = activeManagers.find(this);
                if (it == activeManagers.end())
                    return;
            }
            // being explicit about what uses 'this' below
            {
                lock_guard<mutex> l(this->m_lspMutex);
                this->completionItems = items;
            }
            wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_STC_SHOW_SELECTION_LIST);
            this->m_win->GetEventHandler()->AddPendingEvent(event);
        });
    }
}

void LSPManager::SendHoverRequest(int position)
{
    if (lspOptions.disableEverything)
        return;

    if (position != wxSTC_INVALID_POSITION)
    {
        int line, column;
        std::tie(line, column) = GetLineColumnFromPos(position);
        FlushNotificationEvents();
        LSPInterface::instance().HoverRequest(m_documentName, line, column, [this, position](const std::string& tooltip) {
            wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_STC_SHOW_TOOLTIP);
            event.SetInt(position);
            event.SetString(tooltip.c_str());
            // check that 'this' is still an active manager and hasn't been deleted
            {
                lock_guard<mutex> amm(activeManagerMutex);
                auto              it = activeManagers.find(this);
                if (it == activeManagers.end())
                    return;
            }
            // being explicit about what uses 'this' below
            this->m_win->GetEventHandler()->AddPendingEvent(event);
        });
    }
}

void LSPManager::SendSignatureHelpRequest(int position, bool queueCompleteOnFail)
{
    if (lspOptions.disableEverything)
        return;

    int line, column;
    std::tie(line, column)   = GetLineColumnFromPos(position);
    m_lastSignaturePosition  = position;
    m_queueCompleteOnSigFail = queueCompleteOnFail;
    FlushNotificationEvents();
    LSPInterface::instance().SignatureHelpRequest(
        m_documentName, line, column,
        [this](const std::vector<LSP::LSPSignatureItem>& items, int activeitem, int activeparam) {
            // check that 'this' is still an active manager and hasn't been deleted
            {
                lock_guard<mutex> amm(activeManagerMutex);
                auto              it = activeManagers.find(this);
                if (it == activeManagers.end())
                    return;
            }
            // being explicit about what uses 'this' below
            {
                lock_guard<mutex> l(this->m_lspMutex);
                this->signatureHelpItems   = items;
                this->activeSignature      = activeitem;
                this->activeSignatureParam = activeparam;
            }
            wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_STC_SHOW_ARGS_LIST);
            this->m_win->GetEventHandler()->AddPendingEvent(event);
        });
}

void LSPManager::SendSymbolInfoRequest(int pos, int command, std::string filename)
{
    if (lspOptions.disableEverything)
        return;

    int line, column;
    std::tie(line, column) = GetLineColumnFromPos(pos);
    LSPInterface::instance().SymbolInfoRequest(
        (filename.empty() ? m_documentName : filename), line, column,
        [this, pos, command](const std::string& name, const std::string& container) {
            wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_STC_SYMBOL_INFO);
            event.SetInt(pos);
            event.SetExtraLong(command);
            event.SetString(name.empty() ? name : name + " " + container);
            // check that 'this' is still an active manager and hasn't been deleted
            {
                lock_guard<mutex> amm(activeManagerMutex);
                auto              it = activeManagers.find(this);
                if (it == activeManagers.end())
                    return;
            }
            // being explicit about what uses 'this' below
            this->m_win->GetEventHandler()->AddPendingEvent(event);
        });
}

void LSPManager::SendDefinitionRequestt(int pos, int cmd, std::string filename)
{
    if (lspOptions.disableEverything)
        return;

    int line, column;
    std::tie(line, column) = GetLineColumnFromPos(pos);
    LSPInterface::instance().DefinitionRequest(
        (filename.empty() ? m_documentName : filename), line, column, [this, pos, cmd](const FileLocation& fileloc) {
            wxCommandEvent cevent(wxEVT_COMMAND_TEXT_UPDATED, cmd);
            cevent.SetInt(pos);
            cevent.SetClientData(buildFileLoc(fileloc));
            // check that 'this' is still an active manager and hasn't been deleted
            {
                lock_guard<mutex> amm(activeManagerMutex);
                auto              it = activeManagers.find(this);
                if (it == activeManagers.end())
                    return;
            }
            // being explicit about what uses 'this' below
            this->m_win->GetEventHandler()->AddPendingEvent(cevent);
        });
}

void LSPManager::FlushNotificationEvents()
{
    if (m_notificationRequired)
    {
        if (!lspOptions.disableEverything)
            LSPInterface::instance().ChangeTextDocumentNotification(m_documentName, ++m_documentVersion, m_win->GetText().mb_str());
        m_notificationRequired = false;
    }
}

bool LSPManager::Load(const wxString& filename)
{
    m_documentName = filename.mb_str();
    try 
    {
      auto strm = stgcore::Encryption::CreateIStream(m_documentName, stgcore::Encryption::StreamKey::CPPSource); // eventually use CPPSource
      if (!strm || !*strm) // strm is a pointer, check that it's okay and the istream is okay, too
        return false;
        
      std::stringstream ostrm;
      ostrm << strm->rdbuf();
      m_win->SetText(ostrm.str().c_str());
      m_win->EmptyUndoBuffer(); // don't allow them to undo loading the initial file text
    }
    catch (...)
    { 
      return false; 
    } 

    if (!lspOptions.disableEverything)
        LSPInterface::instance().OpenTextDocumentNotification(m_documentName, m_win->GetText().mb_str());
    return true;
}

bool LSPManager::Save(const wxString& filename)
{
    try 
    {
      std::string content(m_win->GetText().mb_str());
      // safe to assume key here is CPPSource
      auto strm = stgcore::Encryption::CreateOStream(filename.mb_str(), stgcore::Encryption::StreamKey::CPPSource);
      if (!strm || !*strm) // strm is a pointer, check that it's okay and the ostream is okay, too
        return false;
      *strm << content;
    }
    catch (...)
    { 
      return false; 
    } 
    if (!lspOptions.disableEverything)
        LSPInterface::instance().SaveTextDocumentNotification(m_documentName, m_documentVersion, m_win->GetText().mb_str());
    return true;
}

void LSPManager::Close()
{
    if (lspOptions.disableEverything)
        return;

    LSPInterface::instance().CloseTextDocumentNotification(m_documentName);
}

bool LSPManager::LineHasInclude(int pos)
{
    int         line = m_win->LineFromPosition(pos);
    std::string str  = m_win->GetLine(line).ToAscii();
    return (str.find("#include") != str.npos);
}

void LSPManager::SetUserSignatureHelp(const int& index)
{
    if (index > -1 && index < signatureHelpItems.size())
        lastUserSignature = signatureHelpItems[index].label;
}

void LSPManager::OnCommand(wxCommandEvent& event)
{
    switch (event.GetId())
    {
    case IDE_STC_SHOW_TOOLTIP:
    {
        wxPoint pt = m_win->ClientToScreen(m_win->PointFromPosition(event.GetInt()));
        m_lspGui->ShowToolTip(m_win, (const char*)event.GetString(), GPPoint(pt.x, pt.y));
        break;
    }
    case IDE_STC_SHOW_SELECTION_LIST:
    {
        std::list<GPListElem> listBoxElements;
        // can't use a set to avoid redundancies as the sorting wouldn't be per the proper 'score'
        std::set<std::string> namesAlreadyAdded;

        lock_guard<mutex> l(m_lspMutex);
        for (auto item : completionItems)
        {
            if (namesAlreadyAdded.count(item.newText) > 0)
                continue; // skip if we've already added this value
            GPListElem element;
            element.elemName    = item.newText;
            element.elemToolTip = item.label;
            auto it             = LSPToGPItemTypeMap.find(item.kind);
            element.elemType    = (it != LSPToGPItemTypeMap.end()) ? it->second : LM_NAMESPACE; // Randomly pick an unused type for default
            namesAlreadyAdded.insert(element.elemName);
            listBoxElements.push_back(element);
        }
        m_lspGui->SetSelectionList(listBoxElements);
        m_lspGui->ShowList();
        break;
    }
    case IDE_STC_SHOW_ARGS_LIST:
    {
        lock_guard<mutex> l(m_lspMutex);
        FuncSignatures    signatures;
        // If there are no matching signatures, then this is an autocomplete request
        if (signatureHelpItems.size() < 1)
        {
            if (m_queueCompleteOnSigFail)
                SendCompletionRequest(m_lastSignaturePosition);
        }
        else
        {
            // clang returns a label with the whole function signature, strip the name from start to opening paren
            // IMPORTANT! If behaviour above changes and label is no longer WHOLE signature, then userSig code needs
            // to be updated below to check funcname and labels individually
            signatures.funcname    = signatureHelpItems[0].label.substr(0, signatureHelpItems[0].label.find("("));
            signatures.activeParam = activeSignatureParam;
            int userSigIdx         = -1;
            for (int i = 0; i < signatureHelpItems.size(); ++i)
            {
                FuncDesc funcDesc;
                for (auto parameter : signatureHelpItems[i].parameters)
                    funcDesc.params.push_back(parameter);
                size_t retValLoc = signatureHelpItems[i].label.find("->");
                if (retValLoc == std::string::npos)
                    funcDesc.retval = "void";
                else
                    funcDesc.retval = signatureHelpItems[i].label.substr(retValLoc + 2);
                signatures.descriptions.push_back(funcDesc);
                if (userSigIdx < 0 && signatureHelpItems[i].label == lastUserSignature)
                    userSigIdx = i;
            }
            if (userSigIdx < 0)
                signatures.activeDesc = activeSignature;
            else
                signatures.activeDesc = userSigIdx;
        }
        m_lspGui->SetArgList(signatures);
        m_lspGui->ShowArgs();
        CheckEnumList(signatures);
        break;
    }
    case IDE_STC_SYMBOL_INFO:
    {
        int  pos = event.GetInt();
        long cmd = event.GetExtraLong();

        switch (cmd)
        {
        case IDE_STC_OPEN_HELP:
            OpenWebHelp(event.GetString().ToAscii(), pos, cmd);
            break;

        case IDE_STC_ON_HOTSPOT:
            // try to open web document, fallback to declaration if no documentation
            if (OpenWebHelp(event.GetString().ToAscii(), pos, cmd))
                break;

        case IDE_STC_GOTO_DECLARATION:
        {
            int line, column;
            std::tie(line, column) = GetLineColumnFromPos(pos);
            LSPInterface::instance().DeclarationRequest(m_documentName, line, column, [this, pos](const FileLocation& fileloc) {
                wxCommandEvent cevent(wxEVT_COMMAND_TEXT_UPDATED, IDE_STC_GOTO_DECLARATION);
                cevent.SetInt(pos);
                cevent.SetClientData(buildFileLoc(fileloc));
                // check that 'this' is still an active manager and hasn't been deleted
                {
                    lock_guard<mutex> amm(activeManagerMutex);
                    auto              it = activeManagers.find(this);
                    if (it == activeManagers.end())
                        return;
                }
                // being explicit about what uses 'this' below
                this->m_win->GetEventHandler()->AddPendingEvent(cevent);
            });
            break;
        }
        case IDE_STC_GOTO_DEFINITION:
            LSPManager::SendDefinitionRequestt(pos, cmd);
            break;
        default:
            break;
        }
        break;
    }
    default:
        event.Skip(); // let someone else handle it
        break;
    }
}

void LSPManager::OnChange(wxStyledTextEvent& event)
{
    // Send an update notification to the Language Server
    if (event.GetModificationType() & wxSTC_MOD_INSERTTEXT || event.GetModificationType() & wxSTC_MOD_DELETETEXT)
    {
        m_notificationRequired = true;
        m_lspUpdateNotificationTimer.Start(500, wxTIMER_ONE_SHOT);
        // Check for characters that would trigger a completion request
        if (event.GetModificationType() & wxSTC_PERFORMED_REDO || event.GetModificationType() & wxSTC_PERFORMED_UNDO)
        {
            // undo or redo...those can go too quick and don't want to pop a bunch of windows
            // so we aren't doing completion/signature requests for those
            return;
        }
        if (event.GetModificationType() & wxSTC_MOD_INSERTTEXT)
        {
            char     prevChar       = (event.GetPosition() > 1) ? m_win->GetCharAt(event.GetPosition() - 1) : ' ';
            wxString addedCharacter = event.GetText();
            if (!lspOptions.completeOnlyOnKeyCode && (addedCharacter == "." || ((prevChar == '-') && (addedCharacter == ">")) || ((prevChar == ':') && (addedCharacter == ":")))
                || (m_lspGui->IsListShown() && (addedCharacter != "(")))
                SendCompletionRequest(event.GetPosition() + 1);
            else if (addedCharacter == "(" || addedCharacter == "," || addedCharacter == ")")
            {
                m_lspGui->HideList(); // If the completion list was open, close it
                SendSignatureHelpRequest(event.GetPosition() + 1);
            }
        }
        // if they are deleting, then we need to update lists if they are open
        if ((event.GetModificationType() & wxSTC_MOD_DELETETEXT) && m_lspGui->IsAnyShown())
        {
            if (m_lspGui->IsArgsShown())
                SendSignatureHelpRequest(event.GetPosition());
            else if (m_lspGui->IsListShown())
                SendCompletionRequest(event.GetPosition());
        }
    }
}

void LSPManager::UpdateGui()
{
    if (m_needToUpdateGui)
    {
        if (m_lspGui->IsArgsShown())
            SendSignatureHelpRequest(m_win->GetCurrentPos());
        else if (m_lspGui->IsListShown())
            SendCompletionRequest(m_win->GetCurrentPos());
        m_needToUpdateGui = false;
    }
}

void LSPManager::TryObjectName(int position)
{
    int         lineEnd = m_win->GetLineEndPosition(m_win->LineFromPosition(position));
    std::string str     = m_win->GetTextRange(position, lineEnd).ToAscii();
    if (str.empty())
        return;

    // check if position starts with variable name =
    std::string name;
    size_t      eq = str.find('=');
    if (eq == str.npos || eq < 1)
        return;
    std::string left = str.substr(0, eq - 1);
    size_t      lend = left.find_last_not_of(" \t");
    if (lend != left.npos)
        left = left.substr(0, lend + 1);
    if (left.find(' ') != left.npos)
        return;

    // check if after variable name is '= "xxx"'
    if (eq + 1 < str.size())
    {
        size_t pos = str.find_first_not_of(' ', eq + 1);
        if (pos != str.npos && str[pos] == '"' && pos + 1 < str.size())
        {
            size_t end = str.find('"', pos + 1);
            if (end != str.npos)
                name = str.substr(pos + 1, end - pos - 1);
        }
    }
    if (name.empty())
        return;

    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (!frame)
        return;

    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (!tryShmLock)
        return;

    BaseSymbol* what = TR_FindSymbol(name.c_str());
    if (what && what->GetType() != EV_NOTHING)
    {
        frame->SetCurrentObject(what);
        if (!what->AmIRegistered() && WindowID != 0)
            what->Register();

        ExamineObject(what, NULL); // find a tool for a basesymbol in IdeFrame.cxx
        frame->SetCurrentObject(NULL);
    }
}

bool LSPManager::OpenWebHelp(const std::string& info, int pos, long cmd)
{
    std::string name;
    std::string container;

    // TODO: textDocument/symbolInfo returns empty string for namespaces like LTXC and UTL.
    // if empty get string manually for now.
    if (info.empty())
    {
        int start = m_win->WordStartPosition(pos, true);
        if (start != -1 && start <= pos)
        {
            wxString str = m_win->GetTextRange(start, m_win->WordEndPosition(pos, true));
            if (!str.IsEmpty())
                name = str.ToAscii();
        }
    }
    else
    {
        std::istringstream strm(info); // expect info to be "name container"
        strm >> name >> container;
    }

    if (name.empty())
        return false;

    IdeFrame* frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    bool      opened = (frame && frame->m_gpDBManager && frame->m_gpDBManager->OpenWebDocument(name, container, m_documentName));
    if (cmd == IDE_STC_OPEN_HELP)
    {
        frame->UnisonStatusText((opened ? "Help found." : "This object has no Help."), USTATUS_SHORT);
    }

    return opened;
}

std::set<std::string> LSPManager::GetEnumList(const std::string& paramType)
{
    // split string by space to find parameter type.
    // expected string example: "const Type &var"
    std::istringstream       istrm(paramType);
    std::vector<std::string> results(std::istream_iterator<std::string> {istrm},
                                     std::istream_iterator<std::string>());
    std::string              type;
    for (auto& str : results)
    {
        if (str != "const")
        {
            type = str;
            break;
        }
    }
    // show enum list if exists
    std::set<GPListElem> enumlist;

    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

    // try gpdb first
    if (frame && frame->m_gpDBManager)
        frame->m_gpDBManager->GetTypeSelectionList(type, "", enumlist, true);
    if (!enumlist.empty())
    {
        std::set<std::string> enumNames;
        for (auto& element : enumlist)
        {
            enumNames.insert(element.elemName);
        }
        return enumNames;
    }
    else // try EnumLookup from ctags
    {
        return EnumLookup::GetEnumList(type);
    }
}

void LSPManager::CheckEnumList(const FuncSignatures& signatures)
{
    if (signatures.descriptions.empty())
        return;

    // get active description
    auto itr        = signatures.descriptions.begin();
    int  advanceCap = std::min(signatures.activeDesc, (int)signatures.descriptions.size() - 1);
    std::advance(itr, advanceCap);
    auto& params = (*itr).params;
    if (params.empty())
        return;

    // get active parameter
    auto pitr  = params.begin();
    advanceCap = std::min(signatures.activeParam, (int)params.size() - 1);
    std::advance(pitr, advanceCap);

    std::set<std::string> enumlist = GetEnumList(*pitr);
    if (!enumlist.empty())
    {
        m_lspGui->SetEnumList(enumlist);
        m_lspGui->ShowEnumList();
    }
}

FileLocation LSPManager::GetFileLoc(void* data)
{
    FileLocation fileloc;
    if (data)
    {
        auto floc = static_cast<FileLocation*>(data);
        fileloc   = *floc;
        delete floc;
    }
    return fileloc;
}

const char* LSPManager::GetErrorMessage(int id)
{
    switch (id)
    {
    case IDE_STC_GOTO_DEFINITION:
        return "This function has no definition.";
    case IDE_STC_GOTO_DECLARATION:
        return "This function has no declaration.";
    default:
        break;
    }
    return "unknown id for error";
}

void LSPManager::InterfaceAddSelectedText()
{
    int      pos    = m_win->GetCurrentPos();
    wxString selTxt = m_lspGui->GetSelectedText();
    m_lspGui->HideList();
    if (selTxt != "")
    {
        int start = m_win->WordStartPosition(pos, true);
        int end   = m_win->WordEndPosition(pos, true);

        m_win->SetSelection(start, end);
        m_win->ReplaceSelection(selTxt);
    }
}

void LSPManager::InterfaceAddSelectedArg()
{
    InterfaceAddText(m_lspGui->GetSelectedEnum());
}

void LSPManager::InterfaceAddText(wxString selTxt)
{
    int pos = m_win->GetCurrentPos();
    m_lspGui->HideList();

    if (selTxt != "")
    {
        int start = m_win->WordStartPosition(pos, true);
        int end   = m_win->WordEndPosition(pos, true);

        m_win->SetSelection(start, end);
        m_win->ReplaceSelection(selTxt);
    }
}

bool LSPManager::InterfaceHandleKeyDownEvents(wxKeyEvent& event)
{
    if (!lspOptions.enable)
        return false;

    bool ctrl       = (event.GetModifiers() == wxMOD_CONTROL || event.GetKeyCode() == WXK_CONTROL);
    bool shift      = (event.GetModifiers() == wxMOD_SHIFT || event.GetKeyCode() == WXK_SHIFT);
    bool alt        = (event.GetModifiers() == wxMOD_ALT || event.GetKeyCode() == WXK_MENU);
    int  keyCode    = event.GetKeyCode();
    int  keyRawCode = event.GetRawKeyCode();

    // bool m_buttonDown = false; // TODO
    //bool m_argsWasShown     = false; // TODO
    //bool m_needToUpdateArgs = false; // TODO
    //bool m_refreshArgList   = false; // TODO
    // bool m_enableCSpaceOnly = false; // TODO
    bool skipOthers = false;

    // int pos = GetCurrentPos();
    // if (pos < m_iCurPosFrom)
    //     m_iCurPosFrom = pos;

    // bool cond1 = InterfaceISCmpKey(keyCode);
    // bool cond2 = InterfaceISCmpModifier(alt, ctrl, shift);
    // TODO: Update to be the configured key combo

    bool matchesCompletionModifier = false;

    if (keyCode == lspOptions.completionKeyCode
        && ((lspOptions.completionKeyFlags & wxACCEL_ALT) == wxACCEL_ALT) == alt
        && ((lspOptions.completionKeyFlags & wxACCEL_CTRL) == wxACCEL_CTRL) == ctrl
        && ((lspOptions.completionKeyFlags & wxACCEL_SHIFT) == wxACCEL_SHIFT) == shift)
    {
        // failed signature help will send completion request
        SendSignatureHelpRequest(m_win->GetCurrentPos(), true);
        skipOthers = true;
    }
    else
    {
        switch (keyCode)
        {
        case WXK_RETURN:
        case WXK_NUMPAD_ENTER:
        {
            if (alt)
            {
                if (m_lspGui->IsArgsShown())
                {
                    m_lspGui->HideArgs();
                    m_lspGui->HideEnumList();
                    //     m_argsWasShown = true;
                    // }
                    // if (m_argsWasShown)
                    // {
                    // Scintilla do not suppor new line on Alt+Enter, so we add it for Arg List.
                    m_win->NewLine();
                    skipOthers = true;
                }
            }
            else
            {
                if (m_lspGui->IsListShown())
                {
                    skipOthers = true;
                    InterfaceAddSelectedText();
                }
                else if (m_lspGui->IsArgsShown())
                {
                    skipOthers = true;
                    InterfaceAddSelectedArg();
                }
            }
            break;
        }
        case WXK_TAB:
        {
            if (!alt && !ctrl)
            {
                if (m_lspGui->IsListShown())
                {
                    skipOthers = true;
                    InterfaceAddSelectedText();
                }
                else if (m_lspGui->IsEnumListShown())
                {
                    skipOthers = true;
                    InterfaceAddSelectedArg();
                }
            }
            break;
        }
        case WXK_SPACE:
        {
            if (m_lspGui->IsAnyShown())
            {
                skipOthers = false;
                m_lspGui->HideList();
            }
            break;
        }
        case WXK_UP:
        case WXK_NUMPAD_UP:
        {
            if (m_lspGui->IsArgsShown())
            {
                if (!alt)
                {
                    m_lspGui->MoveSelectionUp();
                    skipOthers = true;
                }
                else
                {
                    // LineUp();
                    // skipOthers = true;
                    // if (m_buttonDown)
                    // {
                    //     m_needToUpdateArgs = true;
                    //     m_refreshArgList   = true;
                    // }
                    // else
                    // {
                    //     UpdateShownArgsList(true);
                    // }
                }
            }
            else if (m_lspGui->IsListShown())
            {
                m_lspGui->MoveSelectionUp();
                skipOthers = true;
            }
            break;
        }
        case WXK_DOWN:
        case WXK_NUMPAD_DOWN:
        {
            if (m_lspGui->IsArgsShown())
            {
                if (!alt)
                {
                    m_lspGui->MoveSelectionDown();
                    skipOthers = true;
                }
                else
                {
                    // LineDown();
                    // skipOthers = true;
                    // if (m_buttonDown)
                    // {
                    //     m_needToUpdateArgs = true;
                    //     m_refreshArgList   = true;
                    // }
                    // else
                    // {
                    //     UpdateShownArgsList(true);
                    // }
                }
            }
            else if (m_lspGui->IsListShown())
            {
                m_lspGui->MoveSelectionDown();
                skipOthers = true;
            }
            break;
        }
        case WXK_LEFT:
        case WXK_NUMPAD_LEFT:
        {
            // if (m_lspGui->IsListShown() || m_lspGui->IsArgsShown())
            // {
            //     BridgeCaretLeft();
            //     skipOthers = true;
            // }

            // if (m_buttonDown)
            // {
            m_needToUpdateGui = true;
            // }
            // else
            // {
            //     InterfaceUpdateGuiData();
            // }

            break;
        }
        case WXK_RIGHT:
        case WXK_NUMPAD_RIGHT:
        {
            // if (m_lspGui->IsListShown() || m_lspGui->IsArgsShown())
            // {
            //     BridgeCaretRight();
            //     skipOthers = true;
            // }

            // if (m_buttonDown)
            // {
            m_needToUpdateGui = true;
            // }
            // else
            // {
            //     InterfaceUpdateGuiData();
            // }

            break;
        }
        case WXK_PAGEUP:
        case WXK_NUMPAD_PAGEUP:
        {
            if (m_lspGui->IsAnyShown())
            {
                m_lspGui->MoveSelectionPUp();
                skipOthers = true;
            }
            break;
        }
        case WXK_PAGEDOWN:
        case WXK_NUMPAD_PAGEDOWN:
        {
            if (m_lspGui->IsAnyShown())
            {
                m_lspGui->MoveSelectionPDown();
                skipOthers = true;
            }
            break;
        }
        case WXK_HOME:
        case WXK_NUMPAD_HOME:
        {
            if (m_lspGui->IsAnyShown())
            {
                m_lspGui->MoveSelectionHome();
                skipOthers = true;
            }
            break;
        }
        case WXK_END:
        case WXK_NUMPAD_END:
        {
            if (m_lspGui->IsAnyShown())
            {
                m_lspGui->MoveSelectionEnd();
                skipOthers = true;
            }
            break;
        }
        case WXK_ESCAPE:
        {

            if (m_lspGui->IsListShown())
            {
                m_lspGui->HideList();
            }

            if (m_lspGui->IsEnumListShown())
            {
                m_lspGui->HideEnumList();
            }
            else if (m_lspGui->IsArgsShown())
            {
                m_lspGui->HideArgs();
            }
            break;
        }
        case WXK_DELETE:
        case WXK_NUMPAD_DELETE:
        {
            // if (m_lspGui->IsListShown() && m_buttonDown)
            // {
            //     int currPos = GetCurrentPos();
            //     int endPos  = WordEndPosition(currPos, true);
            //     if (endPos - currPos < 1 && !shift)
            //     { // shift deletes line till end, there is no need to check the word limit!
            //         m_stopDelete = true;
            //     }
            // }
            // else if (m_lspGui->IsArgsShown() && m_buttonDown)
            // {
            //     int pos = GetCurrentPos();
            //     if (pos > 1)
            //     {
            //         wxCharBuffer text     = GetTextRangeRaw(0, GetTextLength()); // GetTextRaw() omits last symbol
            //         char curr             = text.operator[](pos);
            //         char             next = ' ';
            //         if (pos > 2)
            //             next = text.operator[](pos + 1);

            //         if ((next != ')' && curr == ')' && !shift) || (next != ',' && curr == ',') && !shift)
            //         {
            //             m_stopDelete = true;
            //         }
            //     }
            // }

            // if (m_lspGui->IsShown())
            // {
            //     if (!m_stopDelete && !alt)
            //     {
            //         BridgeDelete(ctrl, shift);
            //     }
            //     skipOthers = true;

            //     if (m_buttonDown)
            //     {
            //         m_needToUpdateGui = true;
            //     }
            //     else
            //     {
            //         InterfaceUpdateGuiData();
            //     }
            // }
            break;
        }
        case WXK_BACK:
        {
            // if (m_lspGui->IsListShown() && m_buttonDown)
            // {
            //     int currPos = GetCurrentPos();
            //     if (currPos - m_showStartPos < 1)
            //     {
            //         m_stopDelete = true;
            //     }
            // }
            // else if (m_lspGui->IsArgsShown() && m_buttonDown)
            // {
            //     int pos = GetCurrentPos();
            //     if (pos > 1)
            //     {
            //         wxCharBuffer text     = GetTextRangeRaw(0, GetTextLength()); // GetTextRaw() omits last symbol
            //         char curr             = text.operator[](pos - 1);
            //         char             last = ' ';
            //         if (pos > 2)
            //             last = text.operator[](pos - 2);

            //         if ((last != '(' && curr == '(' && !shift) || (last != ',' && curr == ',' && !shift))
            //         {
            //             m_stopDelete = true;
            //         }
            //     }
            // }

            // if (m_lspGui->IsShown())
            // {
            //     if (!m_stopDelete && !alt)
            //     {
            //         BridgeDeleteBack(ctrl, shift);
            //     }
            //     skipOthers = true;

            //     if (m_buttonDown)
            //     {
            //         m_needToUpdateGui = true;
            //     }
            //     else
            //     {
            //         InterfaceUpdateGuiData();
            //     }
            // }

            break;
        }
        case WXK_CONTROL: //SPR156340 gp popup windows should hide when click  CTRL, Alt, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12
        case WXK_ALT:
        case WXK_F1:
        case WXK_F2:
        case WXK_F3:
        case WXK_F4:
        case WXK_F5:
        case WXK_F6:
        case WXK_F7:
        case WXK_F8:
        case WXK_F9:
        case WXK_F10:
        case WXK_F11:
        case WXK_F12:
        {
            m_lspGui->HideList();
            m_lspGui->HideEnumList();
            m_lspGui->HideArgs();
            m_lspGui->HideToolTip();
            break;
        }
        default:
        {
            if (!ctrl && !alt)
            {
                if (keyRawCode == ')')
                {
                    if (m_lspGui->IsArgsShown())
                    {
                        m_lspGui->HideArgs();
                        m_lspGui->HideEnumList();
                    }
                }
            }
            break;

            // if (!ctrl && !alt)
            // {
            //     if ((keyRawCode == '.' || keyRawCode == '>') && !m_enableCSpaceOnly)
            //     {
            //         // Handling . and > character
            //         // if (m_lspGui->IsListShown())
            //         //     m_lspGui->HideList();
            //         // BridgeAddCharacter(keyRawCode);
            //         // skipOthers = true;
            //         // if (m_buttonDown)
            //         // {
            //         //     m_needToUpdateList = true;
            //         //     m_reqestList       = true;
            //         // }
            //         // else
            //         // {
            //         //     RequestShowList();
            //         //     InterfaceRefreshList("", true);
            //         // }
            //     }
            //     else if (keyRawCode == ':' && !m_lspGui->IsListShown() && !m_enableCSpaceOnly)
            //     {
            //         // Handling : character
            //         // BridgeAddCharacter(keyRawCode);
            //         // skipOthers = true;
            //         // if (m_buttonDown)
            //         // {
            //         //     m_needToUpdateList = true;
            //         //     m_reqestList       = true;
            //         // }
            //         // else
            //         // {
            //         //     RequestShowList();
            //         //     InterfaceRefreshList("", true);
            //         // }
            //     }
            //     else if (keyRawCode == '(' && !m_enableCSpaceOnly)
            //     {
            //         // Handling ( character
            //         // if (m_lspGui->IsListShown())
            //         //     m_lspGui->HideList();
            //         // BridgeAddCharacter(keyRawCode);
            //         // skipOthers = true;
            //         // SendSignatureHelpRequest();
            //         // if (m_buttonDown)
            //         // {
            //         //     m_needToUpdateList = true;
            //         // }
            //         // else
            //         // {
            //         //     InterfaceRefreshList("", true);
            //         // }
            //     }
            //     else if (keyRawCode == ')')
            //     {
            //         // Handling ) character
            //         // BridgeAddCharacter(keyRawCode);
            //         // skipOthers = true;
            //         //if (m_lspGui->IsArgsShown())
            //         //    m_lspGui->HideArgs();
            //         // if (m_buttonDown)
            //         // {
            //         //     m_needToUpdateList = true;
            //         // }
            //         // else
            //         // {
            //         //     InterfaceRefreshList("", true);
            //         // }
            //     }
            //     // else if (keyRawCode == ',')
            //     // {
            //     //     // Handling , character
            //     //     BridgeAddCharacter(keyRawCode);
            //     //     skipOthers = true;
            //     //     if (m_buttonDown)
            //     //     {
            //     //         if (m_lspGui->IsArgsShown() && !m_enableCSpaceOnly)
            //     //         {
            //     //             m_refreshArgList   = true;
            //     //             m_needToUpdateArgs = true;
            //     //         }
            //     //         m_needToUpdateList = true;
            //     //     }
            //     //     else
            //     //     {
            //     //         if (m_lspGui->IsArgsShown() && !m_enableCSpaceOnly)
            //     //             UpdateShownArgsList(true);
            //     //         InterfaceRefreshList("", true);
            //     //     }
            //     // }
            //     // else if (keyRawCode >= 32 && keyRawCode <= 127 && (m_lspGui->IsListShown() || m_lspGui->IsEnumShown()))
            //     // {
            //     //     // Handling alphanumeric and some special characters
            //     //     if ((isalpha(keyRawCode)) ||
            //     //         (keyRawCode >= 48 && keyRawCode <= 57) ||
            //     //         (keyRawCode == '~') ||
            //     //         (shift && keyRawCode == '_'))
            //     //     {
            //     //         // Handling alphabetic characters
            //     //         BridgeAddCharacter(keyRawCode);
            //     //         skipOthers = true;
            //     //         if (m_buttonDown)
            //     //         {
            //     //             m_needToUpdateList = true;
            //     //         }
            //     //         else
            //     //         {
            //     //             InterfaceRefreshList("", true);
            //     //         }
            //     //     }
            //     //     else
            //     //     {
            //     //         // Hiding widgets
            //     //         m_lspGui->HideList();
            //     //     }
            //     // }
            // }
            // break;
        }
        }
    }

    // Used To indicate autorepeate!
    // if (keyCode != WXK_CONTROL && keyCode != WXK_ALT)
    //     m_buttonDown = true;

    return skipOthers;
}

void LSPManager::ReadConfig(IdeFrame* frame, ewView* viewx)
{
    lspOptions.enableToolTips = frame->GetSettings()->GetBool("/Guided Programming/ToolTips Enabled");
    lspOptions.toolTipDelay   = frame->GetSettings()->GetLong("/Guided Programming/ToolTips Timeout");
    if (lspOptions.toolTipDelay > 10000 || lspOptions.toolTipDelay < 100)
    {
        lspOptions.toolTipDelay = lspOptions.toolTipDelay < 100 ? 100 : 10000;
        frame->GetSettings()->ObtainLong("/Guided Programming/ToolTips Timeout", 0, lspOptions.toolTipDelay);
    }

    // List Tool Tips on/off
    lspOptions.enableListTips = frame->GetSettings()->GetBool("/Guided Programming/List Tips Enabled");
    if (m_lspGui)
        m_lspGui->SetEnabledListTips(lspOptions.enableListTips);
    // Compelion on Ctrl-Space only on/off (off by default)
    lspOptions.completeOnlyOnKeyCode = frame->GetSettings()->GetBool("/Guided Programming/Complete on completion key only");
    // Global turn on/off GP
    lspOptions.enable = frame->GetSettings()->GetBool("/Guided Programming/Enabled");
    // Set key combination
    std::string newCombination = frame->GetSettings()->GetString("/Guided Programming/Completion key combination").c_str();
    bool        successful     = false;
    if (viewx)
    {
        ex_menubar_manager* menu_bar_manager = viewx->GetDocumentManager()->GetMenuManager();
        if (menu_bar_manager->find_accelerator(newCombination) == -1)
        {
            wxAcceleratorEntry accel;
            // wxAcceleratorEntry expects the accellerator string to start with a tab.
            if (!newCombination.empty() && newCombination[0] != '\t')
                newCombination = "\t" + newCombination;
            if (accel.FromString(newCombination))
            {
                lspOptions.completionKeyCode  = accel.GetKeyCode();
                lspOptions.completionKeyFlags = accel.GetFlags();
                if (m_lspGui)
                    m_lspGui->SetHintKeyCombination(accel.ToString().c_str());
                successful = true;
            }
        }
    }
    if (!successful)
    {
        if (!newCombination.empty())
            wxMessageBox(
                wxT(wxString::Format("Selected key combination cannot be used\n%s", newCombination.c_str())),
                wxT("Guided Programming"), wxICON_ERROR | wxOK);
        // undo their unaccepted changes
        wxAcceleratorEntry accel(lspOptions.completionKeyFlags, lspOptions.completionKeyCode);
        if (m_lspGui)
            m_lspGui->SetHintKeyCombination(accel.ToString().c_str());
        frame->GetSettings()->SetString("/Guided Programming/Completion key combination", accel.ToString());
    }
    // Enable/Disable includes files parsing
    lspOptions.parseIncludeFiles = frame->GetSettings()->GetBool("/Guided Programming/Enable #include files parsing");
}

std::atomic<bool> LSPManager::indexing(false);

bool LSPManager::IsIndexing()
{
    return LSPManager::indexing;
}

void LSPManager::SetIndexing(bool value)
{
    LSPManager::indexing = value;
}
