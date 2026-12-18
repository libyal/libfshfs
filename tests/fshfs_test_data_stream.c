/*
 * Library data_stream type test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_functions.h"
#include "fshfs_test_libbfio.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_data_stream.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_file_system.h"
#include "../libfshfs/libfshfs_fork_descriptor.h"
#include "../libfshfs/libfshfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_data_stream_initialize and access functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_data_stream_operations(
     void )
{
	uint8_t buffer[ 32 ];
	uint8_t volume_data[ 1024 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libfshfs_data_stream_t *data_stream         = NULL;
	libfshfs_file_system_t *file_system         = NULL;
	libfshfs_fork_descriptor_t *fork_descriptor = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	size64_t extent_size                        = 0;
	size64_t size                               = 0;
	ssize_t read_count                          = 0;
	off64_t extent_offset                       = 0;
	off64_t offset                              = 0;
	uint32_t extent_flags                       = 0;
	int byte_index                              = 0;
	int number_of_extents                       = 0;
	int result                                  = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 8;
	int number_of_memset_fail_tests             = 2;
	int test_number                             = 0;
#endif

	if( memory_set(
	     volume_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	for( byte_index = 0;
	     byte_index < 32;
	     byte_index++ )
	{
		volume_data[ 512 + byte_index ] = (uint8_t) byte_index;
	}
	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          1024,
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

	io_handle->block_size = 512;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          0,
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

	fork_descriptor->size                        = 32;
	fork_descriptor->number_of_blocks            = 1;
	fork_descriptor->number_of_blocks_in_extents = 1;
	fork_descriptor->extents[ 0 ][ 0 ]           = 1;
	fork_descriptor->extents[ 0 ][ 1 ]           = 1;

	/* Test initialize
	 */
	result = libfshfs_data_stream_initialize(
	          &data_stream,
	          io_handle,
	          file_io_handle,
	          file_system,
	          100,
	          fork_descriptor,
	          LIBFSHFS_FORK_TYPE_DATA,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_size
	 */
	result = libfshfs_data_stream_get_size(
	          data_stream,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 32 );

	/* Test read_buffer
	 */
	read_count = libfshfs_data_stream_read_buffer(
	              data_stream,
	              buffer,
	              16,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          buffer,
	          &( volume_data[ 512 ] ),
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_offset
	 */
	result = libfshfs_data_stream_get_offset(
	          data_stream,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 16 );

	/* Test seek_offset
	 */
	offset = libfshfs_data_stream_seek_offset(
	          data_stream,
	          4,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 4 );

	/* Test read_buffer_at_offset
	 */
	read_count = libfshfs_data_stream_read_buffer_at_offset(
	              data_stream,
	              buffer,
	              12,
	              8,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 12 );

	result = memory_compare(
	          buffer,
	          &( volume_data[ 520 ] ),
	          12 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_number_of_extents and get_extent_by_index
	 */
	result = libfshfs_data_stream_get_number_of_extents(
	          data_stream,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libfshfs_data_stream_get_extent_by_index(
	          data_stream,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "extent_offset",
	 extent_offset,
	 (off64_t) 512 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent_size",
	 extent_size,
	 (size64_t) 512 );

	/* Test error cases on invalid arguments
	 */
	result = libfshfs_data_stream_get_size(
	          NULL,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_data_stream_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_data_stream_read_buffer_at_offset(
	              NULL,
	              buffer,
	              16,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfshfs_data_stream_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_number_of_extents(
	          NULL,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_extent_by_index(
	          data_stream,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_size(
	          data_stream,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_offset(
	          data_stream,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_data_stream_read_buffer(
	              data_stream,
	              NULL,
	              16,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_data_stream_read_buffer_at_offset(
	              data_stream,
	              NULL,
	              16,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfshfs_data_stream_seek_offset(
	          data_stream,
	          0,
	          -1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_number_of_extents(
	          data_stream,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_extent_by_index(
	          NULL,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_extent_by_index(
	          data_stream,
	          0,
	          NULL,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_extent_by_index(
	          data_stream,
	          0,
	          &extent_offset,
	          NULL,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_get_extent_by_index(
	          data_stream,
	          0,
	          &extent_offset,
	          &extent_size,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test initialize already set
	 */
	result = libfshfs_data_stream_initialize(
	          &data_stream,
	          io_handle,
	          file_io_handle,
	          file_system,
	          100,
	          fork_descriptor,
	          LIBFSHFS_FORK_TYPE_DATA,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_data_stream_free(
	          &data_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "data_stream",
	 data_stream );

	result = libfshfs_data_stream_initialize(
	          &data_stream,
	          NULL,
	          file_io_handle,
	          file_system,
	          100,
	          fork_descriptor,
	          LIBFSHFS_FORK_TYPE_DATA,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_initialize(
	          &data_stream,
	          io_handle,
	          file_io_handle,
	          NULL,
	          100,
	          fork_descriptor,
	          LIBFSHFS_FORK_TYPE_DATA,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_data_stream_initialize(
		          &data_stream,
		          io_handle,
		          file_io_handle,
		          file_system,
		          100,
		          fork_descriptor,
		          LIBFSHFS_FORK_TYPE_DATA,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( data_stream != NULL )
			{
				libfshfs_data_stream_free(
				 &data_stream,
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
			 "data_stream",
			 data_stream );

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
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_data_stream_initialize(
		          &data_stream,
		          io_handle,
		          file_io_handle,
		          file_system,
		          100,
		          fork_descriptor,
		          LIBFSHFS_FORK_TYPE_DATA,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( data_stream != NULL )
			{
				libfshfs_data_stream_free(
				 &data_stream,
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
			 "data_stream",
			 data_stream );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = libfshfs_data_stream_initialize(
	          NULL,
	          io_handle,
	          file_io_handle,
	          file_system,
	          100,
	          fork_descriptor,
	          LIBFSHFS_FORK_TYPE_DATA,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_initialize(
	          &data_stream,
	          io_handle,
	          file_io_handle,
	          file_system,
	          100,
	          fork_descriptor,
	          0x55,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_fork_descriptor_free(
	          &fork_descriptor,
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

	result = libfshfs_io_handle_free(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfshfs_data_stream_free(
		 &data_stream,
		 NULL );
	}
	if( fork_descriptor != NULL )
	{
		libfshfs_fork_descriptor_free(
		 &fork_descriptor,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

/* Tests the libfshfs_data_stream_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_data_stream_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_data_stream_free(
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
	 "libfshfs_data_stream_operations",
	 fshfs_test_data_stream_operations );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	FSHFS_TEST_RUN(
	 "libfshfs_data_stream_free",
	 fshfs_test_data_stream_free );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
