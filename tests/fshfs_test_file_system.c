/*
 * Library file_system type test program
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

#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_directory_entry.h"
#include "../libfshfs/libfshfs_file_system.h"
#include "../libfshfs/libfshfs_fork_descriptor.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_system_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libfshfs_file_system_t *file_system = NULL;
	int result                          = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Test regular cases
	 */
	result = libfshfs_file_system_initialize(
	          &file_system,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_file_system_initialize(
	          NULL,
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

	file_system = (libfshfs_file_system_t *) 0x12345678UL;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          0,
	          &error );

	file_system = NULL;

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
		/* Test libfshfs_file_system_initialize with malloc failing
		 */
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_file_system_initialize(
		          &file_system,
		          0,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfshfs_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		/* Test libfshfs_file_system_initialize with memset failing
		 */
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_file_system_initialize(
		          &file_system,
		          0,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfshfs_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_system_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_file_system_free(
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

/* Tests the libfshfs_file_system read and lookup error cases
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_system_functions(
     void )
{
	uint16_t utf16_name[ 5 ]                       = { 't', 'e', 's', 't', 0 };
	uint16_t utf16_path[ 6 ]                       = { '/', 't', 'e', 's', 't', 0 };

	libcdata_array_t *array                        = NULL;
	libcerror_error_t *error                       = NULL;
	libfshfs_directory_entry_t *directory_entry    = NULL;
	libfshfs_file_system_t *file_system            = NULL;
	libfshfs_fork_descriptor_t *fork_descriptor    = NULL;
	libfshfs_io_handle_t *io_handle                = NULL;
	int result                                     = 0;

	/* Initialize test
	 */
	result = libfshfs_file_system_initialize(
	          &file_system,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_fork_descriptor_initialize(
	          &fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_*_file error cases
	 */
	result = libfshfs_file_system_read_attributes_file(
	          NULL,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_catalog_file(
	          NULL,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_extents_file(
	          NULL,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test empty fork descriptor (size == 0)
	 */
	io_handle->block_size = 4096;

	result = libfshfs_file_system_read_attributes_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test attributes file already set
	 */
	result = libfshfs_file_system_read_attributes_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_extents_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test extents file already set
	 */
	result = libfshfs_file_system_read_extents_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test empty catalog fork and already set
	 */
	result = libfshfs_file_system_read_catalog_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_read_catalog_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Re-initialize file_system to test fork_descriptor == NULL, io_handle == NULL,
	 * and extents overflow error paths
	 */
	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_initialize(
	          &file_system,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_read_attributes_file(
	          file_system,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_catalog_file(
	          file_system,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_extents_file(
	          file_system,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test io_handle == NULL triggering read_file_io_handle failure + on_error cleanup
	 */
	result = libfshfs_file_system_read_attributes_file(
	          file_system,
	          NULL,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_catalog_file(
	          file_system,
	          NULL,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_extents_file(
	          file_system,
	          NULL,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test extents overflow error paths in read_attributes_file, read_catalog_file, get_extents
	 */
	fork_descriptor->number_of_blocks            = 10;
	fork_descriptor->number_of_blocks_in_extents = 1;

	result = libfshfs_file_system_read_attributes_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_read_catalog_file(
	          file_system,
	          io_handle,
	          NULL,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_extents(
	          file_system,
	          NULL,
	          16,
	          LIBFSHFS_FORK_TYPE_DATA,
	          fork_descriptor,
	          &array,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	fork_descriptor->number_of_blocks            = 0;
	fork_descriptor->number_of_blocks_in_extents = 0;

	/* Test NULL output pointer error cases on lookups
	 */
	result = libfshfs_file_system_get_directory_entry_by_utf8_name(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          (uint8_t *) "test",
	          4,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf8_path(
	          file_system,
	          io_handle,
	          NULL,
	          (uint8_t *) "/test",
	          5,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf16_name(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          utf16_name,
	          4,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf16_path(
	          file_system,
	          io_handle,
	          NULL,
	          utf16_path,
	          5,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entries(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid UTF-8/UTF-16 name causing hash failure
	 */
	result = libfshfs_file_system_get_directory_entry_by_utf8_name(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          NULL,
	          4,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf16_name(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          NULL,
	          4,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory_entry_by_identifier error cases
	 */
	result = libfshfs_file_system_get_directory_entry_by_identifier(
	          NULL,
	          io_handle,
	          NULL,
	          2,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_identifier(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_indirect_node_directory_entry_by_identifier error cases
	 */
	result = libfshfs_file_system_get_indirect_node_directory_entry_by_identifier(
	          NULL,
	          io_handle,
	          NULL,
	          2,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_indirect_node_directory_entry_by_identifier(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory_entry_by_utf8_name error cases
	 */
	result = libfshfs_file_system_get_directory_entry_by_utf8_name(
	          NULL,
	          io_handle,
	          NULL,
	          2,
	          (uint8_t *) "test",
	          4,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf8_name(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          (uint8_t *) "test",
	          4,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory_entry_by_utf8_path error cases
	 */
	result = libfshfs_file_system_get_directory_entry_by_utf8_path(
	          NULL,
	          io_handle,
	          NULL,
	          (uint8_t *) "/test",
	          5,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf8_path(
	          file_system,
	          io_handle,
	          NULL,
	          (uint8_t *) "/test",
	          5,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory_entry_by_utf16_name error cases
	 */
	result = libfshfs_file_system_get_directory_entry_by_utf16_name(
	          NULL,
	          io_handle,
	          NULL,
	          2,
	          utf16_name,
	          4,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf16_name(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          utf16_name,
	          4,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory_entry_by_utf16_path error cases
	 */
	result = libfshfs_file_system_get_directory_entry_by_utf16_path(
	          NULL,
	          io_handle,
	          NULL,
	          utf16_path,
	          5,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entry_by_utf16_path(
	          file_system,
	          io_handle,
	          NULL,
	          utf16_path,
	          5,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory_entries error cases
	 */
	result = libfshfs_file_system_get_directory_entries(
	          NULL,
	          io_handle,
	          NULL,
	          2,
	          &array,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_directory_entries(
	          file_system,
	          io_handle,
	          NULL,
	          2,
	          &array,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_extents error cases
	 */
	result = libfshfs_file_system_get_extents(
	          NULL,
	          NULL,
	          16,
	          LIBFSHFS_FORK_TYPE_DATA,
	          fork_descriptor,
	          &array,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_extents(
	          file_system,
	          NULL,
	          16,
	          LIBFSHFS_FORK_TYPE_DATA,
	          NULL,
	          &array,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_extents(
	          file_system,
	          NULL,
	          16,
	          LIBFSHFS_FORK_TYPE_DATA,
	          fork_descriptor,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_attributes error cases
	 */
	result = libfshfs_file_system_get_attributes(
	          NULL,
	          NULL,
	          16,
	          &array,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_system_get_attributes(
	          file_system,
	          NULL,
	          16,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_fork_descriptor_free(
	          &fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_free(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_free(
	          &file_system,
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
	if( fork_descriptor != NULL )
	{
		libfshfs_fork_descriptor_free(
		 &fork_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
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
	 "libfshfs_file_system_initialize",
	 fshfs_test_file_system_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_file_system_free",
	 fshfs_test_file_system_free );

	FSHFS_TEST_RUN(
	 "libfshfs_file_system_functions",
	 fshfs_test_file_system_functions );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

