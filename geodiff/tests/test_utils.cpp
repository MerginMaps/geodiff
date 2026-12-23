/*
 GEODIFF - MIT License
 Copyright (C) 2021 Martin Dobias
*/

#include "gtest/gtest.h"
#include "geodiff_testutils.hpp"
#include "geodiff.h"

#include "geodiffutils.hpp"

#include <fstream>

TEST( UtilsTest, test_unicode )
{
  std::string diffSource = pathjoin( testdir(), "utf_test_ščé", "changes.diff" );
  std::string json = pathjoin( tmpdir(), "čúčo.json" );

  // test whether unicode characters are working
  EXPECT_EQ( GEODIFF_listChanges( testContext(), diffSource.c_str(), json.c_str() ), GEODIFF_SUCCESS );

  // make sure our test util functions can deal with unicode
  EXPECT_TRUE( fileexists( json ) );
  EXPECT_FALSE( isFileEmpty( json ) );
  EXPECT_TRUE( fileContains( json, "geodiff" ) );

  printFileToStdout( "CUCO.JSON", json );
}

TEST( UtilsTest, test_random_string_ignores_rand_state )
{
  // every new process starts with the same rand() state
  srand( 1 );
  std::string first = randomString( 6 );
  srand( 1 );
  std::string second = randomString( 6 );

  EXPECT_EQ( first.size(), 6 );
  EXPECT_NE( first, second );
}

TEST( UtilsTest, test_make_copy_tmp_file_ignores_rand_state )
{
  makedir( pathjoin( tmpdir(), "test_make_copy_tmp_file" ) );
  std::string source = pathjoin( testdir(), "base.gpkg" );
  std::string output = pathjoin( tmpdir(), "test_make_copy_tmp_file", "copy.gpkg" );

  // stands for the temporary file of another process with the same rand() state
  srand( 1 );
  std::string otherFile = tmpdir() + "geodiff_changeset" + std::to_string( rand() );
  std::ofstream( otherFile ) << "other process";
  ASSERT_TRUE( fileexists( otherFile ) );

  srand( 1 );
  EXPECT_EQ( GEODIFF_makeCopy( testContext(), "sqlite", "", source.c_str(), "sqlite", "", output.c_str() ), GEODIFF_SUCCESS );

  // neither overwritten nor removed
  EXPECT_TRUE( fileContains( otherFile, "other process" ) );
  remove( otherFile.c_str() );
}

#ifdef WIN32
TEST( UtilsTest, test_path_to_extended )
{
  EXPECT_EQ( pathToExtended( "C:\\data\\a.gpkg" ), L"\\\\?\\C:\\data\\a.gpkg" );
  EXPECT_EQ( pathToExtended( "\\\\server\\share\\data\\a.gpkg" ), L"\\\\?\\UNC\\server\\share\\data\\a.gpkg" );
  EXPECT_EQ( pathToExtended( "//server/share/data/a.gpkg" ), L"\\\\?\\UNC\\server\\share\\data\\a.gpkg" );
  EXPECT_EQ( pathToExtended( "\\\\?\\C:\\data\\a.gpkg" ), L"\\\\?\\C:\\data\\a.gpkg" );
  EXPECT_EQ( pathToExtended( "\\\\?\\UNC\\server\\share\\a.gpkg" ), L"\\\\?\\UNC\\server\\share\\a.gpkg" );
}
#endif

int main( int argc, char **argv )
{
  testing::InitGoogleTest( &argc, argv );
  init_test();
  int ret =  RUN_ALL_TESTS();
  finalize_test();
  return ret;
}
