/*
 * Library btree_file type test program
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

#include "../libfshfs/libfshfs_btree_file.h"
#include "../libfshfs/libfshfs_btree_node.h"
#include "../libfshfs/libfshfs_btree_node_cache.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_extent.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_btree_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_file_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfshfs_btree_file_t *btree_file = NULL;
	int result                        = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 3;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfshfs_btree_file_initialize(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "btree_file",
	 btree_file );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_file_free(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "btree_file",
	 btree_file );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_btree_file_initialize(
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

	btree_file = (libfshfs_btree_file_t *) 0x12345678UL;

	result = libfshfs_btree_file_initialize(
	          &btree_file,
	          &error );

	btree_file = NULL;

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
		/* Test libfshfs_btree_file_initialize with malloc failing
		 */
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_btree_file_initialize(
		          &btree_file,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( btree_file != NULL )
			{
				libfshfs_btree_file_free(
				 &btree_file,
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
			 "btree_file",
			 btree_file );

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
		/* Test libfshfs_btree_file_initialize with memset failing
		 */
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_btree_file_initialize(
		          &btree_file,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( btree_file != NULL )
			{
				libfshfs_btree_file_free(
				 &btree_file,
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
			 "btree_file",
			 btree_file );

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
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_btree_file_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_btree_file_free(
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

/* Builds a minimal 2-node (1024-byte) B-tree file image
 * Node 0: header node (node_size=512, root_node_number=1, total_nodes=2)
 * Node 1: empty leaf node
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_file_build_image(
     uint8_t *image_data,
     size_t image_size )
{
	void *memset_result = NULL;

	if( ( image_data == NULL )
	 || ( image_size < 1024 ) )
	{
		return( 0 );
	}
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 image_size );

	if( memset_result == NULL )
	{
		return( 0 );
	}
	/* Node 0 descriptor: type = header (1), number_of_records = 3
	 */
	image_data[ 8 ]  = LIBFSHFS_BTREE_NODE_TYPE_HEADER_NODE;
	image_data[ 11 ] = 3;

	/* Header record at offset 14: depth = 1, root_node_number = 1,
	 * first_leaf_node_number = 1, last_leaf_node_number = 1,
	 * node_size = 512 (0x0200), total_number_of_nodes = 2
	 */
	image_data[ 14 + 1 ]  = 1;
	image_data[ 14 + 5 ]  = 1;
	image_data[ 14 + 13 ] = 1;
	image_data[ 14 + 17 ] = 1;
	image_data[ 14 + 18 ] = 0x02;
	image_data[ 14 + 19 ] = 0x00;
	image_data[ 14 + 25 ] = 2;

	/* Node 1 descriptor at offset 512: type = leaf (0xff), number_of_records = 0
	 */
	image_data[ 512 + 8 ] = LIBFSHFS_BTREE_NODE_TYPE_LEAF_NODE;

	/* Record 0 end offset at end of node 1
	 */
	image_data[ 1022 ] = 0x00;
	image_data[ 1023 ] = 14;

	return( 1 );
}

/* Tests the libfshfs_btree_file_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_file_read_file_io_handle(
     void )
{
	uint8_t btree_data[ 1024 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfshfs_btree_file_t *btree_file = NULL;
	libfshfs_extent_t *extent         = NULL;
	libfshfs_io_handle_t *io_handle   = NULL;
	int entry_index                   = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = fshfs_test_btree_file_build_image(
	          btree_data,
	          1024 );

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

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->block_size = 512;

	result = libfshfs_btree_file_initialize(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "btree_file",
	 btree_file );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          btree_data,
	          1024,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case with size == 0
	 */
	btree_file->size = 0;

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with empty extents array
	 */
	btree_file->size = 1024;

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	/* Test error case with NULL extent entry
	 */
	result = libcdata_array_append_entry(
	          btree_file->extents,
	          &entry_index,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	result = libcdata_array_empty(
	          btree_file->extents,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Add valid extent (block 0, 2 blocks)
	 */
	result = libfshfs_extent_initialize(
	          &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->block_number     = 0;
	extent->number_of_blocks = 2;

	result = libcdata_array_append_entry(
	          btree_file->extents,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent = NULL;

	/* Test error case with unsupported header node type
	 */
	btree_data[ 8 ] = LIBFSHFS_BTREE_NODE_TYPE_LEAF_NODE;

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	btree_data[ 8 ] = LIBFSHFS_BTREE_NODE_TYPE_HEADER_NODE;

	/* Test error case with invalid node size (0) in header
	 */
	btree_data[ 14 + 18 ] = 0x00;
	btree_data[ 14 + 19 ] = 0x00;

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	btree_data[ 14 + 18 ] = 0x02;
	btree_data[ 14 + 19 ] = 0x00;

	/* Test regular case reading valid B-tree header and node vector
	 */
	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: node_vector already set
	 */
	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	/* Test error cases: NULL arguments and block_size == 0
	 */
	result = libfshfs_btree_file_read_file_io_handle(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libfshfs_btree_file_free(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_file_initialize(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          NULL,
	          file_io_handle,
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

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	io_handle->block_size = 512;

	/* Clean up file IO handle
	 */
	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test data too small (< 512 bytes)
	 */
	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          btree_data,
	          64,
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

	extent->block_number     = 0;
	extent->number_of_blocks = 1;

	result = libcdata_array_append_entry(
	          btree_file->extents,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent           = NULL;
	btree_file->size = 512;

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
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

	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libfshfs_btree_file_free(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "btree_file",
	 btree_file );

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
	if( extent != NULL )
	{
		libfshfs_extent_free(
		 &extent,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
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

/* Tests the libfshfs_btree_file_get_node_by_number and libfshfs_btree_file_get_root_node functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_file_get_node(
     void )
{
	uint8_t btree_data[ 1024 ];

	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libfshfs_btree_file_t *btree_file       = NULL;
	libfshfs_btree_node_t *node             = NULL;
	libfshfs_btree_node_cache_t *node_cache = NULL;
	libfshfs_extent_t *extent               = NULL;
	libfshfs_io_handle_t *io_handle         = NULL;
	int entry_index                         = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = fshfs_test_btree_file_build_image(
	          btree_data,
	          1024 );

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

	result = libfshfs_btree_file_initialize(
	          &btree_file,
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

	extent->block_number     = 0;
	extent->number_of_blocks = 2;

	result = libcdata_array_append_entry(
	          btree_file->extents,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent           = NULL;
	btree_file->size = 1024;

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          btree_data,
	          1024,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_file_read_file_io_handle(
	          btree_file,
	          io_handle,
	          file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_cache_initialize(
	          &node_cache,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfshfs_btree_file_get_root_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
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

	node = NULL;

	result = libfshfs_btree_file_get_node_by_number(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          1,
	          1,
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

	node = NULL;

	/* Test error cases for get_node_by_number
	 */
	result = libfshfs_btree_file_get_node_by_number(
	          NULL,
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

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_file_get_node_by_number(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          0,
	          1,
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

	result = libfshfs_btree_file_get_node_by_number(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          9,
	          1,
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

	result = libfshfs_btree_file_get_node_by_number(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          1,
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

	/* Test error cases for get_root_node
	 */
	result = libfshfs_btree_file_get_root_node(
	          NULL,
	          file_io_handle,
	          node_cache,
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

	btree_file->header->root_node_number = 99;

	result = libfshfs_btree_file_get_root_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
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

	/* Clean up
	 */
	result = libfshfs_btree_node_cache_free(
	          &node_cache,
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

	result = libfshfs_btree_file_free(
	          &btree_file,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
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
	 "libfshfs_btree_file_initialize",
	 fshfs_test_btree_file_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_file_free",
	 fshfs_test_btree_file_free );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_file_read_file_io_handle",
	 fshfs_test_btree_file_read_file_io_handle );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_file_get_node",
	 fshfs_test_btree_file_get_node );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

