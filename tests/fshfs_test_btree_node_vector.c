/*
 * Library btree_node_vector type test program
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

#include "../libfshfs/libfshfs_btree_node.h"
#include "../libfshfs/libfshfs_btree_node_cache.h"
#include "../libfshfs/libfshfs_btree_node_vector.h"
#include "../libfshfs/libfshfs_extent.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_btree_node_vector_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_vector_initialize(
     void )
{
	libcerror_error_t *error                        = NULL;
	libfshfs_btree_node_vector_t *btree_node_vector = NULL;
	libfshfs_io_handle_t *io_handle                 = NULL;
	int result                                      = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 1;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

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

	/* Test regular cases
	 */
	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          io_handle,
	          4096,
	          512,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "btree_node_vector",
	 btree_node_vector );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "btree_node_vector->number_of_nodes",
	 btree_node_vector->number_of_nodes,
	 (uint32_t) 8 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_vector_free(
	          &btree_node_vector,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "btree_node_vector",
	 btree_node_vector );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test non-aligned size
	 */
	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          io_handle,
	          600,
	          512,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "btree_node_vector->number_of_nodes",
	 btree_node_vector->number_of_nodes,
	 (uint32_t) 2 );

	result = libfshfs_btree_node_vector_free(
	          &btree_node_vector,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfshfs_btree_node_vector_initialize(
	          NULL,
	          io_handle,
	          4096,
	          512,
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

	btree_node_vector = (libfshfs_btree_node_vector_t *) 0x12345678UL;

	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          io_handle,
	          4096,
	          512,
	          NULL,
	          &error );

	btree_node_vector = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          NULL,
	          4096,
	          512,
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

	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          io_handle,
	          4096,
	          0,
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

	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          io_handle,
	          UINT64_MAX,
	          512,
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

#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_btree_node_vector_initialize(
		          &btree_node_vector,
		          io_handle,
		          4096,
		          512,
		          NULL,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( btree_node_vector != NULL )
			{
				libfshfs_btree_node_vector_free(
				 &btree_node_vector,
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
			 "btree_node_vector",
			 btree_node_vector );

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

		result = libfshfs_btree_node_vector_initialize(
		          &btree_node_vector,
		          io_handle,
		          4096,
		          512,
		          NULL,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( btree_node_vector != NULL )
			{
				libfshfs_btree_node_vector_free(
				 &btree_node_vector,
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
			 "btree_node_vector",
			 btree_node_vector );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Clean up
	 */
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
	if( btree_node_vector != NULL )
	{
		libfshfs_btree_node_vector_free(
		 &btree_node_vector,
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

/* Tests the libfshfs_btree_node_vector_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_vector_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_btree_node_vector_free(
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

/* Tests the libfshfs_btree_node_vector_get_node_by_number function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_vector_get_node_by_number(
     void )
{
	uint8_t volume_data[ 1024 ];

	libbfio_handle_t *file_io_handle                = NULL;
	libcdata_array_t *extents                       = NULL;
	libcerror_error_t *error                        = NULL;
	libfshfs_btree_node_t *node                     = NULL;
	libfshfs_btree_node_cache_t *node_cache         = NULL;
	libfshfs_btree_node_vector_t *btree_node_vector = NULL;
	libfshfs_extent_t *extent                       = NULL;
	libfshfs_io_handle_t *io_handle                 = NULL;
	int entry_index                                 = 0;
	int result                                      = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 5;
	int test_number                                 = 0;
#endif

	/* Prepare a valid 512-byte B-tree leaf node at block 1 (offset 512)
	 */
	if( memory_set(
	     volume_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	/* Node descriptor at offset 512: type = 0xff (leaf), level = 1, number_of_records = 0
	 */
	volume_data[ 512 + 8 ] = 0xff;
	volume_data[ 512 + 9 ] = 0x01;
	/* Free space offset at end of 512-byte node (0x000e = 14)
	 */
	volume_data[ 1022 ] = 0x00;
	volume_data[ 1023 ] = 0x0e;

	/* Initialize test
	 */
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

	result = libcdata_array_initialize(
	          &extents,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extent_initialize(
	          &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->block_number     = 1;
	extent->number_of_blocks = 1;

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

	result = libfshfs_btree_node_cache_initialize(
	          &node_cache,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_vector_initialize(
	          &btree_node_vector,
	          io_handle,
	          512,
	          512,
	          extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case (cache miss -> read from file_io_handle)
	 */
	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          0,
	          0,
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node",
	 node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test second call (cache hit)
	 */
	node = NULL;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          0,
	          0,
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node",
	 node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_btree_node_vector_get_node_by_number(
	          NULL,
	          file_io_handle,
	          node_cache,
	          0,
	          0,
	          &node,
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

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          NULL,
	          0,
	          0,
	          &node,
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

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          -1,
	          0,
	          &node,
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

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          9,
	          0,
	          &node,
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

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          0,
	          99,
	          &node,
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

	/* Test invalid io_handle, block_size, node_size, and out-of-bounds extent
	 */
	btree_node_vector->io_handle = NULL;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          0,
	          0,
	          &node,
	          &error );

	btree_node_vector->io_handle = io_handle;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->block_size = 0;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          0,
	          0,
	          &node,
	          &error );

	io_handle->block_size = 512;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	btree_node_vector->node_size = 0;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          0,
	          0,
	          &node,
	          &error );

	btree_node_vector->node_size = 512;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test reading node at depth 1 with second extent and corrupt/missing extents
	 */
	btree_node_vector->number_of_nodes = 2;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          1,
	          1,
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test reading corrupt node (invalid number_of_records) via file_io_handle
	 */
	volume_data[ 512 + 10 ] = 0xff;
	volume_data[ 512 + 11 ] = 0xff;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          2,
	          0,
	          &node,
	          &error );

	volume_data[ 512 + 10 ] = 0x00;
	volume_data[ 512 + 11 ] = 0x00;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test missing extents array and out-of-bounds block_number
	 */
	btree_node_vector->extents = NULL;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          3,
	          0,
	          &node,
	          &error );

	btree_node_vector->extents = extents;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test second extent with NULL entry and block_number overflow
	 */
	result = libcdata_array_append_entry(
	          extents,
	          &entry_index,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          4,
	          1,
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extent_initialize(
	          &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->block_number     = 0xffffffffUL;
	extent->number_of_blocks = 1;
	io_handle->block_size    = 0x80000001UL;

	result = libcdata_array_set_entry_by_index(
	          extents,
	          1,
	          (intptr_t *) extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent = NULL;

	/* Temporarily set extent 0 blocks to 0 so extent 1 is inspected
	 */
	result = libcdata_array_get_entry_by_index(
	          extents,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->number_of_blocks = 0;

	result = libfshfs_btree_node_vector_get_node_by_number(
	          btree_node_vector,
	          file_io_handle,
	          node_cache,
	          5,
	          0,
	          &node,
	          &error );

	extent->number_of_blocks           = 1;
	extent                             = NULL;
	io_handle->block_size              = 512;
	btree_node_vector->number_of_nodes = 1;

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

		result = libfshfs_btree_node_vector_get_node_by_number(
		          btree_node_vector,
		          file_io_handle,
		          node_cache,
		          6,
		          0,
		          &node,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfshfs_btree_node_vector_free(
	          &btree_node_vector,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_cache_free(
	          &node_cache,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &extents,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_extent_free,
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
	if( btree_node_vector != NULL )
	{
		libfshfs_btree_node_vector_free(
		 &btree_node_vector,
		 NULL );
	}
	if( node_cache != NULL )
	{
		libfshfs_btree_node_cache_free(
		 &node_cache,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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
	 "libfshfs_btree_node_vector_initialize",
	 fshfs_test_btree_node_vector_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_vector_free",
	 fshfs_test_btree_node_vector_free );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_vector_get_node_by_number",
	 fshfs_test_btree_node_vector_get_node_by_number );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
