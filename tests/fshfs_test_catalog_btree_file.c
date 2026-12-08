/*
 * Library catalog_btree_file type test program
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

#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_libuna.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_btree_file.h"
#include "../libfshfs/libfshfs_btree_node.h"
#include "../libfshfs/libfshfs_catalog_btree_file.h"
#include "../libfshfs/libfshfs_catalog_btree_key.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_directory_entry.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"
#include "../libfshfs/libfshfs_thread_record.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

uint8_t fshfs_test_catalog_btree_file_data1[ 158 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x03, 0x00, 0x00,
	0x00, 0x08, 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x00, 0x42, 0x00, 0x01, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x06, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x10, 0x00, 0x01, 0x00, 0x41, 0x00, 0x06, 0x00, 0x00, 0x00, 0x64, 0x00, 0x00,
	0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x84,
	0x00, 0x70, 0x00, 0x0e,
};

uint8_t fshfs_test_catalog_btree_file_data2[ 140 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x03, 0x00, 0x00,
	0x07, 0x00, 0x00, 0x00, 0x00, 0x02, 0x01, 0x42, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x64,
	0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x64, 0x01, 0x41, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x74, 0x00, 0x5c, 0x00, 0x0e,
};

uint8_t fshfs_test_catalog_btree_file_data3[ 34 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00,
	0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0e,
};

uint8_t fshfs_test_catalog_btree_file_data4[ 34 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
	0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0e,
};

uint8_t fshfs_test_catalog_btree_file_data5[ 34 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00,
	0x06, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0e,
};

/* Tests the libfshfs_catalog_btree_file_get_key_from_node_by_index function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_catalog_btree_file_get_key_from_node_by_index(
     void )
{
	libcerror_error_t *error               = NULL;
	libfshfs_io_handle_t *io_handle        = NULL;
	libfshfs_btree_node_t *node            = NULL;
	libfshfs_btree_node_t *hfs_node        = NULL;
	libfshfs_btree_node_t *quirk_node      = NULL;
	libfshfs_catalog_btree_key_t *node_key = NULL;
	uint8_t expected_name_unicode[ 2 ]     = { 0x00, 0x42 };
	uint8_t expected_name_ascii[ 1 ]       = { 0x42 };
	int result                             = 0;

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

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	          fshfs_test_catalog_btree_file_data1,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          0,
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
	 (size_t) 10 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "node_key->codepage",
	 node_key->codepage,
	 LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key->record_data",
	 node_key->record_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 126 );

	result = memory_compare(
	          node_key->name_data,
	          expected_name_unicode,
	          (size_t) node_key->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test record 1
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          1,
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
	 (size_t) 8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 30 );

	/* Test record 2
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          2,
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
	 (size_t) 8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 10 );

	/* Test invalid record index
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          3,
	          1,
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

	/* Test invalid arguments
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          0,
	          1,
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

	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          NULL,
	          0,
	          1,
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

	/* Test the HFS node
	 */
	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS;

	result = libfshfs_btree_node_initialize(
	          &hfs_node,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "hfs_node",
	 hfs_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          hfs_node,
	          fshfs_test_catalog_btree_file_data2,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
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
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          0,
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
	 (size_t) 8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "node_key->codepage",
	 node_key->codepage,
	 LIBUNA_CODEPAGE_ASCII );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 110 );

	result = memory_compare(
	          node_key->name_data,
	          expected_name_ascii,
	          (size_t) node_key->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test record 1
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          1,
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
	 (size_t) 8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 32 );

	/* Test record 2
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          2,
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
	 (size_t) 8 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 8 );

	/* Test an HFS node with a record region whose key data size is odd
	 * requiring the alignment padding to be skipped
	 */
	result = libfshfs_btree_node_initialize(
	          &quirk_node,
	          sizeof( fshfs_test_catalog_btree_file_data5 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "quirk_node",
	 quirk_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          quirk_node,
	          fshfs_test_catalog_btree_file_data5,
	          sizeof( fshfs_test_catalog_btree_file_data5 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          quirk_node,
	          io_handle,
	          0,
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
	 (size_t) 7 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "node_key->parent_identifier",
	 node_key->parent_identifier,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "node_key->name_size",
	 node_key->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "node_key->name_data",
	 node_key->name_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "node_key->record_data_size",
	 (size_t) node_key->record_data_size,
	 (size_t) 8 );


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
	          &hfs_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "hfs_node",
	 hfs_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_free(
	          &quirk_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "quirk_node",
	 quirk_node );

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
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( hfs_node != NULL )
	{
		libfshfs_btree_node_free(
		 &hfs_node,
		 NULL );
	}
	if( quirk_node != NULL )
	{
		libfshfs_btree_node_free(
		 &quirk_node,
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

/* Tests the libfshfs_catalog_btree_file_get_sub_node_number_from_key function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_catalog_btree_file_get_sub_node_number_from_key(
     void )
{
	libcerror_error_t *error               = NULL;
	libfshfs_io_handle_t *io_handle        = NULL;
	libfshfs_btree_node_t *node            = NULL;
	libfshfs_btree_node_t *tiny_node       = NULL;
	libfshfs_catalog_btree_key_t *node_key = NULL;
	uint32_t sub_node_number               = 0;
	int result                             = 0;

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

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	          fshfs_test_catalog_btree_file_data1,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	result = libfshfs_catalog_btree_file_get_sub_node_number_from_key(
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
	          sizeof( fshfs_test_catalog_btree_file_data3 ),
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
	          fshfs_test_catalog_btree_file_data3,
	          sizeof( fshfs_test_catalog_btree_file_data3 ),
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
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          tiny_node,
	          io_handle,
	          0,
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

	result = libfshfs_catalog_btree_file_get_sub_node_number_from_key(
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

	/* Test record 1 key
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          1,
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

	result = libfshfs_catalog_btree_file_get_sub_node_number_from_key(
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

	result = libfshfs_catalog_btree_file_get_sub_node_number_from_key(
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
	 0x00040000 );

	/* Test record 2 key
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          2,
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

	result = libfshfs_catalog_btree_file_get_sub_node_number_from_key(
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
	 0x00030000 );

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
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_catalog_btree_file_get_thread_record_from_key function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_catalog_btree_file_get_thread_record_from_key(
     void )
{
	libcerror_error_t *error                = NULL;
	libfshfs_io_handle_t *io_handle         = NULL;
	libfshfs_btree_node_t *node             = NULL;
	libfshfs_btree_node_t *hfs_node         = NULL;
	libfshfs_btree_node_t *tiny_node        = NULL;
	libfshfs_thread_record_t *thread_record = NULL;
	libfshfs_catalog_btree_key_t *node_key  = NULL;
	uint8_t expected_name_unicode[ 2 ]      = { 0x00, 0x41 };
	uint8_t expected_name_ascii[ 1 ]        = { 0x41 };
	int result                              = 0;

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

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	          fshfs_test_catalog_btree_file_data1,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          NULL,
	          &thread_record,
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

	/* Test a valid key with a NULL thread record
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          1,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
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

	/* Initialize test with the tiny node
	 */
	result = libfshfs_btree_node_initialize(
	          &tiny_node,
	          sizeof( fshfs_test_catalog_btree_file_data3 ),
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
	          fshfs_test_catalog_btree_file_data3,
	          sizeof( fshfs_test_catalog_btree_file_data3 ),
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
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          tiny_node,
	          io_handle,
	          0,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          node_key,
	          &thread_record,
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

	/* Test record 1 with an HFS+ file thread record
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          1,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          node_key,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->identifier",
	 thread_record->identifier,
	 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->parent_identifier",
	 thread_record->parent_identifier,
	 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "thread_record->name_size",
	 thread_record->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record->name",
	 thread_record->name );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "thread_record->codepage",
	 thread_record->codepage,
	 LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN );

	result = memory_compare(
	          thread_record->name,
	          expected_name_unicode,
	          (size_t) thread_record->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test that retrieving a thread record a second time fails
	 * with an ALREADY_SET error
	 */
	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          node_key,
	          &thread_record,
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

	result = libfshfs_thread_record_free(
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 2 with an HFS+ directory thread record without a name
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          2,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          node_key,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->identifier",
	 thread_record->identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->parent_identifier",
	 thread_record->parent_identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "thread_record->name_size",
	 thread_record->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record->name",
	 thread_record->name );

	result = libfshfs_thread_record_free(
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the HFS node
	 */
	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS;

	result = libfshfs_btree_node_initialize(
	          &hfs_node,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "hfs_node",
	 hfs_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          hfs_node,
	          fshfs_test_catalog_btree_file_data2,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 1 with an HFS file thread record
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          1,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          node_key,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->identifier",
	 thread_record->identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->parent_identifier",
	 thread_record->parent_identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "thread_record->name_size",
	 thread_record->name_size,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record->name",
	 thread_record->name );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "thread_record->codepage",
	 thread_record->codepage,
	 LIBUNA_CODEPAGE_ASCII );

	result = memory_compare(
	          thread_record->name,
	          expected_name_ascii,
	          (size_t) thread_record->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_thread_record_free(
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 2 with an unsupported record type
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          2,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_key(
	          node_key,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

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

	result = libfshfs_btree_node_free(
	          &hfs_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "hfs_node",
	 hfs_node );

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
	if( thread_record != NULL )
	{
		libfshfs_thread_record_free(
		 &thread_record,
		 NULL );
	}
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( hfs_node != NULL )
	{
		libfshfs_btree_node_free(
		 &hfs_node,
		 NULL );
	}
	if( tiny_node != NULL )
	{
		libfshfs_btree_node_free(
		 &tiny_node,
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

/* Tests the libfshfs_catalog_btree_file_get_thread_record_from_leaf_node function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_catalog_btree_file_get_thread_record_from_leaf_node(
     void )
{
	libcerror_error_t *error                = NULL;
	libfshfs_btree_file_t *btree_file       = NULL;
	libfshfs_io_handle_t *io_handle         = NULL;
	libfshfs_btree_node_t *node             = NULL;
	libfshfs_btree_node_t *index_node       = NULL;
	libfshfs_thread_record_t *thread_record = NULL;
	uint32_t identifier                     = 0;
	int result                              = 0;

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

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	          fshfs_test_catalog_btree_file_data1,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          NULL,
	          io_handle,
	          node,
	          16,
	          &thread_record,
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

	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          btree_file,
	          io_handle,
	          NULL,
	          16,
	          &thread_record,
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

	/* Test a thread record with an identifier of 16
	 */
	identifier = 16;

	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          identifier,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->identifier",
	 thread_record->identifier,
	 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->parent_identifier",
	 thread_record->parent_identifier,
	 16 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "thread_record->name_size",
	 thread_record->name_size,
	 2 );

	result = libfshfs_thread_record_free(
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a thread record with an identifier of 100
	 */
	identifier = 100;

	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          identifier,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->identifier",
	 thread_record->identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "thread_record->parent_identifier",
	 thread_record->parent_identifier,
	 100 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "thread_record->name_size",
	 thread_record->name_size,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record->name",
	 thread_record->name );

	result = libfshfs_thread_record_free(
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a thread record with an identifier that does not exist
	 */
	identifier = 999;

	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          identifier,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an identifier that matches a key with a name
	 */
	identifier = 2;

	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          identifier,
	          &thread_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "thread_record",
	 thread_record );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test with the index node
	 */
	result = libfshfs_btree_node_initialize(
	          &index_node,
	          sizeof( fshfs_test_catalog_btree_file_data4 ),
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
	          fshfs_test_catalog_btree_file_data4,
	          sizeof( fshfs_test_catalog_btree_file_data4 ),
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
	identifier = 16;

	result = libfshfs_catalog_btree_file_get_thread_record_from_leaf_node(
	          btree_file,
	          io_handle,
	          index_node,
	          identifier,
	          &thread_record,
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
	if( thread_record != NULL )
	{
		libfshfs_thread_record_free(
		 &thread_record,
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
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_catalog_btree_file_get_directory_entry_from_key function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_catalog_btree_file_get_directory_entry_from_key(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	libfshfs_btree_node_t *node                 = NULL;
	libfshfs_btree_node_t *hfs_node             = NULL;
	libfshfs_btree_node_t *tiny_node            = NULL;
	libfshfs_directory_entry_t *directory_entry = NULL;
	libfshfs_catalog_btree_key_t *node_key      = NULL;
	uint8_t expected_name_unicode[ 2 ]          = { 0x00, 0x42 };
	uint8_t expected_name_ascii[ 1 ]            = { 0x42 };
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

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	          fshfs_test_catalog_btree_file_data1,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	result = libfshfs_catalog_btree_file_get_directory_entry_from_key(
	          NULL,
	          &directory_entry,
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
	          sizeof( fshfs_test_catalog_btree_file_data3 ),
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
	          fshfs_test_catalog_btree_file_data3,
	          sizeof( fshfs_test_catalog_btree_file_data3 ),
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
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          tiny_node,
	          io_handle,
	          0,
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

	result = libfshfs_catalog_btree_file_get_directory_entry_from_key(
	          node_key,
	          &directory_entry,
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

	/* Test record 0 with an HFS+ directory record
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          0,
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

	result = libfshfs_catalog_btree_file_get_directory_entry_from_key(
	          node_key,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "directory_entry->record_type",
	 directory_entry->record_type,
	 LIBFSHFS_RECORD_TYPE_HFSPLUS_DIRECTORY_RECORD );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "directory_entry->name_size",
	 directory_entry->name_size,
	 2 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry->name",
	 directory_entry->name );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->codepage",
	 directory_entry->codepage,
	 LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry->catalog_record",
	 directory_entry->catalog_record );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->parent_identifier",
	 directory_entry->parent_identifier,
	 2 );

	result = memory_compare(
	          directory_entry->name,
	          expected_name_unicode,
	          (size_t) directory_entry->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 1 with an HFS+ file thread record
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          node,
	          io_handle,
	          1,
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

	result = libfshfs_catalog_btree_file_get_directory_entry_from_key(
	          node_key,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the HFS node
	 */
	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS;

	result = libfshfs_btree_node_initialize(
	          &hfs_node,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "hfs_node",
	 hfs_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          hfs_node,
	          fshfs_test_catalog_btree_file_data2,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 0 with an HFS directory record
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          0,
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

	result = libfshfs_catalog_btree_file_get_directory_entry_from_key(
	          node_key,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "directory_entry->record_type",
	 directory_entry->record_type,
	 LIBFSHFS_RECORD_TYPE_HFS_DIRECTORY_RECORD );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "directory_entry->name_size",
	 directory_entry->name_size,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry->name",
	 directory_entry->name );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "directory_entry->codepage",
	 directory_entry->codepage,
	 LIBUNA_CODEPAGE_ASCII );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->parent_identifier",
	 directory_entry->parent_identifier,
	 2 );

	result = memory_compare(
	          directory_entry->name,
	          expected_name_ascii,
	          (size_t) directory_entry->name_size );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test record 2 with an unsupported record type
	 */
	result = libfshfs_catalog_btree_file_get_key_from_node_by_index(
	          hfs_node,
	          io_handle,
	          2,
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

	result = libfshfs_catalog_btree_file_get_directory_entry_from_key(
	          node_key,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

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

	result = libfshfs_btree_node_free(
	          &hfs_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "hfs_node",
	 hfs_node );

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
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( node != NULL )
	{
		libfshfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( hfs_node != NULL )
	{
		libfshfs_btree_node_free(
		 &hfs_node,
		 NULL );
	}
	if( tiny_node != NULL )
	{
		libfshfs_btree_node_free(
		 &tiny_node,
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

/* Tests the libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_catalog_btree_file_get_directory_entries_from_leaf_node(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfshfs_btree_file_t *btree_file           = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	libfshfs_btree_node_t *node                 = NULL;
	libfshfs_btree_node_t *hfs_node             = NULL;
	libfshfs_btree_node_t *index_node           = NULL;
	libfshfs_directory_entry_t *directory_entry = NULL;
	libcdata_array_t *directory_entries         = NULL;
	uint32_t parent_identifier                  = 0;
	int number_of_entries                       = 0;
	int result                                  = 0;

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

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;

	result = libfshfs_btree_node_initialize(
	          &node,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	          fshfs_test_catalog_btree_file_data1,
	          sizeof( fshfs_test_catalog_btree_file_data1 ),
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
	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          NULL,
	          io_handle,
	          node,
	          2,
	          directory_entries,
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

	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          btree_file,
	          io_handle,
	          NULL,
	          2,
	          directory_entries,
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

	/* Test directory entries with a parent identifier of 2
	 */
	result = libcdata_array_initialize(
	          &directory_entries,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_identifier = 2;

	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          parent_identifier,
	          directory_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory_entries,
	          &number_of_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          directory_entries,
	          0,
	          (intptr_t **) &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "directory_entry->record_type",
	 directory_entry->record_type,
	 LIBFSHFS_RECORD_TYPE_HFSPLUS_DIRECTORY_RECORD );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->parent_identifier",
	 directory_entry->parent_identifier,
	 2 );

	result = libcdata_array_free(
	          &directory_entries,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_directory_entry_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test directory entries with a parent identifier that matches a
	 * thread record key
	 */
	result = libcdata_array_initialize(
	          &directory_entries,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_identifier = 16;

	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          parent_identifier,
	          directory_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory_entries,
	          &number_of_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	result = libcdata_array_free(
	          &directory_entries,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_directory_entry_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test directory entries with a parent identifier that does not exist
	 */
	result = libcdata_array_initialize(
	          &directory_entries,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_identifier = 999;

	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          btree_file,
	          io_handle,
	          node,
	          parent_identifier,
	          directory_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory_entries,
	          &number_of_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	result = libcdata_array_free(
	          &directory_entries,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_directory_entry_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the HFS node
	 */
	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS;

	result = libfshfs_btree_node_initialize(
	          &hfs_node,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "hfs_node",
	 hfs_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_read_data(
	          hfs_node,
	          fshfs_test_catalog_btree_file_data2,
	          sizeof( fshfs_test_catalog_btree_file_data2 ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test directory entries with a parent identifier of 2
	 */
	result = libcdata_array_initialize(
	          &directory_entries,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_identifier = 2;

	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          btree_file,
	          io_handle,
	          hfs_node,
	          parent_identifier,
	          directory_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory_entries,
	          &number_of_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          directory_entries,
	          0,
	          (intptr_t **) &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "directory_entry->record_type",
	 directory_entry->record_type,
	 LIBFSHFS_RECORD_TYPE_HFS_DIRECTORY_RECORD );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->parent_identifier",
	 directory_entry->parent_identifier,
	 2 );

	result = libcdata_array_free(
	          &directory_entries,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_directory_entry_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test with the index node
	 */
	result = libfshfs_btree_node_initialize(
	          &index_node,
	          sizeof( fshfs_test_catalog_btree_file_data4 ),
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
	          fshfs_test_catalog_btree_file_data4,
	          sizeof( fshfs_test_catalog_btree_file_data4 ),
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
	          &directory_entries,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entries",
	 directory_entries );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_identifier = 2;

	result = libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node(
	          btree_file,
	          io_handle,
	          index_node,
	          parent_identifier,
	          directory_entries,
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
	          &directory_entries,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_directory_entry_free,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "directory_entries",
	 directory_entries );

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
	          &hfs_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "hfs_node",
	 hfs_node );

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
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( directory_entries != NULL )
	{
		libcdata_array_empty(
		 directory_entries,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfshfs_directory_entry_free,
		 NULL );

		libcdata_array_free(
		 &directory_entries,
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
	if( hfs_node != NULL )
	{
		libfshfs_btree_node_free(
		 &hfs_node,
		 NULL );
	}
	if( index_node != NULL )
	{
		libfshfs_btree_node_free(
		 &index_node,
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
	 "libfshfs_catalog_btree_file_get_key_from_node_by_index",
	 fshfs_test_catalog_btree_file_get_key_from_node_by_index );

	FSHFS_TEST_RUN(
	 "libfshfs_catalog_btree_file_get_sub_node_number_from_key",
	 fshfs_test_catalog_btree_file_get_sub_node_number_from_key );

	FSHFS_TEST_RUN(
	 "libfshfs_catalog_btree_file_get_thread_record_from_key",
	 fshfs_test_catalog_btree_file_get_thread_record_from_key );

	FSHFS_TEST_RUN(
	 "libfshfs_catalog_btree_file_get_thread_record_from_leaf_node",
	 fshfs_test_catalog_btree_file_get_thread_record_from_leaf_node );

	FSHFS_TEST_RUN(
	 "libfshfs_catalog_btree_file_get_directory_entry_from_key",
	 fshfs_test_catalog_btree_file_get_directory_entry_from_key );

	FSHFS_TEST_RUN(
	 "libfshfs_catalog_btree_file_get_directory_entries_from_leaf_node",
	 fshfs_test_catalog_btree_file_get_directory_entries_from_leaf_node );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
