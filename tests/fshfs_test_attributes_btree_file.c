/*
 * Library attributes_btree_file type test program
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

#include "../libfshfs/libfshfs_attribute_record.h"
#include "../libfshfs/libfshfs_attributes_btree_file.h"
#include "../libfshfs/libfshfs_attributes_btree_key.h"
#include "../libfshfs/libfshfs_btree_file.h"
#include "../libfshfs/libfshfs_btree_node.h"
#include "../libfshfs/libfshfs_btree_node_cache.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_extent.h"
#include "../libfshfs/libfshfs_fork_descriptor.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

uint8_t fshfs_test_attributes_btree_file_node_1[ 292 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x04, 0x00, 0x00,
	0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x41, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64,
	0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xc8, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
	0x01, 0x2c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x01, 0x90, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x00, 0x01, 0xf4, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x02, 0x58, 0x00, 0x00,
	0x00, 0x20, 0x00, 0x00, 0x02, 0xbc, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x03, 0x20,
	0x00, 0x00, 0x00, 0x80, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x01, 0x00, 0x42, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x0e,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x43,
	0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03,
	0x04, 0x05, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x64,
	0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xc8, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x44, 0x00, 0x00, 0x00, 0x99, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x8a, 0x00, 0x66, 0x00, 0x0e,
};

uint8_t fshfs_test_attributes_btree_file_node_2[ 34 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
	0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0e,
};

uint8_t fshfs_test_attributes_btree_file_node_3[ 36 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00,
	0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e,
};

/* Tests the libfshfs_attributes_btree_file_get_key_from_node_by_index function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_file_get_key_from_node_by_index(
     void )
{
	libcerror_error_t *error                  = NULL;
	libfshfs_btree_node_t *node               = NULL;
	libfshfs_btree_node_t *index_node         = NULL;
	libfshfs_attributes_btree_key_t *node_key = NULL;
	uint8_t expected_name[ 2 ]                = { 0x00, 0x41 };
	int result                                = 0;

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	          fshfs_test_attributes_btree_file_node_1,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key->record_data",
	 node_key->record_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 252 );

	result = memory_compare(
	          node_key->name_data,
	          expected_name,
	          (size_t) node_key->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test record 1
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 164 );

	/* Test record 2
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 3 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 128 );

	/* Test record 3
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
	          node,
	          3,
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
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->identifier",
	 node_key->identifier,
	 4 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 8 );

	/* Test invalid record index
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
	          node,
	          4,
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

	/* Test invalid node key
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

	/* Initialize test with the index node
	 */
	result = libfshfs_btree_node_initialize(
	          &index_node,
	          sizeof( fshfs_test_attributes_btree_file_node_2 ),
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
	          fshfs_test_attributes_btree_file_node_2,
	          sizeof( fshfs_test_attributes_btree_file_node_2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a record with an invalid key data size
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

/* Tests the libfshfs_attributes_btree_file_get_sub_node_number_from_key function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_file_get_sub_node_number_from_key(
     void )
{
	libcerror_error_t *error                  = NULL;
	libfshfs_btree_node_t *node               = NULL;
	libfshfs_btree_node_t *tiny_node          = NULL;
	libfshfs_attributes_btree_key_t *node_key = NULL;
	uint32_t sub_node_number                  = 0;
	int result                                = 0;

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	          fshfs_test_attributes_btree_file_node_1,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	result = libfshfs_attributes_btree_file_get_sub_node_number_from_key(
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

	/* Initialize test with the tiny node
	 */
	result = libfshfs_btree_node_initialize(
	          &tiny_node,
	          sizeof( fshfs_test_attributes_btree_file_node_3 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "tiny_node",
	 tiny_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          tiny_node,
	          fshfs_test_attributes_btree_file_node_3,
	          sizeof( fshfs_test_attributes_btree_file_node_3 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a key with insufficient record data
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
	          tiny_node,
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

	result = libfshfs_attributes_btree_file_get_sub_node_number_from_key(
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
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

	result = libfshfs_attributes_btree_file_get_sub_node_number_from_key(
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

	result = libfshfs_attributes_btree_file_get_sub_node_number_from_key(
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
	 0x00000030 );

	/* Test record 1 key
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

	result = libfshfs_attributes_btree_file_get_sub_node_number_from_key(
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
	 0x00000010 );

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
	          &tiny_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "tiny_node",
	 tiny_node );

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
	if( tiny_node != NULL )
	{
		libfshfs_btree_node_free(
		 &tiny_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_attributes_btree_file_get_attribute_from_record_data function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_file_get_attribute_from_record_data(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfshfs_btree_file_t *btree_file             = NULL;
	libfshfs_btree_node_t *node                   = NULL;
	libfshfs_attribute_record_t *attribute_record = NULL;
	libfshfs_attributes_btree_key_t *node_key     = NULL;
	uint8_t expected_name_a[ 2 ]                  = { 0x00, 0x41 };
	uint8_t expected_name_b[ 2 ]                  = { 0x00, 0x42 };
	uint8_t expected_name_c[ 2 ]                  = { 0x00, 0x43 };
	int result                                    = 0;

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
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	          fshfs_test_attributes_btree_file_node_1,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          NULL,
	          NULL,
	          &attribute_record,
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

	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          btree_file,
	          NULL,
	          &attribute_record,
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

	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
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

	/* Test record 0 with an EXTENTS (0x30) attribute record
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          btree_file,
	          node_key,
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->record_type",
	 attribute_record->record_type,
	 0x00000030 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "attribute_record->name_size",
	 attribute_record->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record->name",
	 attribute_record->name );

	result = memory_compare(
	          attribute_record->name,
	          expected_name_a,
	          (size_t) attribute_record->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record->inline_data",
	 attribute_record->inline_data );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record->fork_descriptor",
	 attribute_record->fork_descriptor );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 0 ][ 0 ]",
	 attribute_record->extents[ 0 ][ 0 ],
	 0x00000064 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 0 ][ 1 ]",
	 attribute_record->extents[ 0 ][ 1 ],
	 0x00000008 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 1 ][ 0 ]",
	 attribute_record->extents[ 1 ][ 0 ],
	 0x000000c8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 1 ][ 1 ]",
	 attribute_record->extents[ 1 ][ 1 ],
	 0x00000004 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 2 ][ 0 ]",
	 attribute_record->extents[ 2 ][ 0 ],
	 0x0000012c );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 2 ][ 1 ]",
	 attribute_record->extents[ 2 ][ 1 ],
	 0x00000002 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 3 ][ 0 ]",
	 attribute_record->extents[ 3 ][ 0 ],
	 0x00000190 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 3 ][ 1 ]",
	 attribute_record->extents[ 3 ][ 1 ],
	 0x00000001 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 4 ][ 0 ]",
	 attribute_record->extents[ 4 ][ 0 ],
	 0x000001f4 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 4 ][ 1 ]",
	 attribute_record->extents[ 4 ][ 1 ],
	 0x00000010 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 5 ][ 0 ]",
	 attribute_record->extents[ 5 ][ 0 ],
	 0x00000258 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 5 ][ 1 ]",
	 attribute_record->extents[ 5 ][ 1 ],
	 0x00000020 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 6 ][ 0 ]",
	 attribute_record->extents[ 6 ][ 0 ],
	 0x000002bc );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 6 ][ 1 ]",
	 attribute_record->extents[ 6 ][ 1 ],
	 0x00000040 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 7 ][ 0 ]",
	 attribute_record->extents[ 7 ][ 0 ],
	 0x00000320 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->extents[ 7 ][ 1 ]",
	 attribute_record->extents[ 7 ][ 1 ],
	 0x00000080 );

	/* Test that retrieving the attribute record a second time fails
	 * with an ALREADY_SET error
	 */
	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          btree_file,
	          node_key,
	          &attribute_record,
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

	result = libfshfs_attribute_record_free(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 1 with an INLINE_DATA (0x10) attribute record
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          btree_file,
	          node_key,
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->record_type",
	 attribute_record->record_type,
	 0x00000010 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "attribute_record->name_size",
	 attribute_record->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record->name",
	 attribute_record->name );

	result = memory_compare(
	          attribute_record->name,
	          expected_name_b,
	          (size_t) attribute_record->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->inline_data_size",
	 attribute_record->inline_data_size,
	 4 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record->inline_data",
	 attribute_record->inline_data );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record->fork_descriptor",
	 attribute_record->fork_descriptor );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "attribute_record->inline_data[ 0 ]",
	 attribute_record->inline_data[ 0 ],
	 0x01 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "attribute_record->inline_data[ 1 ]",
	 attribute_record->inline_data[ 1 ],
	 0x02 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "attribute_record->inline_data[ 2 ]",
	 attribute_record->inline_data[ 2 ],
	 0x03 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "attribute_record->inline_data[ 3 ]",
	 attribute_record->inline_data[ 3 ],
	 0x04 );

	result = libfshfs_attribute_record_free(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 2 with a FORK_DATA (0x20) attribute record
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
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

	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          btree_file,
	          node_key,
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->record_type",
	 attribute_record->record_type,
	 0x00000020 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "attribute_record->name_size",
	 attribute_record->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record->name",
	 attribute_record->name );

	result = memory_compare(
	          attribute_record->name,
	          expected_name_c,
	          (size_t) attribute_record->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record->inline_data",
	 attribute_record->inline_data );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record->fork_descriptor",
	 attribute_record->fork_descriptor );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "attribute_record->fork_descriptor->size",
	 (size64_t) attribute_record->fork_descriptor->size,
	 (size64_t) 0x0000000102030405 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->number_of_blocks",
	 attribute_record->fork_descriptor->number_of_blocks,
	 0x00000100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->extents[ 0 ][ 0 ]",
	 attribute_record->fork_descriptor->extents[ 0 ][ 0 ],
	 0x00000064 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->extents[ 0 ][ 1 ]",
	 attribute_record->fork_descriptor->extents[ 0 ][ 1 ],
	 0x00000008 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->extents[ 1 ][ 0 ]",
	 attribute_record->fork_descriptor->extents[ 1 ][ 0 ],
	 0x000000c8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->extents[ 1 ][ 1 ]",
	 attribute_record->fork_descriptor->extents[ 1 ][ 1 ],
	 0x00000004 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->extents[ 2 ][ 0 ]",
	 attribute_record->fork_descriptor->extents[ 2 ][ 0 ],
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->fork_descriptor->extents[ 7 ][ 1 ]",
	 attribute_record->fork_descriptor->extents[ 7 ][ 1 ],
	 0 );

	result = libfshfs_attribute_record_free(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 3 with an unsupported attribute record type
	 */
	result = libfshfs_attributes_btree_file_get_key_from_node_by_index(
	          node,
	          3,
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

	result = libfshfs_attributes_btree_file_get_attribute_from_record_data(
	          btree_file,
	          node_key,
	          &attribute_record,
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

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attribute_record",
	 attribute_record );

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
	if( attribute_record != NULL )
	{
		libfshfs_attribute_record_free(
		 &attribute_record,
		 NULL );
	}
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
		 NULL );
	}
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_attributes_btree_file_get_attributes_from_leaf_node function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_file_get_attributes_from_leaf_node(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfshfs_btree_file_t *btree_file             = NULL;
	libfshfs_btree_node_t *node                   = NULL;
	libfshfs_btree_node_t *index_node             = NULL;
	libfshfs_attribute_record_t *attribute_record = NULL;
	libcdata_array_t *attributes                  = NULL;
	uint32_t identifier                           = 0;
	int number_of_attributes                      = 0;
	int result                                    = 0;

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
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	          fshfs_test_attributes_btree_file_node_1,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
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
	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          NULL,
	          node,
	          1,
	          attributes,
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

	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          btree_file,
	          NULL,
	          1,
	          attributes,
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

	/* Test an attribute with an identifier of 1
	 */
	result = libcdata_array_initialize(
	          &attributes,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	identifier = 1;

	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          attributes,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          attributes,
	          0,
	          (intptr_t **) &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->record_type",
	 attribute_record->record_type,
	 0x00000030 );

	result = libcdata_array_free(
	          &attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an attribute with an identifier of 2
	 */
	result = libcdata_array_initialize(
	          &attributes,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	identifier = 2;

	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          attributes,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          attributes,
	          0,
	          (intptr_t **) &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_record",
	 attribute_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_record->record_type",
	 attribute_record->record_type,
	 0x00000010 );

	result = libcdata_array_free(
	          &attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an attribute with an identifier that does not exist
	 */
	result = libcdata_array_initialize(
	          &attributes,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	identifier = 999;

	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          attributes,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 0 );

	result = libcdata_array_free(
	          &attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an attribute with an unsupported record type
	 */
	result = libcdata_array_initialize(
	          &attributes,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	identifier = 4;

	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          btree_file,
	          node,
	          identifier,
	          attributes,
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
	          attributes,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 0 );

	result = libcdata_array_free(
	          &attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test with the index node
	 */
	result = libfshfs_btree_node_initialize(
	          &index_node,
	          sizeof( fshfs_test_attributes_btree_file_node_2 ),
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
	          fshfs_test_attributes_btree_file_node_2,
	          sizeof( fshfs_test_attributes_btree_file_node_2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a non-leaf node
	 */
	result = libcdata_array_initialize(
	          &attributes,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	identifier = 1;

	result = libfshfs_attributes_btree_file_get_attributes_from_leaf_node(
	          btree_file,
	          index_node,
	          identifier,
	          attributes,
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

	result = libcdata_array_free(
	          &attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "attributes",
	 attributes );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( attribute_record != NULL )
	{
		libfshfs_attribute_record_free(
		 &attribute_record,
		 NULL );
	}
	if( attributes != NULL )
	{
		libcdata_array_empty(
		 attributes,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
		 NULL );

		libcdata_array_free(
		 &attributes,
		 NULL,
		 NULL );
	}
	if( btree_file != NULL )
	{
		libfshfs_btree_file_free(
		 &btree_file,
		 NULL );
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

/* Tests the libfshfs_attributes_btree_file_get_attributes_from_branch_node and
 * libfshfs_attributes_btree_file_get_attributes functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_attributes_btree_file_get_attributes(
     void )
{
	uint8_t btree_data[ 2048 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcdata_array_t *attributes                  = NULL;
	libcerror_error_t *error                      = NULL;
	libfshfs_btree_file_t *btree_file             = NULL;
	libfshfs_btree_node_t *bad_node               = NULL;
	libfshfs_btree_node_t *leaf_node              = NULL;
	libfshfs_btree_node_t *root_node              = NULL;
	libfshfs_btree_node_cache_t *node_cache       = NULL;
	libfshfs_btree_node_descriptor_t *saved_descr = NULL;
	libfshfs_extent_t *extent                     = NULL;
	libfshfs_io_handle_t *io_handle               = NULL;
	int entry_index                               = 0;
	int number_of_attributes                      = 0;
	int result                                    = 0;

	/* Build a 4-node (2048-byte) attributes B-tree:
	 * Node 0: header (root = 1, node_size = 512, total_nodes = 4)
	 * Node 1: branch (key id=1 -> node 2 [branch], key id=3 -> node 3 [leaf])
	 * Node 2: branch (key id=1 -> node 3 [leaf])
	 * Node 3: leaf (records from fshfs_test_attributes_btree_file_node_1)
	 */
	if( memory_set(
	     btree_data,
	     0,
	     2048 ) == NULL )
	{
		goto on_error;
	}
	/* Node 0: header node
	 */
	btree_data[ 8 ]       = LIBFSHFS_BTREE_NODE_TYPE_HEADER_NODE;
	btree_data[ 11 ]      = 3;
	btree_data[ 14 + 1 ]  = 2;
	btree_data[ 14 + 5 ]  = 1;
	btree_data[ 14 + 13 ] = 3;
	btree_data[ 14 + 17 ] = 3;
	btree_data[ 14 + 18 ] = 0x02;
	btree_data[ 14 + 19 ] = 0x00;
	btree_data[ 14 + 25 ] = 4;

	/* Node 1 (offset 512): branch node with 2 records (20 bytes each: 16-byte key + 4-byte sub_node)
	 * Key layout: data_size(2)=14, pad(2), id(4), start_block(4), name_len(2)=1, name(2)='A'
	 */
	btree_data[ 512 + 8 ]   = LIBFSHFS_BTREE_NODE_TYPE_INDEX_NODE;
	btree_data[ 512 + 9 ]   = 2;
	btree_data[ 512 + 11 ]  = 2;
	/* Record 0 at 14: id=1 -> sub_node=2
	 */
	btree_data[ 512 + 15 ]  = 14;
	btree_data[ 512 + 21 ]  = 1;
	btree_data[ 512 + 27 ]  = 1;
	btree_data[ 512 + 29 ]  = 0x41;
	btree_data[ 512 + 33 ]  = 2;
	/* Record 1 at 34: id=3 -> sub_node=3
	 */
	btree_data[ 512 + 35 ]  = 14;
	btree_data[ 512 + 41 ]  = 3;
	btree_data[ 512 + 47 ]  = 1;
	btree_data[ 512 + 49 ]  = 0x43;
	btree_data[ 512 + 53 ]  = 3;
	btree_data[ 512 + 506 ] = 0x00;
	btree_data[ 512 + 507 ] = 54;
	btree_data[ 512 + 508 ] = 0x00;
	btree_data[ 512 + 509 ] = 34;
	btree_data[ 512 + 510 ] = 0x00;
	btree_data[ 512 + 511 ] = 14;

	/* Node 2 (offset 1024): branch node with 1 record: id=1 -> sub_node=3
	 */
	btree_data[ 1024 + 8 ]   = LIBFSHFS_BTREE_NODE_TYPE_INDEX_NODE;
	btree_data[ 1024 + 9 ]   = 1;
	btree_data[ 1024 + 11 ]  = 1;
	btree_data[ 1024 + 15 ]  = 14;
	btree_data[ 1024 + 21 ]  = 1;
	btree_data[ 1024 + 27 ]  = 1;
	btree_data[ 1024 + 29 ]  = 0x41;
	btree_data[ 1024 + 33 ]  = 3;
	btree_data[ 1024 + 508 ] = 0x00;
	btree_data[ 1024 + 509 ] = 34;
	btree_data[ 1024 + 510 ] = 0x00;
	btree_data[ 1024 + 511 ] = 14;

	/* Node 3 (offset 1536): leaf node copying node_1 (bytes 0..281) + 5 offsets (10 bytes) at end
	 */
	if( memory_copy(
	     &( btree_data[ 1536 ] ),
	     fshfs_test_attributes_btree_file_node_1,
	     282 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( btree_data[ 1536 + 502 ] ),
	     &( fshfs_test_attributes_btree_file_node_1[ 282 ] ),
	     10 ) == NULL )
	{
		goto on_error;
	}
	/* Initialize test objects
	 */
	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          btree_data,
	          2048,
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

	result = libfshfs_btree_file_initialize(
	          &btree_file,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	btree_file->size = 2048;

	result = libfshfs_extent_initialize(
	          &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->block_number     = 0;
	extent->number_of_blocks = 4;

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

	result = libcdata_array_initialize(
	          &attributes,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular lookup via branch -> branch -> leaf (id = 2)
	 */
	result = libfshfs_attributes_btree_file_get_attributes(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          2,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          attributes,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 1 );

	result = libcdata_array_empty(
	          attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular lookup via branch -> leaf (id = 3)
	 */
	result = libfshfs_attributes_btree_file_get_attributes(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          3,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_empty(
	          attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error propagation from leaf through branch (id = 4 has unsupported record type)
	 */
	result = libfshfs_attributes_btree_file_get_attributes(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          4,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test root == leaf node directly
	 */
	btree_file->header->root_node_number = 3;

	result = libfshfs_attributes_btree_file_get_attributes(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          2,
	          attributes,
	          &error );

	btree_file->header->root_node_number = 1;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases for get_attributes and get_attributes_from_branch_node
	 */
	result = libfshfs_attributes_btree_file_get_attributes(
	          NULL,
	          file_io_handle,
	          node_cache,
	          2,
	          attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_file_get_root_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          &root_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          NULL,
	          file_io_handle,
	          node_cache,
	          root_node,
	          2,
	          attributes,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          NULL,
	          2,
	          attributes,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_descr           = root_node->descriptor;
	root_node->descriptor = NULL;

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          root_node,
	          2,
	          attributes,
	          1,
	          &error );

	root_node->descriptor = saved_descr;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          root_node,
	          2,
	          attributes,
	          -1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          root_node,
	          2,
	          attributes,
	          LIBFSHFS_MAXIMUM_BTREE_NODE_RECURSION_DEPTH + 1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test passing a leaf node to get_attributes_from_branch_node
	 */
	result = libfshfs_btree_node_initialize(
	          &leaf_node,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_read_data(
	          leaf_node,
	          fshfs_test_attributes_btree_file_node_1,
	          sizeof( fshfs_test_attributes_btree_file_node_1 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          leaf_node,
	          2,
	          attributes,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test branch node with invalid key 0 (node_2)
	 */
	result = libfshfs_btree_node_initialize(
	          &bad_node,
	          sizeof( fshfs_test_attributes_btree_file_node_2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_read_data(
	          bad_node,
	          fshfs_test_attributes_btree_file_node_2,
	          sizeof( fshfs_test_attributes_btree_file_node_2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          bad_node,
	          2,
	          attributes,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test branch node pointing to out-of-range sub node number
	 */
	root_node->data[ 33 ] = 99;

	result = libfshfs_attributes_btree_file_get_attributes_from_branch_node(
	          btree_file,
	          file_io_handle,
	          node_cache,
	          root_node,
	          2,
	          attributes,
	          1,
	          &error );

	root_node->data[ 33 ] = 2;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_btree_node_free(
	          &bad_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_free(
	          &leaf_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &attributes,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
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
	if( bad_node != NULL )
	{
		libfshfs_btree_node_free(
		 &bad_node,
		 NULL );
	}
	if( leaf_node != NULL )
	{
		libfshfs_btree_node_free(
		 &leaf_node,
		 NULL );
	}
	if( attributes != NULL )
	{
		libcdata_array_free(
		 &attributes,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_attribute_record_free,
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
	 "libfshfs_attributes_btree_file_get_key_from_node_by_index",
	 fshfs_test_attributes_btree_file_get_key_from_node_by_index );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_file_get_sub_node_number_from_key",
	 fshfs_test_attributes_btree_file_get_sub_node_number_from_key );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_file_get_attribute_from_record_data",
	 fshfs_test_attributes_btree_file_get_attribute_from_record_data );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_file_get_attributes_from_leaf_node",
	 fshfs_test_attributes_btree_file_get_attributes_from_leaf_node );

	FSHFS_TEST_RUN(
	 "libfshfs_attributes_btree_file_get_attributes",
	 fshfs_test_attributes_btree_file_get_attributes );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
