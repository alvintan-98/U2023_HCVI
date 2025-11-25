#include "xmlparser.h"
#include <string.h>
#include <iostream>
#include <pthread.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>


using namespace parser; 

namespace
{
    void cleanLine(std::string newMsg = "", bool cleanOnly = false)
    {
        static std::string msg;
        std::cout << "\r";
        for (size_t i = 0; i < sObj.maxDots + msg.length(); ++i)
            std::cout << " ";

        if((!newMsg.empty() && newMsg.compare(msg) != 0) || cleanOnly)
        {
            if(!msg.empty())
                std::cout << "\r" << msg << "- done" << std::endl;
            msg = newMsg;
        }

        std::cout << "\r" << std::flush ;
        if(!cleanOnly)
        {
            std::cout << msg << std::flush;
        }
    }

    void printExitTip()
    {
        std::string tip("GPDB database generated.");
        std::string subTip("");
        if(arg.relativeSrc)
        {
            subTip += "";
        }
        else
        {
            subTip += "";
        }

        if(arg.relativeDoc)
        {
        }
        else
        {
        }

        std::cout << tip << std::endl;
    }

    void* putDot(void*)
    {
        std::string msg1 = "Doxygen: Generating tag  file ";
        std::string msg2 = "gpdbGen: Generating gpdb file ";
        int lastState = 0;
        while(sObj.checkThread)
        {
            if(sObj.phaseDoxygen)
            {
                if(lastState != 1)
                {
                    cleanLine(msg1);
                }
                lastState = 1;
            }
            else if(sObj.phaseGenerator)
            {
                if(lastState != 2)
                {
                    cleanLine(msg2);
                }
                lastState = 2;
            }
            sObj.countDot++;
            std::cout << "."<< std::flush;
            usleep(1000000);
            if(sObj.countDot == sObj.maxDots)
            {
                cleanLine();
                sObj.countDot = 0;
            }
        }

        // Reset The output
        cleanLine("", true);

        pthread_exit(NULL);
        return NULL;
    }
}

//first argument is XMLDirPath, second is outputPath
int main(int argc, char **argv)
{
    arg.parseArguments(argc,argv);
    sObj.checkThread    = true;
    sObj.countDot       = 0;
    sObj.maxDots        = 10;
    sObj.phaseDoxygen   = false;
    sObj.phaseGenerator = false;

    if(arg.version==2)
    {
        if(arg.help)
        {
            arg.gpHelp();
        }
        else
        {
            pthread_t thread;
            char verify='y';

            arg.dumpValues();
            if(!arg.silent)
            {
                do
                {
                    std::cout << "Do you want to continue - y/n: ";
                    std::cin  >> verify;
                }
                while(verify != 'y' && verify != 'n');
            }

            if(verify=='y')
            {
                struct stat s = {0};
				//Override the doc folder if externalDoc( document given by the user)and generateDoxy( generating only the doxy file) are not set.
                if ((stat(arg.docPath.c_str(), &s) == 0) && (!arg.externalDoc) && (!arg.generateDoxy))
                {
                    if(!arg.silent)
                    {
                        do
                        {
                            std::cout << "Doc folder already exist, overwrite? - y/n: ";
                            std::cin  >> verify;
                        }
                        while(verify != 'y' && verify != 'n');
                    }

                    if(verify=='y')
                    {
                        exec(std::string("rm -rf " + arg.docPath), false /*Dont print it*/ );
                    }
                    else
                    {
                        std::cout << "Doc path is incorrect" << std::endl; 
                        exit(1);
                    }
                }

                if(!arg.virbale)
                {
                    pthread_create(&thread, NULL, putDot, NULL);
                }
                XMLParser parser;

                if(!arg.externalDoc)
				{
					sObj.phaseDoxygen = true;
					if(!arg.externalDoxy)
						parser.createDoxyfile();
					if(!arg.generateDoxy)
					{
						std::string retVal = exec(
							arg.doxygenBinary + " " + arg.doxyPath,
							true /*let filteredout deal with it*/);
					}

					sObj.phaseDoxygen = false;
				}

				if(!arg.generateDoxy)
				{
					sObj.phaseGenerator = true;
					string xmlDir;
					
					xmlDir = arg.docPath + "xml/";
					parser.parseFromXML(xmlDir.c_str(), arg.gpdbPath);

					string helpDir;

					helpDir += arg.docPath + "html/";
					parser.addLinks2HTML(helpDir.c_str(), arg.gpdbPath);

					sObj.checkThread = false;
					if(!arg.virbale)
					{
						if(pthread_join(thread,NULL) == 0)
							printExitTip();
					}
					
					sObj.phaseGenerator = false;
				}
            }
        }
    }
    //////////////////the old version/////////////////////////////////
    if(arg.version==1)
    {
        if(argc == 3)
        {
            XMLParser parser;

            string xmlDir(argv[1]);
            xmlDir += "/xml/";
            parser.parseFromXML(xmlDir.c_str(), argv[2]);

            string helpDir(argv[1]);
            helpDir += "/html/";
            parser.addLinks2HTML(helpDir.c_str(), argv[2]);
        }
        else if(argc == 4)
        {
            XMLParser parser;

            if( !strcmp(argv[1], "-xml"))
            {
                // Get map of include files in $CUSTOMER_DIR
                string customerDir(argv[3]);
                size_t idx = customerDir.find_last_of("/");
                if(idx != string::npos)
                {
                    customerDir = customerDir.substr(0, idx);
                    customerDir += "/../../";
                    customerDir += getenv("ARCH_NAME");
                    parser.getCustomerDirIncludes(customerDir);
                }

                // Generate DB from Doxigen generated XMLs
                parser.parseFromXML(argv[2], argv[3]);
            }
            else if( !strcmp(argv[1], "-html"))
            {
                // Add links to HTML help pages to previously generated DB
                parser.addLinks2HTML(argv[2], argv[3]);
            }
        }
    }
    return 0;
}

