/*
 * Library attributes_btree_key type test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_attributes_btree_key.h"
#include "../libfshfs/libfshfs_libuna.h"

uint8_t fshfs_test_attributes_btree_key_data1[ 12 ] = {
	0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t fshfs_test_attributes_btree_key_data2[ 22 ] = {
	0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x04, 0x00, 0x74, 0x00, 0x65, 0x00, 0x73, 0x00, 0x74 };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_attributes_btree_key_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_key_initialize(
     void )
{
	libcerror_error_t *error                              = NULL;
	libfshfs_attributes_btree_key_t *attributes_btree_key = NULL;
	int result                                            = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                       = 1;
	int number_of_memset_fail_tests                       = 1;
	int test_number                                       = 0;
#endif

	/* Test regular cases
	 */
	result = libfshfs_attributes_btree_key_initialize(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes_btree_key",
	 attributes_btree_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_attributes_btree_key_free(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes_btree_key",
	 attributes_btree_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_attributes_btree_key_initialize(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	attributes_btree_key = (libfshfs_attributes_btree_key_t *) 0x12345678UL;

	result = libfshfs_attributes_btree_key_initialize(
	          &attributes_btree_key,
	          &error );

	attributes_btree_key = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfshfs_attributes_btree_key_initialize with malloc failing
		 */
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_attributes_btree_key_initialize(
		          &attributes_btree_key,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( attributes_btree_key != NULL )
			{
				libfshfs_attributes_btree_key_free(
				 &attributes_btree_key,
				 NULL );
			}
		}
		else
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSHFS_TEST_ASSERT_IS_NULL(
			 "attributes_btree_key",
			 attributes_btree_key );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfshfs_attributes_btree_key_initialize with memset failing
		 */
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_attributes_btree_key_initialize(
		          &attributes_btree_key,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( attributes_btree_key != NULL )
			{
				libfshfs_attributes_btree_key_free(
				 &attributes_btree_key,
				 NULL );
			}
		}
		else
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSHFS_TEST_ASSERT_IS_NULL(
			 "attributes_btree_key",
			 attributes_btree_key );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( attributes_btree_key != NULL )
	{
		libfshfs_attributes_btree_key_free(
		 &attributes_btree_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_attributes_btree_key_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_key_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_attributes_btree_key_free(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfshfs_attributes_btree_key_read_data function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_key_read_data(
     void )
{
	libcerror_error_t *error                              = NULL;
	libfshfs_attributes_btree_key_t *attributes_btree_key = NULL;
	int result                                            = 0;

	/* Initialize test
	 */
	result = libfshfs_attributes_btree_key_initialize(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes_btree_key",
	 attributes_btree_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfshfs_attributes_btree_key_read_data(
	          attributes_btree_key,
	          fshfs_test_attributes_btree_key_data1,
	          12,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_attributes_btree_key_read_data(
	          NULL,
	          fshfs_test_attributes_btree_key_data1,
	          12,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_key_read_data(
	          attributes_btree_key,
	          NULL,
	          12,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_key_read_data(
	          attributes_btree_key,
	          fshfs_test_attributes_btree_key_data1,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_key_read_data(
	          attributes_btree_key,
	          fshfs_test_attributes_btree_key_data1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_attributes_btree_key_free(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes_btree_key",
	 attributes_btree_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( attributes_btree_key != NULL )
	{
		libfshfs_attributes_btree_key_free(
		 &attributes_btree_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_attributes_btree_key_compare_name_with_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_key_compare_name_with_utf8_string(
     void )
{
	libcerror_error_t *error                              = NULL;
	libfshfs_attributes_btree_key_t *attributes_btree_key = NULL;
	int result                                            = 0;

	/* Initialize test
	 */
	result = libfshfs_attributes_btree_key_initialize(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attributes_btree_key_read_data(
	          attributes_btree_key,
	          fshfs_test_attributes_btree_key_data2,
	          22,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfshfs_attributes_btree_key_compare_name_with_utf8_string(
	          attributes_btree_key,
	          (uint8_t *) "test",
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_attributes_btree_key_compare_name_with_utf8_string(
	          attributes_btree_key,
	          (uint8_t *) "aaaa",
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_attributes_btree_key_compare_name_with_utf8_string(
	          attributes_btree_key,
	          (uint8_t *) "zzzz",
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_attributes_btree_key_compare_name_with_utf8_string(
	          NULL,
	          (uint8_t *) "test",
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_key_compare_name_with_utf8_string(
	          attributes_btree_key,
	          NULL,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_attributes_btree_key_free(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( attributes_btree_key != NULL )
	{
		libfshfs_attributes_btree_key_free(
		 &attributes_btree_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_attributes_btree_key_compare_name_with_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_key_compare_name_with_utf16_string(
     void )
{
	uint16_t utf16_equal[ 5 ]                             = { 't', 'e', 's', 't', 0 };
	uint16_t utf16_less[ 5 ]                              = { 'a', 'a', 'a', 'a', 0 };
	uint16_t utf16_greater[ 5 ]                           = { 'z', 'z', 'z', 'z', 0 };

	libcerror_error_t *error                              = NULL;
	libfshfs_attributes_btree_key_t *attributes_btree_key = NULL;
	int result                                            = 0;

	/* Initialize test
	 */
	result = libfshfs_attributes_btree_key_initialize(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attributes_btree_key_read_data(
	          attributes_btree_key,
	          fshfs_test_attributes_btree_key_data2,
	          22,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfshfs_attributes_btree_key_compare_name_with_utf16_string(
	          attributes_btree_key,
	          utf16_equal,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_attributes_btree_key_compare_name_with_utf16_string(
	          attributes_btree_key,
	          utf16_less,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_attributes_btree_key_compare_name_with_utf16_string(
	          attributes_btree_key,
	          utf16_greater,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_attributes_btree_key_compare_name_with_utf16_string(
	          NULL,
	          utf16_equal,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_key_compare_name_with_utf16_string(
	          attributes_btree_key,
	          NULL,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_attributes_btree_key_free(
	          &attributes_btree_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( attributes_btree_key != NULL )
	{
		libfshfs_attributes_btree_key_free(
		 &attributes_btree_key,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSHFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSHFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSHFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSHFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSHFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_key_initialize",
	 fshfs_test_attributes_btree_key_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_key_free",
	 fshfs_test_attributes_btree_key_free );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_key_read_data",
	 fshfs_test_attributes_btree_key_read_data );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_key_compare_name_with_utf8_string",
	 fshfs_test_attributes_btree_key_compare_name_with_utf8_string );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_key_compare_name_with_utf16_string",
	 fshfs_test_attributes_btree_key_compare_name_with_utf16_string );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

