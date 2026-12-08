/*
 * Library allocation_block_stream functions test program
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
#include "fshfs_test_libfdata.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_allocation_block_stream.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_extent.h"
#include "../libfshfs/libfshfs_fork_descriptor.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"

uint8_t fshfs_test_allocation_block_stream_data1[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_allocation_block_stream_initialize_from_data function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_allocation_block_stream_initialize_from_data(
     void )
{
	libcerror_error_t *error                   = NULL;
	libfdata_stream_t *allocation_block_stream = NULL;
	int result                                 = 0;

	/* Test regular cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_data(
	          &allocation_block_stream,
	          fshfs_test_allocation_block_stream_data1,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &allocation_block_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_data(
	          NULL,
	          fshfs_test_allocation_block_stream_data1,
	          16,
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

	allocation_block_stream = (libfdata_stream_t *) 0x12345678UL;

	result = libfshfs_allocation_block_stream_initialize_from_data(
	          &allocation_block_stream,
	          fshfs_test_allocation_block_stream_data1,
	          16,
	          &error );

	allocation_block_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_allocation_block_stream_initialize_from_data(
	          &allocation_block_stream,
	          fshfs_test_allocation_block_stream_data1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( allocation_block_stream != NULL )
	{
		libfdata_stream_free(
		 &allocation_block_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_allocation_block_stream_initialize_from_fork_descriptor function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_allocation_block_stream_initialize_from_fork_descriptor(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *allocation_block_stream  = NULL;
	libfshfs_fork_descriptor_t *fork_descriptor = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	size64_t stream_size                        = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->block_size = 4096;

	result = libfshfs_fork_descriptor_initialize(
	          &fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "fork_descriptor",
	 fork_descriptor );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fork_descriptor->size                        = 5000;
	fork_descriptor->number_of_blocks            = 2;
	fork_descriptor->number_of_blocks_in_extents = 2;
	fork_descriptor->extents[ 0 ][ 0 ]           = 10;
	fork_descriptor->extents[ 0 ][ 1 ]           = 2;

	/* Test regular cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          io_handle,
	          fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_get_size(
	          allocation_block_stream,
	          &stream_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "stream_size",
	 stream_size,
	 (size64_t) 5000 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &allocation_block_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          NULL,
	          io_handle,
	          fork_descriptor,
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

	allocation_block_stream = (libfdata_stream_t *) 0x12345678UL;

	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          io_handle,
	          fork_descriptor,
	          &error );

	allocation_block_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          NULL,
	          fork_descriptor,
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

	io_handle->block_size = 0;

	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          io_handle,
	          fork_descriptor,
	          &error );

	io_handle->block_size = 4096;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          io_handle,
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

	/* Test extents overflow error case
	 */
	fork_descriptor->number_of_blocks = 10;

	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          io_handle,
	          fork_descriptor,
	          &error );

	fork_descriptor->number_of_blocks = 2;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test fork descriptor size exceeding INT64_MAX
	 */
	fork_descriptor->size = (uint64_t) INT64_MAX + 1;

	result = libfshfs_allocation_block_stream_initialize_from_fork_descriptor(
	          &allocation_block_stream,
	          io_handle,
	          fork_descriptor,
	          &error );

	fork_descriptor->size = 5000;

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
	result = libfshfs_fork_descriptor_free(
	          &fork_descriptor,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "fork_descriptor",
	 fork_descriptor );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_io_handle_free(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( allocation_block_stream != NULL )
	{
		libfdata_stream_free(
		 &allocation_block_stream,
		 NULL );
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
	return( 0 );
}

/* Tests the libfshfs_allocation_block_stream_initialize_from_extents function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_allocation_block_stream_initialize_from_extents(
     void )
{
	libcdata_array_t *extents                  = NULL;
	libcerror_error_t *error                   = NULL;
	libfdata_stream_t *allocation_block_stream = NULL;
	libfshfs_extent_t *extent                  = NULL;
	libfshfs_io_handle_t *io_handle            = NULL;
	size64_t stream_size                       = 0;
	int entry_index                            = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->block_size = 4096;

	result = libcdata_array_initialize(
	          &extents,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extents",
	 extents );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_extent_initialize(
	          &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->block_number     = 10;
	extent->number_of_blocks = 2;

	result = libcdata_array_append_entry(
	          extents,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent = NULL;

	result = libfshfs_extent_initialize(
	          &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->block_number     = 20;
	extent->number_of_blocks = 2;

	result = libcdata_array_append_entry(
	          extents,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent = NULL;

	/* Test regular cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          &allocation_block_stream,
	          io_handle,
	          extents,
	          10000,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_get_size(
	          allocation_block_stream,
	          &stream_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "stream_size",
	 stream_size,
	 (size64_t) 10000 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &allocation_block_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          NULL,
	          io_handle,
	          extents,
	          10000,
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

	allocation_block_stream = (libfdata_stream_t *) 0x12345678UL;

	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          &allocation_block_stream,
	          io_handle,
	          extents,
	          10000,
	          &error );

	allocation_block_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          &allocation_block_stream,
	          NULL,
	          extents,
	          10000,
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

	io_handle->block_size = 0;

	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          &allocation_block_stream,
	          io_handle,
	          extents,
	          10000,
	          &error );

	io_handle->block_size = 4096;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          &allocation_block_stream,
	          io_handle,
	          NULL,
	          10000,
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

	/* Test data_size exceeding INT64_MAX (prevents signed overflow UB)
	 */
	result = libfshfs_allocation_block_stream_initialize_from_extents(
	          &allocation_block_stream,
	          io_handle,
	          extents,
	          (size64_t) INT64_MAX + 1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &extents,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_extent_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "extents",
	 extents );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_io_handle_free(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( allocation_block_stream != NULL )
	{
		libfdata_stream_free(
		 &allocation_block_stream,
		 NULL );
	}
	if( extent != NULL )
	{
		libfshfs_extent_free(
		 &extent,
		 NULL );
	}
	if( extents != NULL )
	{
		libcdata_array_free(
		 &extents,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_extent_free,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_allocation_block_stream_initialize_from_compressed_stream function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_allocation_block_stream_initialize_from_compressed_stream(
     void )
{
	libcerror_error_t *error                              = NULL;
	libfdata_stream_t *allocation_block_stream            = NULL;
	libfdata_stream_t *compressed_allocation_block_stream = NULL;
	int result                                            = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                       = 6;
	int test_number                                       = 0;
#endif

	/* Initialize compressed stream
	 */
	result = libfshfs_allocation_block_stream_initialize_from_data(
	          &compressed_allocation_block_stream,
	          fshfs_test_allocation_block_stream_data1,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (ownership transferred and pointer cleared)
	 */
	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          &allocation_block_stream,
	          &compressed_allocation_block_stream,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &allocation_block_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_allocation_block_stream_initialize_from_data(
	          &compressed_allocation_block_stream,
	          fshfs_test_allocation_block_stream_data1,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          NULL,
	          &compressed_allocation_block_stream,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	allocation_block_stream = (libfdata_stream_t *) 0x12345678UL;

	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          &allocation_block_stream,
	          &compressed_allocation_block_stream,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
	          &error );

	allocation_block_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          &allocation_block_stream,
	          NULL,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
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

	/* Test uncompressed_data_size exceeding INT64_MAX (CWE-415 regression test)
	 */
	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          &allocation_block_stream,
	          &compressed_allocation_block_stream,
	          (size64_t) INT64_MAX + 1,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "allocation_block_stream",
	 allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test unsupported compression method
	 */
	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          &allocation_block_stream,
	          &compressed_allocation_block_stream,
	          16,
	          -1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_free(
	          &compressed_allocation_block_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "compressed_allocation_block_stream",
	 compressed_allocation_block_stream );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test *compressed_allocation_block_stream == NULL
	 */
	result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
	          &allocation_block_stream,
	          &compressed_allocation_block_stream,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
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

#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfshfs_allocation_block_stream_initialize_from_data(
		          &compressed_allocation_block_stream,
		          fshfs_test_allocation_block_stream_data1,
		          16,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libfshfs_allocation_block_stream_initialize_from_compressed_stream with malloc failing
		 */
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_allocation_block_stream_initialize_from_compressed_stream(
		          &allocation_block_stream,
		          &compressed_allocation_block_stream,
		          16,
		          LIBFSHFS_COMPRESSION_METHOD_RAW,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( allocation_block_stream != NULL )
			{
				libfdata_stream_free(
				 &allocation_block_stream,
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
			 "allocation_block_stream",
			 allocation_block_stream );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		if( compressed_allocation_block_stream != NULL )
		{
			result = libfdata_stream_free(
			          &compressed_allocation_block_stream,
			          &error );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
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
	if( allocation_block_stream != NULL )
	{
		libfdata_stream_free(
		 &allocation_block_stream,
		 NULL );
	}
	if( compressed_allocation_block_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_allocation_block_stream,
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
	 "libfshfs_allocation_block_stream_initialize_from_data",
	 fshfs_test_allocation_block_stream_initialize_from_data );

	FSHFS_TEST_RUN(
	 "libfshfs_allocation_block_stream_initialize_from_fork_descriptor",
	 fshfs_test_allocation_block_stream_initialize_from_fork_descriptor );

	FSHFS_TEST_RUN(
	 "libfshfs_allocation_block_stream_initialize_from_extents",
	 fshfs_test_allocation_block_stream_initialize_from_extents );

	FSHFS_TEST_RUN(
	 "libfshfs_allocation_block_stream_initialize_from_compressed_stream",
	 fshfs_test_allocation_block_stream_initialize_from_compressed_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
