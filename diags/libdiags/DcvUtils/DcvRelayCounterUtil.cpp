#include <time.h>
#include <sstream>
#include <fstream>
#include "DcvRelayCounterUtil.h"
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/exception/Exceptions.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"

namespace DCV {

    namespace DcvRlyCntUtil {


        void getInputFileNameTitle(const int slot, std::string& inputFileName, std::string& inputFileTitle) {

            const std::string rlyCntStr = "RlyCnt";
            const std::string titleStr = "title";

            LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

            if (!instr) {
                std::stringstream detail;
                detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
                COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

                return;
            }

            std::string instrName = instr->getInstrName();
            std::string instrSN = instr->getId().serialNum();

            time_t t = time(0);
            struct tm* currentTime = localtime(&t);

            std::stringstream timeStr("");
            timeStr << (currentTime->tm_year+1900) << (currentTime->tm_mon+1) << currentTime->tm_mday << "_"
                << currentTime->tm_hour << "." << currentTime->tm_min << "." << currentTime->tm_sec;

            std::stringstream inputFileNameSstr("");
            inputFileNameSstr << instrName << "_"
                << rlyCntStr << "_"
                << "Slot" << slot << "_"
                << "SN" << instrSN << "_"
                << timeStr.str() << ".txt";


            inputFileName = inputFileNameSstr.str();

            std::stringstream inputFileTitleSstr("");
            inputFileTitleSstr << titleStr << " "
                << instrName << " "
                << "Slot" << " "
                << slot << " "
                << "SN "
                << instrSN;


            inputFileTitle = inputFileTitleSstr.str();
        }


        int createInputFile(std::string& inputFileName, std::string& inputFileTitle, std::vector<RelayInfo>& inputFileData) {

            std::ofstream inputFile;
            inputFile.open(inputFileName);

            if (!inputFile.is_open())
                return -1;

            inputFile << inputFileTitle << std::endl;

            for (auto it = inputFileData.begin(); it != inputFileData.end(); ++it) {

                inputFile << it->name << " " << it->count << std::endl;
            }

            inputFile.close();

            return 0;
        }


        int readOutputFile(std::string& outputFileName, std::vector<RelayInfo>& outputFileData) {

            std::ifstream outputFile;
            outputFile.open(outputFileName);

            if (!outputFile.is_open())
                return -1;

            std::string line;
            RelayInfo lineData;
            bool firstLineSkip(true);
            while(getline(outputFile, line)) {

                if (firstLineSkip) {
                    firstLineSkip = false; //contains title, this only saves relays resetted.
                    continue;
                }

                lineData.name = line;
                lineData.count = 0;

                outputFileData.push_back(lineData);
            }

            return 0;
        }


        void launchRelayCountGUI(std::string& inputFileName, std::string& outputFileName) {

            //getTargetPath()
            std::string scriptDirPath = LTXC::Cosmos::FileUtil::getTargetPath() + "/common/scripts";
            std::string pythonCommand = scriptDirPath + "/relayCounter.py -rd " + inputFileName + " -wr " + outputFileName;

            system(pythonCommand.c_str());

        }
    };

};

