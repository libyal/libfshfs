/*
 * Library file_entry type test program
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

#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_directory_entry.h"
#include "../libfshfs/libfshfs_file_entry.h"
#include "../libfshfs/libfshfs_file_record.h"
#include "../libfshfs/libfshfs_file_system.h"
#include "../libfshfs/libfshfs_io_handle.h"

uint8_t fshfs_test_file_entry_record_data1[ 248 ] = {
	0x00, 0x02, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5e, 0xc9, 0xd3, 0xe6, 0x1f,
	0xc9, 0xd3, 0xe6, 0x1f, 0xc9, 0xd3, 0xe6, 0x1f, 0xc9, 0xd3, 0xe7, 0x78, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x81, 0x80, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xeb,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x38, 0xdf, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t fshfs_test_file_entry_name1[ 8 ] = {
	0x00, 'f', 0x00, 'i', 0x00, 'l', 0x00, 'e' };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_file_entry_initialize and metadata getter functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_initialize(
     void )
{
	uint8_t utf8_name[ 16 ];
	uint16_t utf16_name[ 16 ];

	libcerror_error_t *error                    = NULL;
	libfshfs_directory_entry_t *directory_entry = NULL;
	libfshfs_file_entry_t *file_entry           = NULL;
	libfshfs_file_record_t *file_record         = NULL;
	libfshfs_file_system_t *file_system         = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	size64_t size                               = 0;
	size_t utf8_name_size                       = 0;
	size_t utf16_name_size                      = 0;
	uint32_t access_time                        = 0;
	uint32_t backup_time                        = 0;
	uint32_t creation_time                      = 0;
	uint32_t entry_modification_time            = 0;
	uint32_t group_identifier                   = 0;
	uint32_t identifier                         = 0;
	uint32_t modification_time                  = 0;
	uint32_t owner_identifier                   = 0;
	uint32_t parent_identifier                  = 0;
	uint16_t file_mode                          = 0;
	int number_of_sub_file_entries              = 0;
	int result                                  = 0;

	/* Initialize test fixtures
	 */
	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;
	io_handle->block_size       = 4096;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          fshfs_test_file_entry_record_data1,
	          248,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry->parent_identifier = 2;
	directory_entry->catalog_record    = (intptr_t *) file_record;
	directory_entry->record_type       = LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD;
	file_record                        = NULL;

	result = libfshfs_directory_entry_set_name(
	          directory_entry,
	          fshfs_test_file_entry_name1,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases before ownership transfer
	 */
	result = libfshfs_file_entry_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	file_entry = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular initialize (file_entry takes ownership of directory_entry)
	 */
	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	directory_entry = NULL;

	/* Test metadata getters
	 */
	result = libfshfs_file_entry_get_identifier(
	          file_entry,
	          &identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 identifier,
	 (uint32_t) 0x5e );

	result = libfshfs_file_entry_get_parent_identifier(
	          file_entry,
	          &parent_identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "parent_identifier",
	 parent_identifier,
	 (uint32_t) 2 );

	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          &creation_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "creation_time",
	 creation_time,
	 (uint32_t) 0xc9d3e61fUL );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          &modification_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          &entry_modification_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          &access_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          &backup_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) 0x8180 );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          &owner_identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "owner_identifier",
	 owner_identifier,
	 (uint32_t) 0x63 );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          &group_identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "group_identifier",
	 group_identifier,
	 (uint32_t) 0x63 );

	result = libfshfs_file_entry_get_utf8_name_size(
	          file_entry,
	          &utf8_name_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 5 );

	result = libfshfs_file_entry_get_utf8_name(
	          file_entry,
	          utf8_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_name,
	          "file",
	          5 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf16_name_size(
	          file_entry,
	          &utf16_name_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 5 );

	result = libfshfs_file_entry_get_utf16_name(
	          file_entry,
	          utf16_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 0xeb );

	/* Test error cases on getters
	 */
	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_file_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
	result = libfshfs_file_entry_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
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
	return( 0 );
}

/* Tests the libfshfs_file_entry getter functions on initialized entries
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_getters(
     void )
{
	uint8_t file_record_data[ 248 ];
	uint8_t name_data[ 8 ]                              = { 0, 'd', 0, 'e', 0, 'v', 0, '0' };
	uint16_t utf16_buffer[ 16 ];
	uint8_t data_buffer[ 16 ];
	uint8_t utf8_buffer[ 16 ];

	libcerror_error_t *error                    = NULL;
	libfshfs_data_stream_t *data_stream         = NULL;
	libfshfs_directory_entry_t *directory_entry = NULL;
	libfshfs_file_entry_t *file_entry           = NULL;
	libfshfs_file_record_t *file_record         = NULL;
	libfshfs_file_system_t *file_system         = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	void *memset_result                         = NULL;
	off64_t extent_offset                       = 0;
	off64_t offset                              = 0;
	size64_t extent_size                        = 0;
	size64_t size                               = 0;
	size_t string_size                          = 0;
	ssize_t read_count                          = 0;
	uint32_t extent_flags                       = 0;
	uint32_t major_dev                          = 0;
	uint32_t minor_dev                          = 0;
	uint32_t value_32bit                        = 0;
	int value_int                               = 0;
	int result                                  = 0;

	memset_result = memory_set(
	                 file_record_data,
	                 0,
	                 248 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* HFS+ file record (0x0002), flags=0x0082, CNID=42, char device mode=0x21b6, special_permissions=0x03000001
	 */
	file_record_data[ 1 ]  = 0x02;
	file_record_data[ 3 ]  = 0x82;
	file_record_data[ 11 ] = 42;
	file_record_data[ 42 ] = 0x21;
	file_record_data[ 43 ] = 0xb6;
	file_record_data[ 44 ] = 0x03;
	file_record_data[ 47 ] = 0x01;
	file_record_data[ 71 ] = 0x55;

	result = libfshfs_io_handle_initialize(
	          &io_handle,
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

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          file_record_data,
	          248,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_name(
	          directory_entry,
	          name_data,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD,
	          (intptr_t *) file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_record = NULL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	/* Test device_identifier, device_number, number_of_links, link_identifier
	 */
	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "device_identifier",
	 value_32bit,
	 (uint32_t) 0x03000001UL );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          &minor_dev,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "major_dev",
	 major_dev,
	 3 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "minor_dev",
	 minor_dev,
	 1 );

	result = libfshfs_file_entry_get_number_of_links(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_links",
	 value_32bit,
	 1 );

	result = libfshfs_file_entry_get_link_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-regular-file / non-symlink / no-resource-fork paths
	 */
	result = libfshfs_file_entry_has_resource_fork(
	          file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          &data_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buffer,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buffer,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              data_buffer,
	              16,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buffer,
	              16,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfshfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
	          &value_int,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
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

	/* Test NULL output parameter errors with valid file_entry
	 */
	result = libfshfs_file_entry_get_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_link_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_added_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_links(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          NULL,
	          &minor_dev,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_buffer,
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_buffer,
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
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
	result = libfshfs_file_entry_free(
	          &file_entry,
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
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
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
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

/* Tests the libfshfs_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_file_entry_free(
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

/* Tests NULL file_entry error handling across public file_entry functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_error_cases(
     void )
{
	uint16_t utf16_buffer[ 4 ]                          = { 'a', 0, 0, 0 };
	uint8_t buffer[ 4 ]                                 = { 'a', 0, 0, 0 };

	libcerror_error_t *error                            = NULL;
	libfshfs_data_stream_t *data_stream                 = NULL;
	libfshfs_extended_attribute_t *extended_attribute   = NULL;
	libfshfs_file_entry_t *other_entry                  = NULL;
	off64_t offset                                      = 0;
	size64_t size                                       = 0;
	size_t string_size                                  = 0;
	ssize_t read_count                                  = 0;
	int32_t posix_time                                  = 0;
	uint32_t value_32bit                                = 0;
	uint32_t value_32bit_2                              = 0;
	uint16_t value_16bit                                = 0;
	int value_int                                       = 0;
	int result                                          = 0;

	result = libfshfs_file_entry_get_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          NULL,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_link_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_creation_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_modification_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_entry_modification_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_access_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_backup_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_added_time(
	          NULL,
	          &posix_time,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          NULL,
	          &value_16bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_links(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_owner_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_group_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          NULL,
	          &value_32bit,
	          &value_32bit_2,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_name(
	          NULL,
	          buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_name(
	          NULL,
	          utf16_buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          NULL,
	          buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          NULL,
	          utf16_buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_resource_fork(
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_resource_fork(
	          NULL,
	          &data_stream,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          NULL,
	          &value_int,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          NULL,
	          0,
	          &extended_attribute,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
	          NULL,
	          buffer,
	          1,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buffer,
	          1,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          NULL,
	          buffer,
	          1,
	          &extended_attribute,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buffer,
	          1,
	          &extended_attribute,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &value_int,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          buffer,
	          1,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_buffer,
	          1,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer(
	              NULL,
	              buffer,
	              4,
	              &error );
	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              4,
	              0,
	              &error );
	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );

	offset = libfshfs_file_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_offset(
	          NULL,
	          &offset,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          NULL,
	          &size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extents(
	          NULL,
	          &value_int,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          NULL,
	          0,
	          &offset,
	          &size,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	return(
	 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return(
	 0 );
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
	 "libfshfs_file_entry_initialize",
	 fshfs_test_file_entry_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_getters",
	 fshfs_test_file_entry_getters );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_free",
	 fshfs_test_file_entry_free );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_error_cases",
	 fshfs_test_file_entry_error_cases );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
