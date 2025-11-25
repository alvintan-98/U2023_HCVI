////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include "unit_test/LtxSutMacros.h"
#include "UTLAWave.h"
#include "BaseObjSupport.h"
#include "fileapi/CopyFile.h"

// Put this unit test here because the source is in /vobs/src/4gl/primitives
// and not sure where to put

using namespace UTL;

namespace {
  const char *path = "wavefiles";
  char diffCmd[1024];

  const char *getDiffCmd(const char *sample, const char *utlAWav)
  {
    // compare from the line 7 
    snprintf(diffCmd, 1024,
             "/bin/bash -c 'diff <(sed -n 7,\\$p %s/%s.awav) <(sed -n 7,\\$p %s)'",
             path, sample, utlAWav);
    return diffCmd;
  }
}

//-----------------------------------------------------------------------------
TEST(WriteFloat)
{
  FloatS1D data;
  FloatS   sampleInterval;

  //  generate fault: "file not found"
  IO.ReadWave("Sample_RRECT", WAVE_RRECT, data, sampleInterval);

  //// RRect
  // read .awav file using IO
  IO.SetWavePath(path);
  IO.ReadWave("Sample_RRECT", WAVE_RRECT, data, sampleInterval);
  CHECK_EQUAL(255, data.GetSize());

  // write .awav file using IO
  const char *sample = "Sample_RRECT_F_W";
  IO.WriteWave(sample, WAVE_RRECT, data, sampleInterval);

  // write using UTLAWave
  char utlAWav[512];
  snprintf(utlAWav, 512, "%s/utl_rrectf.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::RRect, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);

  //// CRect
  // read .awav file using IO
  IO.ReadWave("Sample_CRECT", WAVE_CRECT, data, sampleInterval);
  CHECK_EQUAL(1026, data.GetSize());

  // write .awav file using IO
  sample = "Sample_CRECT_F_W";
  IO.WriteWave(sample, WAVE_CRECT, data, sampleInterval);

  // write using UTLAWave
  snprintf(utlAWav, 512, "%s/utl_crectf.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::CRect, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);

  //// Polar
  // read .awav file using IO
  IO.ReadWave("Sample_POLAR", WAVE_POLAR, data, sampleInterval);
  CHECK_EQUAL(1026, data.GetSize());

  // write .awav file using IO
  sample = "Sample_POLAR_F_W";
  IO.WriteWave(sample, WAVE_POLAR, data, sampleInterval);

  // write using UTLAWave
  snprintf(utlAWav, 512, "%s/utl_polarf.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::Polar, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);
}

//-----------------------------------------------------------------------------
TEST(WriteUnsigned)
{
  UnsignedS1D data;
  FloatS      sampleInterval;

  //// RRect
  // read .awav file using IO
  IO.SetWavePath(path);
  IO.ReadWave("Sample_RRECT", WAVE_RRECT, data, sampleInterval);
  CHECK_EQUAL(255, data.GetSize());

  // write .awav file using IO
  const char *sample = "Sample_RRECT_U_W";
  IO.WriteWave(sample, WAVE_RRECT, data, sampleInterval);

  // write using UTLAWave
  char utlAWav[512];
  snprintf(utlAWav, 512, "%s/utl_rrectu.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::RRect, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);

  //// CRect
  // read .awav file using IO
  IO.ReadWave("Sample_CRECT", WAVE_CRECT, data, sampleInterval);
  CHECK_EQUAL(1026, data.GetSize());

  // write .awav file using IO
  sample = "Sample_CRECT_U_W";
  IO.WriteWave(sample, WAVE_CRECT, data, sampleInterval);

  // write using UTLAWave
  snprintf(utlAWav, 512, "%s/utl_crectu.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::CRect, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);

  //// Polar
  // read .awav file using IO
  IO.ReadWave("Sample_POLAR", WAVE_POLAR, data, sampleInterval);
  CHECK_EQUAL(1026, data.GetSize());

  // write .awav file using IO
  sample = "Sample_POLAR_U_W";
  IO.WriteWave(sample, WAVE_POLAR, data, sampleInterval);

  // write using UTLAWave
  snprintf(utlAWav, 512, "%s/utl_polaru.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::Polar, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);
}

//-----------------------------------------------------------------------------
TEST(WriteFloatM1D)
{
  FloatM1D data;
  FloatM   sampleInterval;

  // read site .awav files using IO
  IO.SetWavePath(path);
  IO.ReadWave("Sample_RRECT", WAVE_RRECT, data, sampleInterval);
  for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr)
    CHECK_EQUAL(255, data[*sitr].GetSize());

  // write site .awav files using IO
  const char *sample = "Sample_RRECT_F_W";
  IO.WriteWave(sample, WAVE_RRECT, data, sampleInterval);

  // write using UTLAWave
  char utlAWav[512];
  snprintf(utlAWav, 512, "%s/utl_rrectf.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::RRect, data, sampleInterval);

  // compare written files for each site
  for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
    char sampleFile[512];
    char utlFile[512];
    snprintf(sampleFile, 512, "%s_site%d", sample, *sitr);
    snprintf(utlFile, 512, "%s/utl_rrectf_site%d.awav", path, *sitr);
    CHECK(system(getDiffCmd(sampleFile, utlFile)) == 0);
  }
}

//-----------------------------------------------------------------------------
TEST(WriteUnsignedM1D)
{
  UnsignedM1D data;
  FloatM      sampleInterval;

  // read site .awav files using IO
  IO.SetWavePath(path);
  IO.ReadWave("Sample_RRECT", WAVE_RRECT, data, sampleInterval);
  for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr)
    CHECK_EQUAL(255, data[*sitr].GetSize());

  // write .site awav files using IO
  const char *sample = "Sample_RRECT_U_W";
  IO.WriteWave(sample, WAVE_RRECT, data, sampleInterval);

  // write using UTLAWave
  char utlAWav[512];
  snprintf(utlAWav, 512, "%s/utl_rrectu.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::RRect, data, sampleInterval);

  // compare written files for each site
  for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
    char sampleFile[512];
    char utlFile[512];
    snprintf(sampleFile, 512, "%s_site%d", sample, *sitr);
    snprintf(utlFile, 512, "%s/utl_rrectu_site%d.awav", path, *sitr);
    CHECK(system(getDiffCmd(sampleFile, utlFile)) == 0);
  }
}

//-----------------------------------------------------------------------------
TEST(Encrypt)
{
  // copy to an encypted file
  std::string wave = std::string(path) + "/";
  stgcore::FileAPI::CopyFile(wave + "Sample_RRECT.awav", wave + "Sample_RRECT_enc.awav",
                            stgcore::Encryption::StreamKey::UserData,
                             stgcore::FileAPI::Flags::Encrypt | stgcore::FileAPI::Flags::Overwrite);

  FloatS1D data;
  FloatS   sampleInterval;

  // read encrypted .awav file using IO
  IO.SetWavePath(path);
  IO.ReadWave("Sample_RRECT_enc", WAVE_RRECT, data, sampleInterval);
  CHECK_EQUAL(255, data.GetSize());

  // write .awav file using IO
  const char *sample = "Sample_RRECT_F_W_enc";
  IO.WriteWave(sample, WAVE_RRECT, data, sampleInterval);

  // write using UTLAWave
  char utlAWav[512];
  snprintf(utlAWav, 512, "%s/utl_rrectf_enc.awav", path);
  UTLAWave::Write(utlAWav, UTLAWave::RRect, data, sampleInterval);

  // compare written files
  CHECK(system(getDiffCmd(sample, utlAWav)) == 0);
}


//-----------------------------------------------------------------------------
bool SetupSites()
{
  SITE arr[] = { SITE_1, SITE_2, SITE_3, SITE_4 };
  utl_Sites::SetLoadedSites(arr, 4);
  return true;
}

//-----------------------------------------------------------------------------
SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
