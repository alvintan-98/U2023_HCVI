#include <stdlib.h>
#include <string.h>

#include <iterator>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include "rssgs.h"

static ViSession sgs_handle = 0;
static int sgs_serial;
static std::vector<std::string> sgs_catalog;

void catalog()
{
	// read catalog
	ViChar catalog[5000];
	rssgs_MMEMoryCatalog(sgs_handle, NULL, 5000, catalog);

	// parse catalog
	sgs_catalog.clear();
	std::stringstream ss1(catalog);
	std::string token;
	while (std::getline(ss1, token, ','))
	{
		std::stringstream ss2(token);
		while (std::getline(ss2, token, '"'))
			if (token.size())
				sgs_catalog.push_back(token);
	}

	// print catalog
	std::cout << "------------------------------------" << std::endl;
	std::cout << "FREE SPACE: " << sgs_catalog[1] << std::endl;
	for (short i = 2 ; i < sgs_catalog.size() ; i+=3)
		if (sgs_catalog[i+1].compare("DIR"))
			std::cout << sgs_catalog[i] << "\t" << sgs_catalog[i+2] << std::endl;
	std::cout << "------------------------------------" << std::endl;
}

int file_size(const std::string file_name)
{
	for (short i = 0 ; i < sgs_catalog.size() ; i++)
		if (!file_name.compare(sgs_catalog[i]))
			return std::stoi(sgs_catalog[i+2]);
	return -1;
}

void upload_files(int argc, char* argv[])
{
	// no arguments
	std::string lb_serial;
	std::string cal_date;
	std::string local_dir(".");
	if (argc == 1)
	{
		std::cout << "LOADBOARD S/N: ";
		std::cin >> lb_serial;
		std::cout << "CALIBRATION DATE (MM/DD/YYYY): ";
		std::cin >> cal_date;
		std::cout << "S2P FILES DIRECTORY: ";
		std::cin >> local_dir;
	}
	else if (argc >= 2)
	{
		lb_serial = argv[1];
		std::cout << "LOADBOARD S/N: " << lb_serial << std::endl;
		if (argc >= 3)
		{
			cal_date = argv[2];
			std::cout << "CALIBRATION DATE: "<< cal_date << std::endl;
			if (argc >= 4)
			{
				local_dir = argv[3];
				std::cout << "S2P FILES DIRECTORY: " << local_dir << std::endl;
			}
		}
	}

	// backup info file
	std::cout << "Backing up old file LB_INFO.txt" << std::endl;
	rssgs_MMEMoryCopy(sgs_handle, (char*)("LB_INFO.txt"), (char*)("LB_INFO.bak"));

	// write info file
	std::cout << "Copying new file LB_INFO.txt" << std::endl;
	std::stringstream info_data;
	info_data << "Board Serial Number: " << lb_serial << std::endl;
	info_data << "Calibration Date: " << cal_date << std::endl;
	//info_data << "Calibration Due Date: " << cal_date << std::endl;
	info_data << "R&S SGS 100A Serial Number: " << sgs_serial << std::endl;
	rssgs_MMEMoryBlockDataWrite(sgs_handle, (char*)"LB_INFO.txt", info_data.str().size(), (char*)(info_data.str().c_str()));
	
	// write port cal s2p files
	for (short f = 0 ; f <= 8 ; f++)
	{
		// define s2p file name
		std::stringstream file_name;
		if (f)
			file_name << "HMM_" << lb_serial << "_M" << f << ".s2p";
		else
			file_name << "HMM_" << lb_serial << "_G.s2p";

		// define s2p backup file name
		std::stringstream bak_file_name;
		if (f)
			bak_file_name << "HMM_" << lb_serial << "_M" << f << ".bak";
		else
			bak_file_name << "HMM_" << lb_serial << "_G.bak";

		// backup s2p file
		std::cout << "Backing up old file " << file_name.str() << std::endl;
		rssgs_MMEMoryCopy(sgs_handle, (char*)(file_name.str().c_str()), (char*)(bak_file_name.str().c_str()));

		// open local s2p file
		std::cout << "Copying new file " << file_name.str() << std::endl;
		std::string local_path = local_dir + "//" + file_name.str();
		std::ifstream file(local_path.c_str());
		if (file.is_open())
		{
			// read contents from local s2p file
			std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

			// write data to remote s2p file
			rssgs_MMEMoryBlockDataWrite(sgs_handle, (char*)(file_name.str().c_str()), data.size(), (char*)(data.c_str()));

			// close local file
			file.close();
		}
		else
		{
			std::cout << "Unable to find local file " << file_name.str() << std::endl;
			return;
		}
	}
	// write level cal s2p files
	for (short f = 0 ; f <= 23 ; f++)
	{
		// define s2p file name
		std::stringstream file_name;
        file_name << "Level" << (f-10) << "_HMM_" << lb_serial << ".s2p";

		// define s2p backup file name
		std::stringstream bak_file_name;
        bak_file_name << "Level" << (f-10) << "_HMM_" << lb_serial << ".bak";

		// backup s2p file
		std::cout << "Backing up old file " << file_name.str() << std::endl;
		rssgs_MMEMoryCopy(sgs_handle, (char*)(file_name.str().c_str()), (char*)(bak_file_name.str().c_str()));

		// open local s2p file
		std::cout << "Copying new file " << file_name.str() << std::endl;
		std::string local_path = local_dir + "//" + file_name.str();
		std::ifstream file(local_path.c_str());
		if (file.is_open())
		{
			// read contents from local s2p file
			std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

			// write data to remote s2p file
			rssgs_MMEMoryBlockDataWrite(sgs_handle, (char*)(file_name.str().c_str()), data.size(), (char*)(data.c_str()));

			// close local file
			file.close();
		}
		else
		{
			std::cout << "Unable to find local file " << file_name.str() << std::endl;
			return;
		}
	}
	
	catalog();
}

void download_files()
{
	// directory
	std::string local_dir;
	std::cout << "S2P FILES DIRECTORY: ";
	std::cin >> local_dir;

	// look for info file
	int size = file_size("LB_INFO.txt");
	if (size != -1)
	{
		// read info file contents
		ViChar info_char[size+1];
		rssgs_MMEMoryBlockDataRead(sgs_handle, (char*)"LB_INFO.txt", size, info_char);
		info_char[size] = '\0';
		std::stringstream info_ss;
		info_ss << info_char;

		// create local INFO file
		std::ofstream info_file("LB_INFO.txt");
		if (info_file.is_open())
		{
			info_file << info_ss.str().c_str();
			info_file.close();
		}

		// retrieve lb serial
		std::string info_line;
		std::getline(info_ss, info_line);
		std::string lb_serial(info_line.c_str()+info_line.size()-8);

		// read port calibration files
		for (int f = 0 ; f <= 8 ; f++)
		{
			// define s2p file name
			std::stringstream s2p_file_ss;
			if (f)
				s2p_file_ss << "HMM_" << lb_serial << "_M" << f << ".s2p";
			else
				s2p_file_ss << "HMM_" << lb_serial << "_G.s2p";

			// look for s2p file
			int size = file_size(s2p_file_ss.str());
			if (size != -1)
			{
				// read s2p file contents
				ViChar _VI_FAR s2p_char[size+1];
				rssgs_MMEMoryBlockDataRead(sgs_handle, (char*)(s2p_file_ss.str().c_str()), size, s2p_char);
				s2p_char[size] = '\0';
				std::stringstream s2p_ss;
				s2p_ss << s2p_char;
				std::string s2p_line;
				std::getline(s2p_ss, s2p_line);

				// create local s2p file
				std::ofstream file(s2p_file_ss.str().c_str());
				if (file.is_open())
				{
					file << s2p_ss.str();
					file.close();
				}
			}
			else
				std::cout << "Unable to find S2P file " << s2p_file_ss.str() << std::endl;
		}
		
		// read level calibration files
		for (int f = 0 ; f <= 23 ; f++)
		{
			// define s2p file name
			std::stringstream s2p_file_ss;
			s2p_file_ss << "Level" << (f-10) << "_HMM_" << lb_serial << ".s2p";

			// look for s2p file
			int size = file_size(s2p_file_ss.str());
			if (size != -1)
			{
				// read s2p file contents
				ViChar _VI_FAR s2p_char[size+1];
				rssgs_MMEMoryBlockDataRead(sgs_handle, (char*)(s2p_file_ss.str().c_str()), size, s2p_char);
				s2p_char[size] = '\0';
				std::stringstream s2p_ss;
				s2p_ss << s2p_char;
				std::string s2p_line;
				std::getline(s2p_ss, s2p_line);

				// create local s2p file
				std::ofstream file(s2p_file_ss.str().c_str());
				if (file.is_open())
				{
					file << s2p_ss.str();
					file.close();
				}
			}
			else
				std::cout << "Unable to find S2P file " << s2p_file_ss.str() << std::endl;
		}
	}
	else
		std::cout << "Unable to find INFO file LB_INFO.txt" << std::endl;
}

void delete_files()
{
	for (short i = 2 ; i < sgs_catalog.size() ; i+=3)
		if (sgs_catalog[i+1].compare("DIR"))
			if (!sgs_catalog[i].compare(sgs_catalog[i].size()-4, 4, ".txt") || !sgs_catalog[i].compare(sgs_catalog[i].size()-4, 4, ".bak") || !sgs_catalog[i].compare(sgs_catalog[i].size()-4, 4, ".s2p"))
			{
				std::cout << "Deleting file " << sgs_catalog[i] << std::endl;
				rssgs_MMEMoryDelete(sgs_handle, (ViString)(sgs_catalog[i].c_str()));
			}
	catalog();
}

int menu()
{
	std::cout << "1. CATALOG" << std::endl;
	std::cout << "2. UPLOAD" << std::endl;
	std::cout << "3. DOWNLOAD" << std::endl;
	std::cout << "4. DELETE" << std::endl;
	std::cout << "9. QUIT" << std::endl;
	int option = 0;
	std::cout << ">";
	std::cin >> option;
	switch(option)
	{
		case 1: catalog();							break;
		case 2: upload_files(1, NULL);	break;
		case 3: download_files();				break;
		case 4: delete_files();					break;
	}
	return option;
}

int main(int argc, char* argv[])
{
	// get S/N
	system("lsusb -d 0AAD:0088 -v | grep iSerial | awk '{print $(NF)}' > /tmp/rf32_hmm_gen_serial");
	std::ifstream file_sgs_serial("/tmp/rf32_hmm_gen_serial");
	std::string serial((std::istreambuf_iterator<char>(file_sgs_serial)), std::istreambuf_iterator<char>());

	// if valid S/N
	if (serial.size() == 7)
	{
		// store it and print it
		sgs_serial = std::stoi(serial);
		std::cout << "SGS S/N: " << sgs_serial << std::endl;

		// talk to sgs
		std::stringstream usb_str;
		usb_str << "USB::0x0AAD::0x0088::" << sgs_serial << "::INSTR";
		ViStatus status = rssgs_init((char*)(usb_str.str().c_str()), 1, 0, &sgs_handle);

		// if sgs alive
		if (status == VI_SUCCESS)
		{
			// change directory to /var/user
			rssgs_MMEMoryChangeDirectory(sgs_handle, (ViString)"/var/user");

			// read catalog
			catalog();

			// process arguments or show menu
			if (argc > 1)
				upload_files(argc, argv);
			else
			{
				int option = 0;
				while (option != 9)
					option = menu();
			}

			// close sgs
			rssgs_close(sgs_handle);
		}
		else
			printf("Unable to talk to SGS (%08X).\n", status);
	}
	else
		printf("Unable to find USB device\n");

	return 0;
}

