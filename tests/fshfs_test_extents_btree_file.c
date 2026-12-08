/*
 * Library extents_btree_file type test program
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

#include "../libfshfs/libfshfs_btree_file.h"
#include "../libfshfs/libfshfs_btree_node.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_extent.h"
#include "../libfshfs/libfshfs_extents_btree_file.h"
#include "../libfshfs/libfshfs_libcdata.h"

/* Test data for a leaf B-tree node with 3 records
 */
uint8_t fshfs_test_extents_btree_file_data1[ 188 ] = {
	/* B-tree node descriptor: leaf node with 3 records
	 */
	0x00, 0x00, 0x00, 0x00,		/* next node identifier */
	0x00, 0x00, 0x00, 0x00,		/* previous node identifier */
	0xff,					/* node type: leaf */
	0x00,					/* node level */
	0x00, 0x03,				/* number of records */
	0x00, 0x00,				/* unknown */
	/* Record 0 data: key with fork type data, identifier 25 and start block 100
	 * followed by the extents ( 100, 8 ) and ( 200, 4 )
	 */
	0x00, 0x0a,				/* key data size: 10 */
	0x00,					/* fork type: data */
	0x00,					/* unknown */
	0x00, 0x00, 0x00, 0x19,		/* identifier: 25 */
	0x00, 0x00, 0x00, 0x64,		/* start block: 100 */
	0x00, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00, 0x08,	/* extent: block 100, 8 blocks */
	0x00, 0x00, 0x00, 0xc8, 0x00, 0x00, 0x00, 0x04,	/* extent: block 200, 4 blocks */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Record 1 data: key with fork type resource, identifier 30 and start block 200
	 * followed by the extent ( 300, 2 )
	 */
	0x00, 0x0a,				/* key data size: 10 */
	0xff,					/* fork type: resource */
	0x00,					/* unknown */
	0x00, 0x00, 0x00, 0x1e,		/* identifier: 30 */
	0x00, 0x00, 0x00, 0xc8,		/* start block: 200 */
	0x00, 0x00, 0x01, 0x2c, 0x00, 0x00, 0x00, 0x02,	/* extent: block 300, 2 blocks */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Record 2 data: key with identifier 35 and insufficient record data
	 */
	0x00, 0x0a,				/* key data size: 10 */
	0x00,					/* fork type: data */
	0x00,					/* unknown */
	0x00, 0x00, 0x00, 0x23,		/* identifier: 35 */
	0x00, 0x00, 0x01, 0x90,		/* start block: 400 */
	0x00, 0x00,				/* incomplete extent data */
	/* Record offset table ( consumed backward from the end of the data )
	 */
	0x00, 0x00,				/* unused */
	0x00, 0xa6,				/* record 2 offset: 166 */
	0x00, 0x5a,				/* record 1 offset: 90 */
	0x00, 0x0e				/* record 0 offset: 14 */
};

/* Test data for an index B-tree node with 1 record containing
 * a key with an unsupported key data size
 */
uint8_t fshfs_test_extents_btree_file_data2[ 30 ] = {
	/* B-tree node descriptor: index node with 1 record
	 */
	0x00, 0x00, 0x00, 0x00,		/* next node identifier */
	0x00, 0x00, 0x00, 0x00,		/* previous node identifier */
	0x00,					/* node type: index */
	0x01,					/* node level */
	0x00, 0x01,				/* number of records */
	0x00, 0x00,				/* unknown */
	/* Record 0 data: key with an unsupported key data size
	 */
	0x00, 0x05,				/* key data size: 5 */
	0x00,					/* fork type: data */
	0x00,					/* unknown */
	0x00, 0x00, 0x00, 0x01,		/* identifier: 1 */
	0x00, 0x00, 0x00, 0x00,		/* remaining key data */
	/* Record offset table ( consumed backward from the end of the data )
	 */
	0x00, 0x00,				/* unused */
	0x00, 0x0e				/* record 0 offset: 14 */
};

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_extents_btree_file_get_key_from_node_by_index function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extents_btree_file_get_key_from_node_by_index(
     void )
{
	libcerror_error_t *error               = NULL;
	libfshfs_btree_node_t *node            = NULL;
	libfshfs_btree_node_t *index_node      = NULL;
	libfshfs_extents_btree_key_t *node_key = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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

	result = libfshfs_btree_node_read_data(
	          node,
	          fshfs_test_extents_btree_file_data1,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 0
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          0,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->data_size",
	 (size_t) node_key->data_size,
	 (size_t) 12 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "node_key->fork_type",
	 node_key->fork_type,
	 LIBFSHFS_FORK_TYPE_DATA );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 25 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->start_block",
	 node_key->start_block,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 154 );

	/* Test record 1
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          1,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->data_size",
	 (size_t) node_key->data_size,
	 (size_t) 12 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "node_key->fork_type",
	 node_key->fork_type,
	 LIBFSHFS_FORK_TYPE_RESOURCE );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 30 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->start_block",
	 node_key->start_block,
	 200 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 78 );

	/* Test record 2
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          2,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->data_size",
	 (size_t) node_key->data_size,
	 (size_t) 12 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "node_key->fork_type",
	 node_key->fork_type,
	 LIBFSHFS_FORK_TYPE_DATA );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 35 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->start_block",
	 node_key->start_block,
	 400 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 2 );

	/* Test error cases
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          3,
	          &node_key,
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

	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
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

	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          NULL,
	          0,
	          &node_key,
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

	/* Test reading a node with a record containing an unsupported
	 * key data size
	 */
	result = libfshfs_btree_node_initialize(
	          &index_node,
	          sizeof( fshfs_test_extents_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "index_node",
	 index_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          index_node,
	          fshfs_test_extents_btree_file_data2,
	          sizeof( fshfs_test_extents_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          index_node,
	          0,
	          &node_key,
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
	result = libfshfs_btree_node_free(
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node",
	 node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_free(
	          &index_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "index_node",
	 index_node );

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
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( index_node != NULL )
	{
		libfshfs_btree_node_free(
		 &index_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_extents_btree_file_get_sub_node_number_from_key function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extents_btree_file_get_sub_node_number_from_key(
     void )
{
	libcerror_error_t *error               = NULL;
	libfshfs_btree_node_t *node            = NULL;
	libfshfs_extents_btree_key_t *node_key = NULL;
	uint32_t sub_node_number               = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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

	result = libfshfs_btree_node_read_data(
	          node,
	          fshfs_test_extents_btree_file_data1,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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
	result = libfshfs_extents_btree_file_get_sub_node_number_from_key(
	          NULL,
	          &sub_node_number,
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

	/* Test a key with insufficient record data
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          2,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_extents_btree_file_get_sub_node_number_from_key(
	          node_key,
	          &sub_node_number,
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

	/* Test record 0 key
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          0,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_extents_btree_file_get_sub_node_number_from_key(
	          node_key,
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

	result = libfshfs_extents_btree_file_get_sub_node_number_from_key(
	          node_key,
	          &sub_node_number,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "sub_node_number",
	 sub_node_number,
	 100 );

	/* Test record 1 key
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          1,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_extents_btree_file_get_sub_node_number_from_key(
	          node_key,
	          &sub_node_number,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "sub_node_number",
	 sub_node_number,
	 300 );

	/* Clean up
	 */
	result = libfshfs_btree_node_free(
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node",
	 node );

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
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_extents_btree_file_get_extents_from_record_data function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extents_btree_file_get_extents_from_record_data(
     void )
{
	libcerror_error_t *error               = NULL;
	libfshfs_btree_file_t *btree_file      = NULL;
	libfshfs_btree_node_t *node            = NULL;
	libfshfs_extents_btree_key_t *node_key = NULL;
	libfshfs_extent_t *extent              = NULL;
	libcdata_array_t *extents              = NULL;
	int number_of_extents                  = 0;
	int result                             = 0;

	/* Initialize test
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

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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

	result = libfshfs_btree_node_read_data(
	          node,
	          fshfs_test_extents_btree_file_data1,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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
	result = libfshfs_extents_btree_file_get_extents_from_record_data(
	          NULL,
	          NULL,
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

	result = libfshfs_extents_btree_file_get_extents_from_record_data(
	          btree_file,
	          NULL,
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

	/* Test a key without record data
	 */
	result = libfshfs_extents_btree_key_initialize(
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_extents_btree_file_get_extents_from_record_data(
	          btree_file,
	          node_key,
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

	result = libfshfs_extents_btree_key_free(
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 0 key with 2 extents
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          0,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = libfshfs_extents_btree_file_get_extents_from_record_data(
	          btree_file,
	          node_key,
	          extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 2 );

	result = libcdata_array_get_entry_by_index(
	          extents,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->block_number",
	 extent->block_number,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->number_of_blocks",
	 (size64_t) extent->number_of_blocks,
	 (size64_t) 8 );

	result = libcdata_array_get_entry_by_index(
	          extents,
	          1,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->block_number",
	 extent->block_number,
	 200 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->number_of_blocks",
	 (size64_t) extent->number_of_blocks,
	 (size64_t) 4 );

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

	/* Test record 1 key with 1 extent
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          1,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = libfshfs_extents_btree_file_get_extents_from_record_data(
	          btree_file,
	          node_key,
	          extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          extents,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->block_number",
	 extent->block_number,
	 300 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->number_of_blocks",
	 (size64_t) extent->number_of_blocks,
	 (size64_t) 2 );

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

	/* Test a key with insufficient record data
	 */
	result = libfshfs_extents_btree_file_get_key_from_node_by_index(
	          node,
	          2,
	          &node_key,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key",
	 node_key );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = libfshfs_extents_btree_file_get_extents_from_record_data(
	          btree_file,
	          node_key,
	          extents,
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

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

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

	/* Clean up
	 */
	result = libfshfs_btree_node_free(
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node",
	 node );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extents != NULL )
	{
		libcdata_array_free(
		 &extents,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_extent_free,
		 NULL );
	}
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_extents_btree_file_get_extents_from_leaf_node function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extents_btree_file_get_extents_from_leaf_node(
     void )
{
	libcerror_error_t *error          = NULL;
	libfshfs_btree_file_t *btree_file = NULL;
	libfshfs_btree_node_t *node       = NULL;
	libfshfs_extent_t *extent         = NULL;
	libcdata_array_t *extents         = NULL;
	uint32_t identifier               = 0;
	int number_of_extents             = 0;
	int result                        = 0;

	/* Initialize test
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

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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

	result = libfshfs_btree_node_read_data(
	          node,
	          fshfs_test_extents_btree_file_data1,
	          sizeof( fshfs_test_extents_btree_file_data1 ),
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
	result = libfshfs_extents_btree_file_get_extents_from_leaf_node(
	          NULL,
	          NULL,
	          0,
	          LIBFSHFS_FORK_TYPE_DATA,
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

	result = libfshfs_extents_btree_file_get_extents_from_leaf_node(
	          btree_file,
	          NULL,
	          0,
	          LIBFSHFS_FORK_TYPE_DATA,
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

	/* Test an identifier with 2 extents
	 */
	identifier = 25;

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

	result = libfshfs_extents_btree_file_get_extents_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          LIBFSHFS_FORK_TYPE_DATA,
	          extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 2 );

	result = libcdata_array_get_entry_by_index(
	          extents,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->block_number",
	 extent->block_number,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->number_of_blocks",
	 (size64_t) extent->number_of_blocks,
	 (size64_t) 8 );

	result = libcdata_array_get_entry_by_index(
	          extents,
	          1,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->block_number",
	 extent->block_number,
	 200 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->number_of_blocks",
	 (size64_t) extent->number_of_blocks,
	 (size64_t) 4 );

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

	/* Test an identifier with 1 extent
	 */
	identifier = 30;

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

	result = libfshfs_extents_btree_file_get_extents_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          LIBFSHFS_FORK_TYPE_DATA,
	          extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          extents,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->block_number",
	 extent->block_number,
	 300 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->number_of_blocks",
	 (size64_t) extent->number_of_blocks,
	 (size64_t) 2 );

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

	/* Test an identifier with insufficient record data
	 */
	identifier = 35;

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

	result = libfshfs_extents_btree_file_get_extents_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          LIBFSHFS_FORK_TYPE_DATA,
	          extents,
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

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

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

	/* Test an identifier without matching records
	 */
	identifier = 100;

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

	result = libfshfs_extents_btree_file_get_extents_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          LIBFSHFS_FORK_TYPE_DATA,
	          extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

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

	/* Clean up
	 */
	result = libfshfs_btree_node_free(
	          &node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node",
	 node );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extents != NULL )
	{
		libcdata_array_free(
		 &extents,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_extent_free,
		 NULL );
	}
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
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
	 "libfshfs_extents_btree_file_get_key_from_node_by_index",
	 fshfs_test_extents_btree_file_get_key_from_node_by_index );

	FSHFS_TEST_RUN(
	 "libfshfs_extents_btree_file_get_sub_node_number_from_key",
	 fshfs_test_extents_btree_file_get_sub_node_number_from_key );

	FSHFS_TEST_RUN(
	 "libfshfs_extents_btree_file_get_extents_from_record_data",
	 fshfs_test_extents_btree_file_get_extents_from_record_data );

	FSHFS_TEST_RUN(
	 "libfshfs_extents_btree_file_get_extents_from_leaf_node",
	 fshfs_test_extents_btree_file_get_extents_from_leaf_node );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
