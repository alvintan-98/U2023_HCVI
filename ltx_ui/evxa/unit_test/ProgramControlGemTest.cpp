#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include <iostream>

using namespace std;

void ProgramControlGemTest()
{
    ProgramControl*         Program           = StartUnisonFixture::Program.get();
    BasicStateNotification* stateNotification = StartUnisonFixture::stateNotification.get();

    Program->clearStatus();
    BOOST_TEST(Program->isGemRunning() == 0);
    BOOST_TEST(Program->getGemControlMode() == 0);

    BOOST_TEST(Program->gemGetStatus() == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->getStatus() == EVXA::BAD_STATUS);
    BOOST_TEST(Program->getStatusBuffer() == "gemGetStatus: cannot connect to gem.\n");

    vector<string> list;
    BOOST_TEST(Program->gemGetRecipeList(list) == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemUploadRecipe("") == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemDownloadRecipe("") == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemCreateRecipe("", "") == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemDeleteRecipe("") == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemLoadRecipe("") == EVX_GEM_NOCONNECT);
    string path;
    BOOST_TEST(Program->gemOpenRecipe("", path) == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemCloseRecipe("", path) == EVX_GEM_NOCONNECT);

    BOOST_TEST(Program->gemGetLinkState() == EVX_linkNoConnect);
    BOOST_TEST(Program->gemGetDefaultLinkState() == EVX_linkNoConnect);
    BOOST_TEST(Program->gemGetControlState() == EVX_controlNoConnect);
    BOOST_TEST(Program->gemGetDefaultControlState() == EVX_controlNoConnect);
    BOOST_TEST(Program->gemGetSpoolState() == EVX_spoolNoConnect);

    BOOST_TEST(Program->gemSetLinkState(true) == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemSetDefaultLinkState(true) == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemSetControlState(EVX_attemptOnline) == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemSetDefaultControlState(EVX_attemptOnline) == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemSendMsgToHost("Msg") == EVX_GEM_NOCONNECT);
    BOOST_TEST(Program->gemAckMsgReceived() == EVX_GEM_NOCONNECT);

    Program->clearStatus();
    stateNotification->clear();
    BOOST_TEST(Program->notifyGemRunning() == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(StateCallbackFlag::gemRunning));

    BOOST_TEST(Program->notifyGemStateChange(true, true, true, "GemState") == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(StateCallbackFlag::gemStateChange));
    BOOST_TEST(stateNotification->getLastMessage(StateCallbackFlag::gemStateChange) == "GemState");

    BOOST_TEST(Program->notifyGemTerminalMessage("Term Msg") == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(StateCallbackFlag::gemTerminalMessage));
    BOOST_TEST(stateNotification->getLastMessage(StateCallbackFlag::gemTerminalMessage) == "Term Msg");

    auto commandNotification = StartUnisonFixture::commandNotification.get();
    commandNotification->clearStatus();
    if (StartUnisonFixture::isU4Release())
    {
        BOOST_TEST(commandNotification->registerNotification(EVX_CMD_RECIPE_STATUS) == EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED);
        BOOST_TEST(commandNotification->getStatusBuffer() == "Command Notification is not supported by this version of Unison");
        commandNotification->clearStatus();
        BOOST_TEST(commandNotification->unregisterNotification(EVX_CMD_RECIPE_STATUS) == EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED);
        BOOST_TEST(Program->notifyRecipeStatus(EVX_RECIPE_PARSE_COMPLETE) == EVXA::NOT_EXIST);

        Program->clearStatus();
        BOOST_TEST(Program->BlockRobot() == EVXA::NOT_EXIST);
        Program->clearStatus();
        BOOST_TEST(Program->UnblockRobot() == EVXA::NOT_EXIST);
    }
    else
    {
        commandNotification->clear();
        BOOST_TEST(commandNotification->registerNotification(EVX_CMD_RECIPE_STATUS) == EVXA::OK);
        BOOST_TEST(Program->notifyRecipeStatus(EVX_RECIPE_PARSE_COMPLETE) == EVXA::OK);
        BOOST_TEST(commandNotification->waitFor("EVX_RECIPE_PARSE_COMPLETE"));
        BOOST_TEST(commandNotification->getLastMessage() == "EVX_RECIPE_PARSE_COMPLETE");
        BOOST_TEST(commandNotification->unregisterNotification(EVX_CMD_RECIPE_STATUS) == EVXA::OK);

        BOOST_TEST(Program->BlockRobot() == EVXA::OK);
        BOOST_TEST(Program->UnblockRobot() == EVXA::OK);
    }
    Program->clearStatus();

    // deprecated APIs - Need to review since U4 supports them
    BOOST_TEST(Program->registerRecipeExtension("") == false);
    BOOST_TEST(Program->getStatusBuffer() == "registerRecipeExtension: API Not Supported.");
    BOOST_TEST(Program->unregisterRecipeExtension() == false);
    BOOST_TEST(Program->validateRecipeExtension("") == EVX_ExtensionNotDefined);
    Program->clearStatus();
    BOOST_TEST(Program->notifyRecipeDecode("", "") == EVXA::BAD_STATUS);
    Program->clearStatus();
    BOOST_TEST(Program->notifyDecodedRecipe("") == EVXA::BAD_STATUS);
    Program->clearStatus();
    BOOST_TEST(Program->notifyRecipeStatus("") == EVXA::BAD_STATUS);

    Program->clearStatus();
}

//     // GEM Interface Methods
//     EVX_GemStatus gemGetStatus();
//     EVX_GemStatus gemGetRecipeList(std::vector<std::string> &recipeList);
//     EVX_GemStatus gemUploadRecipe(const std::string &pcPPID);
//     EVX_GemStatus gemDownloadRecipe(const std::string &pcPPID);
//     EVX_GemStatus gemCreateRecipe(const std::string &pcPPID, const std::string &pcPPBody);
//     EVX_GemStatus gemDeleteRecipe(const std::string &pcPPID);
//     EVX_GemStatus gemLoadRecipe(const std::string &pcPPID);
//     EVX_GemStatus gemOpenRecipe(const std::string &pcPPID, std::string &strPath);
//     EVX_GemStatus gemCloseRecipe(const std::string &pcPPID, const std::string &strPath);
//     EVX_GemLinkState gemGetLinkState();
//     EVX_GemLinkState gemGetDefaultLinkState();
//     EVX_GemControlState gemGetControlState();
//     EVX_GemControlState gemGetDefaultControlState();
//     EVX_GemSpoolState gemGetSpoolState();
//     EVX_GemStatus gemSetLinkState(bool blEnabled);
//     EVX_GemStatus gemSetDefaultLinkState(bool blEnabled);
//     EVX_GemStatus gemSetControlState(EVX_GemControlState controlState);
//     EVX_GemStatus gemSetDefaultControlState(EVX_GemControlState controlState);
//     EVX_GemStatus gemSendMsgToHost(const std::string &pcMessage);
//     EVX_GemStatus gemAckMsgReceived();
//     EVXAStatus notifyGemRunning();
//     EVXAStatus notifyGemStateChange(const bool linkState, const bool controlState, const bool spoolState, const char *text_msg);
//     EVXAStatus notifyGemTerminalMessage(const std::string &pcMessage);
//     bool registerRecipeExtension(const std::string &ext_text); // depricated do not use
//     bool unregisterRecipeExtension(); // depricated do not use
//     EVX_RecipeExtensionState validateRecipeExtension(const std::string &ext_text); // depricated do not use
//     EVXAStatus notifyRecipeDecode(const std::string &ext_text, const std::string &recipe_text); // depricated do not use
//     EVXAStatus notifyDecodedRecipe(const std::string &prog_name);  // depricated do not use
//     EVXAStatus notifyRecipeStatus(const std::string &status_text); // depricated do not use
//     EVXAStatus notifyRecipeStatus(const EVX_RECIPE_PARSE_STATUS &status);
//     EVXAStatus BlockRobot();
//     EVXAStatus UnblockRobot();