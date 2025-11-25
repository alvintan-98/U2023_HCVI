#include <iostream>
#include <boost/test/unit_test.hpp>
#include "uxi/UxiManager.h"
#include "ErrorCallback.h"
#include "StateCallback.h"
#include "Fixtures.h"

using namespace std;
using namespace LTXC;

struct ErrorMessageData
{
    vector<Uxi::ErrorSeverity> severities;
    vector<string>             texts;
    vector<int>                buttonsLength;
    vector<int>                sequenceNumbers;
    vector<int>                modules;
};

// load program and create & register callbacks
class ErrorCallbackFixture : public LoadProgramFixture
{
public:
    ErrorCallbackFixture()
        : LoadProgramFixture("test_program/test.una")
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))
        , errorCallback2(shared_ptr<ErrorCallback>(new ErrorCallback(manager())))
    {

        manager().setStateCallback(stateCallback);
        manager().localServer().serve(errorCallback2);
        manager().errorPublisher().Subscribe(*errorCallback2);
    }
    ~ErrorCallbackFixture()
    {
        manager().localServer().unregisterServant(errorCallback2);
    }

    shared_ptr<StateCallback> stateCallback;
    shared_ptr<ErrorCallback> errorCallback2;
};

BOOST_FIXTURE_TEST_SUITE(ErrorCallbackTest, ErrorCallbackFixture)

BOOST_AUTO_TEST_CASE(ErrorTest)
{
    auto errorPublisher = manager().errorPublisher();
    stateCallback->clear();
    // execute OnStart subflow to test below:
    //  test ErrorSeverity: Question, Advisory, Warning, Critical
    //  test all ErrorButtons: Yes, No, Ok, Reset
    const char* expected = "[Advisory] Advisory: Advisory test\n"
            "[Warning] Warning: Warning test\n"
            "[Question] YesNo test, buttons=(Yes)(No)(Reset)\n"
            "[Question] Warning: OK test, buttons=(Ok)\n"
            "[Critical] Error: Critical test\n";

    //
    // Test the publish APIs for injecting errors in from a client
    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    int seq = manager().errorPublisher().SendMessage(LTXC::Uxi::ErrorSeverity::Advisory, "Publish Advisory test", std::vector<LTXC::Uxi::ErrorButton>());
    BOOST_TEST(seq == -1);
    // advisory message.  Requires no response
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    BOOST_TEST(errorCallback->sequenceNumber == -1);
    BOOST_TEST(errorCallback2->sequenceNumber == -1);

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    int seq2 = manager().errorPublisher().SendMessage(LTXC::Uxi::ErrorSeverity::Question, "Publish YesNo test",std::vector<LTXC::Uxi::ErrorButton>({LTXC::Uxi::ErrorButton::Yes, LTXC::Uxi::ErrorButton::No}));
    BOOST_TEST(seq2 == 0);
    // advisory message.  Requires no response
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    BOOST_TEST("[Advisory] Publish Advisory test\n[Question] Publish YesNo test, buttons=(Yes)(No)\n" == errorCallback->getLog());
    errorCallback->clearLog();
    errorCallback2->clearLog();

    // 
    // Test errors originating from Unison
    BOOST_TEST(errorCallback->sequenceNumber == 0);
    BOOST_TEST(errorCallback2->sequenceNumber == 0);

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    manager().programSession().ExecuteFlow(LTXC::Uxi::FlowEntryPoint::OnStart, false);

    // advisory message.  Requires no response
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    //warning message.  Response is done within the uxi2evxa ErrorPublisherImpl.cpp
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Ok);
    BOOST_TEST(errorCallback->compSequenceNumber == 0);
    BOOST_TEST(errorCallback->compModule == -1);

    BOOST_CHECK(errorCallback2->compButton == LTXC::Uxi::ErrorButton::Ok);
    BOOST_TEST(errorCallback2->compSequenceNumber == 0);
    BOOST_TEST(errorCallback2->compModule == -1);

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    //Yes No message
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    errorCallback->respond();

    errorCallback->waitForPublisherResponse();
    errorCallback2->waitForPublisherResponse();

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::No);
    BOOST_TEST(errorCallback->compSequenceNumber == 1);
    BOOST_TEST(errorCallback->compModule == -1);

    BOOST_CHECK(errorCallback2->compButton == LTXC::Uxi::ErrorButton::No);
    BOOST_TEST(errorCallback2->compSequenceNumber == 1);
    BOOST_TEST(errorCallback2->compModule == -1);

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    //Acknowledge message
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    errorCallback->respond();

    errorCallback->waitForPublisherResponse();
    errorCallback2->waitForPublisherResponse();

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Ok);
    BOOST_TEST(errorCallback->compSequenceNumber == 2);
    BOOST_TEST(errorCallback->compModule == -1);

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Ok);
    BOOST_TEST(errorCallback->compSequenceNumber == 2);
    BOOST_TEST(errorCallback->compModule == -1);

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    //Critical Message: Requires no response
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    // End Of Messages.  Program should be finished

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    stateCallback->clear();

    //continue for next message

    BOOST_TEST(expected == errorCallback->getLog());
    BOOST_TEST(expected == errorCallback2->getLog());


    // execute UserDef0 subflow to test the Fatal ErrorSeverity
    errorCallback->clearLog();
    errorCallback2->clearLog();

    // expected fatal error

    const char* fatal = "[Fatal] Fatal error: Fatal test, buttons=(Reset)\n";

    manager().programSession().ExecuteFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, false);

    // wait for message for both ErrorCallback's
    errorCallback->waitMessage();
    errorCallback2->waitMessage();

    //only respond through primary ErrorCallback
    errorCallback->respond();

    // wait for publisher response for both ErrorCallback's
    errorCallback->waitForPublisherResponse();
    errorCallback2->waitForPublisherResponse();

    // AppLib.cpp::TestFuncFatal (Reset button)
    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Reset);
    BOOST_CHECK(errorCallback2->compButton == LTXC::Uxi::ErrorButton::Reset);

    //sequence and module numbers both return 0 for both ErrorCallbacks

    BOOST_TEST(errorCallback->compSequenceNumber == 3);
    BOOST_TEST(errorCallback2->compSequenceNumber == 3);
    BOOST_TEST(errorCallback->compModule == -1);
    BOOST_TEST(errorCallback2->compModule == -1);

    // Set that ready for next message
    errorCallback->readyForNextMessage();
    errorCallback2->readyForNextMessage();

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    stateCallback->clear();

    BOOST_TEST(fatal == errorCallback->getLog());
    BOOST_TEST(fatal == errorCallback2->getLog());

    errorCallback->clearLog();
    errorCallback2->clearLog();


    // unsubscribe errorCallback2 and repeat the tests
    // and check errorCallback2 does not receive messages any more
    errorPublisher.Unsubscribe(*errorCallback2);


    manager().programSession().ExecuteFlow(LTXC::Uxi::FlowEntryPoint::OnStart, false);

    // advisory message.  Requires no response
    errorCallback->waitMessage();
    //errorCallback->respond();
    //errorCallback->waitForPublisherResponse();
    errorCallback->readyForNextMessage();


    //warning message.  Response is done within the uxi2evxa ErrorPublisherImpl.cpp
    errorCallback->waitMessage();
    errorCallback->readyForNextMessage();

    //Yes No message
    errorCallback->waitMessage();
    errorCallback->respond();
    errorCallback->waitForPublisherResponse();

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::No);
    BOOST_TEST(errorCallback->compSequenceNumber == 4);
    BOOST_TEST(errorCallback->compModule == -1);
    errorCallback->readyForNextMessage();

    //Acknowledge message
    errorCallback->waitMessage();
    errorCallback->respond();
    errorCallback->waitForPublisherResponse();
    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Ok);
    BOOST_TEST(errorCallback->compSequenceNumber == 5);
    BOOST_TEST(errorCallback->compModule == -1);
    errorCallback->readyForNextMessage();

    //Critical Message: Requires no response
    errorCallback->waitMessage();
    errorCallback->readyForNextMessage();

    // End Of Messages.  Program should be finished

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    stateCallback->clear();

    BOOST_TEST(expected == errorCallback->getLog());
    BOOST_TEST(errorCallback2->getLog().empty());

    errorCallback->clearLog();
    errorCallback2->clearLog();


    manager().programSession().ExecuteFlow(LTXC::Uxi::FlowEntryPoint::UserDef0, false);

    errorCallback->waitMessage();

    errorCallback->respond();

    errorCallback->waitForPublisherResponse();

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Reset);
    BOOST_TEST(errorCallback->compSequenceNumber == 6);
    BOOST_TEST(errorCallback->compModule == -1);

    errorCallback->readyForNextMessage();

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramRunDone);
    stateCallback->clear();

    BOOST_TEST(fatal == errorCallback->getLog());
    BOOST_TEST(errorCallback2->getLog().empty());

    errorCallback->clearLog();

    // test Error Publisher GetHistory API
    // at the very end of the unit test, verify we "saved" all the error messages in ErrorPublisherImpl class
    auto errorMessages    = errorPublisher.GetHistory();
    auto errorMessageSize = errorMessages.size();

    BOOST_TEST(errorMessageSize == 14);

    // re-verify that the data hasn't changed and verify the new error message is what we expect
    if (errorMessageSize == 14)
    {
        ErrorMessageData expectedErrorData;
        expectedErrorData.severities = {
            Uxi::ErrorSeverity::Advisory,
            Uxi::ErrorSeverity::Question,
            Uxi::ErrorSeverity::Advisory,
            Uxi::ErrorSeverity::Warning,
            Uxi::ErrorSeverity::Question,
            Uxi::ErrorSeverity::Question,
            Uxi::ErrorSeverity::Critical,
            Uxi::ErrorSeverity::Fatal,
            Uxi::ErrorSeverity::Advisory,
            Uxi::ErrorSeverity::Warning,
            Uxi::ErrorSeverity::Question,
            Uxi::ErrorSeverity::Question,
            Uxi::ErrorSeverity::Critical,
            Uxi::ErrorSeverity::Fatal};

        // texts is a small substring of what is actually in message
        expectedErrorData.texts = {
            "Publish Advisory test",
            "Publish YesNo test",
            "Advisory: Advisory test",
            "Warning: Warning test",
            "YesNo test",
            "Warning: OK test",
            "Error: Critical test",
            "Fatal error: Fatal test",
            "Advisory: Advisory test",
            "Warning: Warning test",
            "YesNo test",
            "Warning: OK test",
            "Error: Critical test",
            "Fatal error: Fatal test"};

        expectedErrorData.buttonsLength   = {0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        expectedErrorData.sequenceNumbers = {-1, 0, -1, -1, 1, 2, -1, 3, -1, -1, 4, 5, -1, 6};
        expectedErrorData.modules         = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};


        // loop through actual data and assign to specified vectors
        ErrorMessageData actualErrorData;
        for (auto errorMessage : errorMessages)
        {
            actualErrorData.severities.push_back(errorMessage.severity);
            actualErrorData.texts.push_back(errorMessage.text);
            actualErrorData.buttonsLength.push_back(errorMessage.buttons.size());
            actualErrorData.sequenceNumbers.push_back(errorMessage.sequenceNumber);
            actualErrorData.modules.push_back(errorMessage.module);
        }

        if (expectedErrorData.severities.size() == actualErrorData.severities.size())
        {
            auto expectedSeveritiesData = expectedErrorData.severities;
            auto actualSeveritiesData   = actualErrorData.severities;
            for (int i = 0; i < (int)actualSeveritiesData.size(); ++i)
            {
                bool test = (actualSeveritiesData[i] == expectedSeveritiesData[i] ? true : false);
                BOOST_CHECK(test);
                if (!test)
                    // If we hit here, we have an error.  Please refer to uxi.ut-err.txt file for index location
                    cerr << "actualSeveritiesData[" + to_string(i) + "]" + " does not equal " + "expectedSeveritiesData[" + to_string(i) + "]" << endl;
            }
        }
        else
            // if this fails, expected size does not match actual size.  Unit test will need to be udpated
            BOOST_TEST(true == false);

        if (expectedErrorData.texts.size() == actualErrorData.texts.size())
        {
            auto expectedTextData = expectedErrorData.texts;
            auto actualTextData   = actualErrorData.texts;
            for (int i = 0; i < (int)actualTextData.size(); ++i)
            {
                bool test = (actualTextData[i].find(expectedTextData[i]) != std::string::npos ? true : false);
                if (!test)
                    // If we hit here, we have an error.  Please refer to uxi.ut-err.txt file for index location
                    cout << expectedTextData[i] << " was not found in " << actualTextData[i] << endl;
                BOOST_CHECK(test);
            }
        }
        else
            // if this fails, expected size does not match actual size.  Unit test will need to be udpated
            BOOST_TEST(true == false);

        BOOST_CHECK_EQUAL_COLLECTIONS(actualErrorData.buttonsLength.begin(), actualErrorData.buttonsLength.end(), expectedErrorData.buttonsLength.begin(), expectedErrorData.buttonsLength.end());

        BOOST_CHECK_EQUAL_COLLECTIONS(actualErrorData.sequenceNumbers.begin(), actualErrorData.sequenceNumbers.end(), expectedErrorData.sequenceNumbers.begin(), expectedErrorData.sequenceNumbers.end());
        BOOST_CHECK_EQUAL_COLLECTIONS(actualErrorData.modules.begin(), actualErrorData.modules.end(), expectedErrorData.modules.begin(), expectedErrorData.modules.end());
    }
    else
        // if we get to this point, something in the process flow has changed
        // Ex: Number of expected error messages
        BOOST_TEST(true == false);

    //
    // Test the error publisher in the testerhost process
    ////////////////////////////////////////////////////////
    errorCallback->readyForNextMessage();

    seq = manager().testerHostErrorPublisher().SendMessage(LTXC::Uxi::ErrorSeverity::Advisory, "Publish Advisory test", std::vector<LTXC::Uxi::ErrorButton>());
    BOOST_TEST(seq == -1);
    // advisory message.  Requires no response
    errorCallback->waitMessage();

    BOOST_TEST(errorCallback->sequenceNumber == -1);

    errorCallback->readyForNextMessage();

    seq2 = manager().testerHostErrorPublisher().SendMessage(LTXC::Uxi::ErrorSeverity::Question, "Publish YesNo test",std::vector<LTXC::Uxi::ErrorButton>({LTXC::Uxi::ErrorButton::Yes, LTXC::Uxi::ErrorButton::No}));
    BOOST_TEST(seq2 == 0x7f000000);
    errorCallback->waitMessage();

    BOOST_TEST("[Advisory] Publish Advisory test\n[Question] Publish YesNo test, buttons=(Yes)(No)\n" == errorCallback->getLog());

    // This respond call should be ignored because the sequence number is not from the testerhost server
    manager().testerHostErrorPublisher().Respond(LTXC::Uxi::ErrorButton::No, 0, -1);
    // This respond call will be broadcast to our callback object
    manager().testerHostErrorPublisher().Respond(LTXC::Uxi::ErrorButton::Yes, errorCallback->sequenceNumber, -1);
    errorCallback->waitForPublisherResponse();

    BOOST_CHECK(errorCallback->compButton == LTXC::Uxi::ErrorButton::Yes);
    BOOST_TEST(errorCallback->compSequenceNumber == 0x7f000000);
    BOOST_TEST(errorCallback->compModule == -1);
    errorCallback->clearLog();

    // test Error Publisher GetHistory API
    // at the very end of the unit test, verify we "saved" all the error messages in ErrorPublisherImpl class
    auto errorMessages2    = manager().testerHostErrorPublisher().GetHistory();
    auto errorMessageSize2 = errorMessages2.size();

    BOOST_TEST(errorMessageSize2 == 2);

}

BOOST_AUTO_TEST_SUITE_END()
