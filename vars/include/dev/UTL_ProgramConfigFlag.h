////////////////////////////////////////////////////////////////////
// UTL_ProgramConfigFlag.h
///////////////////////////////////////////////////////////////////
// Creator: Peter Reiter
// Date: 6/18/2012
//
// This file contains a helper class for the ProgramConfig flag
// This is a flag which is set during execution of the ProgramConfig
// function and is used to lock out certain functionality that
// is not legal during execution of that function
#pragma once

//
// Store the program config flag and provide a mechanism to test it.
class ProgramConfigFlag
{
 private:
    ProgramConfigFlag() {}; // there is no reason to instantiate this class

    static bool programConfigFlag;
    static void SetProgramConfig (bool newState)
    {
	programConfigFlag = newState;
    }
    friend class EnableProgramConfig;
    friend class DisableProgramConfig;

 public:
    static bool InsideProgramConfig() { return programConfigFlag; }

};

//
// Temporarily enable the program config flag
class EnableProgramConfig {
    bool originalState;

public:
    EnableProgramConfig() : 
	originalState (ProgramConfigFlag::InsideProgramConfig())
    {
	ProgramConfigFlag::SetProgramConfig ( true );
    }
    ~EnableProgramConfig()
    {
	ProgramConfigFlag::SetProgramConfig ( originalState );
    }
};

//
// Temporarily enable the program config flag
class DisableProgramConfig {
    bool originalState;

public:
    DisableProgramConfig() : 
	originalState (ProgramConfigFlag::InsideProgramConfig())
    {
	ProgramConfigFlag::SetProgramConfig ( false );
    }
    ~DisableProgramConfig()
    {
	ProgramConfigFlag::SetProgramConfig ( originalState );
    }
};
