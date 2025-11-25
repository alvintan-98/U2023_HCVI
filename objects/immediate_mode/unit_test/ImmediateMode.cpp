////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <UTL_ImmediateMode.h>
#include <object_load.hxx>
#include <iostream>
#include <string>

TEST(ImmediateModeTesting)
{
	UTL_ImmediateMode *imo = new(BASE_SHMINFO) UTL_ImmediateMode("imo_test");
	CHECK(imo != NULL);
	if(imo == NULL)
		return;

	const char* path[] = {"/tmp/libImm",
						  "/tmp/libImm/1",
						  "/tmp/libImm/2",
						  "/tmp/libImm/3"};

	const char* flag[] = {"flag1",
						  "flag2",
						  "flag3",
						  "flag4"};

	const char* file = "/tmp/libImm/file.cpp";

	// Check set/get build path
	imo->setBuildPath(path[0]);
	CHECK(strcmp(path[0], imo->getBuildPath()) == 0);

	// Check set/get immediate file path
	imo->setImmediateFilePath(file);
	CHECK(strcmp(file, imo->getImmediateFilePath()) == 0);

	//*******************************************
	//**** Check set/get immediate file path ****
	//*******************************************

	// Check Add/Num/Insert/Replace/Move/Clear include paths
	// Check add and num functions
	CHECK(imo->addIncludePath(path[0]));
	CHECK(strcmp(path[0], imo->getIncludePath(0)) == 0);// Check the path value
	CHECK(imo->getNumIncludePaths() == 1);// Check path quantity
	//Check duplication support
	CHECK(imo->addIncludePath(path[0], false));
	CHECK(imo->getNumIncludePaths() == 1);// Check path quantity
	CHECK(imo->addIncludePath(path[0], true));
	CHECK(imo->getNumIncludePaths() == 2);// Check path quantity

	// Check remove function
	CHECK(imo->removeIncludePath(0));
	CHECK(imo->removeIncludePath(0));

	CHECK(imo->getNumIncludePaths() == 0);// Check path quantity
	for(int i = 0; i < 4; i++)
	{
		CHECK(imo->addIncludePath(path[i]));
	}
	CHECK(imo->getNumIncludePaths() == 4);// Check path quantity

	// Check before move function
	CHECK(strcmp(path[0], imo->getIncludePath(0)) == 0);// Check the path value
	CHECK(strcmp(path[1], imo->getIncludePath(1)) == 0);// Check the path value
	CHECK(strcmp(path[2], imo->getIncludePath(2)) == 0);// Check the path value
	CHECK(strcmp(path[3], imo->getIncludePath(3)) == 0);// Check the path value

	// Move 2 index up starting path[0], to path[2]
	CHECK(imo->moveIncludePath(0,2,2));

	// Check after move function
	CHECK(strcmp(path[0], imo->getIncludePath(2)) == 0);// Check the path value
	CHECK(strcmp(path[1], imo->getIncludePath(3)) == 0);// Check the path value
	CHECK(strcmp(path[2], imo->getIncludePath(0)) == 0);// Check the path value
	CHECK(strcmp(path[3], imo->getIncludePath(1)) == 0);// Check the path value

	// Check insert function
	// Insert can add element with non existing index or replace existing element
	CHECK(imo->insertIncludePath(0, path[0]));
	CHECK(strcmp(path[0], imo->getIncludePath(0)) == 0);// Check the path value

	CHECK(imo->insertIncludePath(4, path[0]));
	CHECK(strcmp(path[0], imo->getIncludePath(4)) == 0);// Check the path value
	CHECK(imo->getNumIncludePaths() == 5);// Check path quantity
	
	// Check replace function
	// Replace can not add element with non existing index, itcan only replace existing element
	CHECK(imo->replaceIncludePath(0, path[3]));
	CHECK(strcmp(path[3], imo->getIncludePath(0)) == 0);// Check the path value

	CHECK(imo->replaceIncludePath(5, path[0]) == false);
	CHECK(imo->getNumIncludePaths() == 5);// Check path quantity

	CHECK(imo->clearIncludePaths());
	CHECK(imo->getNumIncludePaths() == 0);// Check path quantity

	//****************  END  ********************
	//**** Check set/get immediate file path ****
	//*******************************************

	//*******************************************
	//******** Check set/get linker path ********
	//*******************************************

	// Check Add/Num/Insert/Replace/Move/Clear linker paths
	// Check add and num functions
	CHECK(imo->addLinkerPath(path[0]));
	CHECK(strcmp(path[0], imo->getLinkerPath(0)) == 0);// Check the path value
	CHECK(imo->getNumLinkerPaths() == 1);// Check path quantity
	//Check duplication support
	CHECK(imo->addLinkerPath(path[0], false));
	CHECK(imo->getNumLinkerPaths() == 1);// Check path quantity
	CHECK(imo->addLinkerPath(path[0], true));
	CHECK(imo->getNumLinkerPaths() == 2);// Check path quantity

	// Check remove function
	CHECK(imo->removeLinkerPath(0));
	CHECK(imo->removeLinkerPath(0));

	CHECK(imo->getNumLinkerPaths() == 0);// Check path quantity
	for(int i = 0; i < 4; i++)
	{
		CHECK(imo->addLinkerPath(path[i]));
	}
	CHECK(imo->getNumLinkerPaths() == 4);// Check path quantity

	// Check before move function
	CHECK(strcmp(path[0], imo->getLinkerPath(0)) == 0);// Check the path value
	CHECK(strcmp(path[1], imo->getLinkerPath(1)) == 0);// Check the path value
	CHECK(strcmp(path[2], imo->getLinkerPath(2)) == 0);// Check the path value
	CHECK(strcmp(path[3], imo->getLinkerPath(3)) == 0);// Check the path value

	// Move 2 index up starting path[0], to path[2]
	CHECK(imo->moveLinkerPath(0,2,2));

	// Check after move function
	CHECK(strcmp(path[0], imo->getLinkerPath(2)) == 0);// Check the path value
	CHECK(strcmp(path[1], imo->getLinkerPath(3)) == 0);// Check the path value
	CHECK(strcmp(path[2], imo->getLinkerPath(0)) == 0);// Check the path value
	CHECK(strcmp(path[3], imo->getLinkerPath(1)) == 0);// Check the path value

	// Check insert function
	// Insert can add element with non existing index or replace existing element
	CHECK(imo->insertLinkerPath(0, path[0]));
	CHECK(strcmp(path[0], imo->getLinkerPath(0)) == 0);// Check the path value

	CHECK(imo->insertLinkerPath(4, path[0]));
	CHECK(strcmp(path[0], imo->getLinkerPath(4)) == 0);// Check the path value
	CHECK(imo->getNumLinkerPaths() == 5);// Check path quantity
	
	// Check replace function
	// Replace can not add element with non existing index, itcan only replace existing element
	CHECK(imo->replaceLinkerPath(0, path[3]));
	CHECK(strcmp(path[3], imo->getLinkerPath(0)) == 0);// Check the path value

	CHECK(imo->replaceLinkerPath(5, path[0]) == false);
	CHECK(imo->getNumLinkerPaths() == 5);// Check path quantity

	CHECK(imo->clearLinkerPaths());
	CHECK(imo->getNumLinkerPaths() == 0);// Check path quantity

	//****************  END  ********************
	//******** Check set/get linker path ********
	//*******************************************

	
	//*******************************************
	//******** Check set/get linker flag ********
	//*******************************************

	// Check Add/Num/Insert/Replace/Move/Clear linker flags
	// Check add and num functions
	CHECK(imo->addLinkerFlag(flag[0]));
	CHECK(strcmp(flag[0], imo->getLinkerFlag(0)) == 0);// Check the flag value
	CHECK(imo->getNumLinkerFlags() == 1);// Check flag quantity

	// Check remove function
	CHECK(imo->removeLinkerFlag(0));
	CHECK(imo->getNumLinkerFlags() == 0);// Check flag quantity
	for(int i = 0; i < 4; i++)
	{
		CHECK(imo->addLinkerFlag(flag[i]));
	}
	CHECK(imo->getNumLinkerFlags() == 4);// Check flag quantity

	// Check before move function
	CHECK(strcmp(flag[0], imo->getLinkerFlag(0)) == 0);// Check the flag value
	CHECK(strcmp(flag[1], imo->getLinkerFlag(1)) == 0);// Check the flag value
	CHECK(strcmp(flag[2], imo->getLinkerFlag(2)) == 0);// Check the flag value
	CHECK(strcmp(flag[3], imo->getLinkerFlag(3)) == 0);// Check the flag value

	// Move 2 index up starting flag[0], to flag[2]
	CHECK(imo->moveLinkerFlag(0,2,2));

	// Check after move function
	CHECK(strcmp(flag[0], imo->getLinkerFlag(2)) == 0);// Check the flag value
	CHECK(strcmp(flag[1], imo->getLinkerFlag(3)) == 0);// Check the flag value
	CHECK(strcmp(flag[2], imo->getLinkerFlag(0)) == 0);// Check the flag value
	CHECK(strcmp(flag[3], imo->getLinkerFlag(1)) == 0);// Check the flag value

	// Check insert function
	// Insert can add element with non existing index or replace existing element
	CHECK(imo->insertLinkerFlag(0, flag[0]));
	CHECK(strcmp(flag[0], imo->getLinkerFlag(0)) == 0);// Check the flag value

	CHECK(imo->insertLinkerFlag(4, flag[0]));
	CHECK(strcmp(flag[0], imo->getLinkerFlag(4)) == 0);// Check the flag value
	CHECK(imo->getNumLinkerFlags() == 5);// Check flag quantity
	
	// Check replace function
	// Replace can not add element with non existing index, itcan only replace existing element
	CHECK(imo->replaceLinkerFlag(0, flag[3]));
	CHECK(strcmp(flag[3], imo->getLinkerFlag(0)) == 0);// Check the flag value

	CHECK(imo->replaceLinkerFlag(5, flag[0]) == false);
	CHECK(imo->getNumLinkerFlags() == 5);// Check flag quantity

	CHECK(imo->clearLinkerFlags());
	CHECK(imo->getNumLinkerFlags() == 0);// Check flag quantity

	//****************  END  ********************
	//******** Check set/get linker flag ********
	//*******************************************

	//*******************************************
	//****** Check set/get compiler flags *******
	//*******************************************

	// Check Add/Num/Insert/Replace/Move/Clear compiler flags
	// Check add and num functions
	CHECK(imo->addCompilerFlag(flag[0]));
	CHECK(strcmp(flag[0], imo->getCompilerFlag(0)) == 0);// Check the flag value
	CHECK(imo->getNumCompilerFlags() == 1);// Check flag quantity

	// Check remove function
	CHECK(imo->removeCompilerFlag(0));
	CHECK(imo->getNumCompilerFlags() == 0);// Check flag quantity
	for(int i = 0; i < 4; i++)
	{
		CHECK(imo->addCompilerFlag(flag[i]));
	}
	CHECK(imo->getNumCompilerFlags() == 4);// Check flag quantity

	// Check before move function
	CHECK(strcmp(flag[0], imo->getCompilerFlag(0)) == 0);// Check the flag value
	CHECK(strcmp(flag[1], imo->getCompilerFlag(1)) == 0);// Check the flag value
	CHECK(strcmp(flag[2], imo->getCompilerFlag(2)) == 0);// Check the flag value
	CHECK(strcmp(flag[3], imo->getCompilerFlag(3)) == 0);// Check the flag value

	// Move 2 index up starting flag[0], to flag[2]
	CHECK(imo->moveCompilerFlag(0,2,2));

	// Check after move function
	CHECK(strcmp(flag[0], imo->getCompilerFlag(2)) == 0);// Check the flag value
	CHECK(strcmp(flag[1], imo->getCompilerFlag(3)) == 0);// Check the flag value
	CHECK(strcmp(flag[2], imo->getCompilerFlag(0)) == 0);// Check the flag value
	CHECK(strcmp(flag[3], imo->getCompilerFlag(1)) == 0);// Check the flag value

	// Check insert function
	// Insert can add element with non existing index or replace existing element
	CHECK(imo->insertCompilerFlag(0, flag[0]));
	CHECK(strcmp(flag[0], imo->getCompilerFlag(0)) == 0);// Check the flag value

	CHECK(imo->insertCompilerFlag(4, flag[0]));
	CHECK(strcmp(flag[0], imo->getCompilerFlag(4)) == 0);// Check the flag value
	CHECK(imo->getNumCompilerFlags() == 5);// Check flag quantity
	
	// Check replace function
	// Replace can not add element with non existing index, itcan only replace existing element
	CHECK(imo->replaceCompilerFlag(0, flag[3]));
	CHECK(strcmp(flag[3], imo->getCompilerFlag(0)) == 0);// Check the flag value

	CHECK(imo->replaceCompilerFlag(5, flag[0]) == false);
	CHECK(imo->getNumCompilerFlags() == 5);// Check flag quantity

	CHECK(imo->clearCompilerFlags());
	CHECK(imo->getNumCompilerFlags() == 0);// Check flag quantity

	//****************  END  ********************
	//****** Check set/get compiler flags *******
	//*******************************************

	CHECK(imo->getLoadFromFile());
	CHECK(imo->getLoadFromPath());
}

//-----------------------------------------------------------------------------
TEST(Ascii)
{
	UTL_ImmediateMode *imo = static_cast<UTL_ImmediateMode *>(TR_FindSymbol("ImmediateMode", EV_IMM_MODE));

	CHECK(imo);
	if (!imo) return;

	// remove the previous file
	unlink("save.uno");

	// Check temporary IM object save
	imo->setTemporary(true);

	// save to a file
	ObjectProcess::StandAloneSaving("save.uno", imo);
	// tc_immediatemode.uno should not be empty,
	// it means that is should not be equal to save.uno
	CHECK(system("diff -I Unison: tc_immediatemode.uno save.uno") != 0);

	// save.uno should contain only first line (Unison header...)!
	{
		std::ifstream ifs("save.uno");
		std::string buff = "";
		int lines = 0;
		while(ifs.good())
		{
			std::getline(ifs, buff);
			if(!buff.empty())
				lines++;

			if(lines > 1)
				break;
		}
		CHECK(lines == 1);
	}
	// remove the previous file
	unlink("save.uno");

	// Check reqular(non temporary) IM object save
	imo->setTemporary(false);

	// save to a file
	ObjectProcess::StandAloneSaving("save.uno", imo);

	// compare the saved file ignoring the first line
	CHECK(system("diff -I Unison: tc_immediatemode.uno save.uno") == 0);
}

LOAD_OBJECTS_RUN_ALL("tc.una")
