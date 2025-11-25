#ifndef __SPE_APP__H__
#define __SPE_APP__H__

class CDataManager;
class wxCmdLineParser;

// Define a new application type, each program should derive a class from wxApp
class speApp : public wxApp
{
    CDataManager* m_pDataManager;
public:
    speApp();
    virtual ~speApp();

    // override base class virtuals
    // ----------------------------

    // this one is called on application startup and is a good place for the app
    // initialization (doing it here and not in the ctor allows to have an error
    // return: if OnInit() returns false, the application terminates)
    virtual bool OnInit();

    bool RunInBatchMode(wxCmdLineParser& parser);
    void CreateDataManager(bool bGUImode, unsigned int maskLoadStuff);

};

DECLARE_APP(speApp)

#endif // __SPE_APP__H__


