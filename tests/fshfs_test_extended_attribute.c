/*
 * Library extended_attribute type test program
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
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_attribute_record.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_extended_attribute.h"

/* Inline attribute record: record_type = 0x10 (inline data), data_size = 4, data = "TEST"
 */
uint8_t fshfs_test_extended_attribute_record_data1[ 20 ] = {
	0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04,
	'T', 'E', 'S', 'T' };

/* UTF-16 big-endian attribute name: "test"
 */
uint8_t fshfs_test_extended_attribute_name1[ 8 ] = {
	0x00, 't', 0x00, 'e', 0x00, 's', 0x00, 't' };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_extended_attribute_initialize and access functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extended_attribute_operations(
     void )
{
	uint8_t buffer[ 16 ];
	uint8_t utf8_name[ 16 ];
	uint16_t utf16_name[ 16 ];

	libcerror_error_t *error                           = NULL;
	libfshfs_attribute_record_t *attribute_record      = NULL;
	libfshfs_extended_attribute_t *extended_attribute  = NULL;
	size64_t extent_size                               = 0;
	size64_t size                                      = 0;
	size_t utf8_name_size                              = 0;
	size_t utf16_name_size                             = 0;
	ssize_t read_count                                 = 0;
	off64_t extent_offset                              = 0;
	off64_t offset                                     = 0;
	uint32_t extent_flags                              = 0;
	int number_of_extents                              = 0;
	int result                                         = 0;

	/* Initialize test
	 */
	result = libfshfs_attribute_record_initialize(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_read_data(
	          attribute_record,
	          fshfs_test_extended_attribute_record_data1,
	          20,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_set_name(
	          attribute_record,
	          fshfs_test_extended_attribute_name1,
	          8,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test initialize
	 */
	result = libfshfs_extended_attribute_initialize(
	          &extended_attribute,
	          NULL,
	          NULL,
	          NULL,
	          100,
	          attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attribute",
	 extended_attribute );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test name getters
	 */
	result = libfshfs_extended_attribute_get_utf8_name_size(
	          extended_attribute,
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

	result = libfshfs_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_name,
	          "test",
	          5 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_extended_attribute_get_utf16_name_size(
	          extended_attribute,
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

	result = libfshfs_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_size, read_buffer, get_offset, seek_offset, read_buffer_at_offset
	 */
	result = libfshfs_extended_attribute_get_size(
	          extended_attribute,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 4 );

	read_count = libfshfs_extended_attribute_read_buffer(
	              extended_attribute,
	              buffer,
	              4,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	result = memory_compare(
	          buffer,
	          "TEST",
	          4 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_extended_attribute_get_offset(
	          extended_attribute,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 4 );

	offset = libfshfs_extended_attribute_seek_offset(
	          extended_attribute,
	          1,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 1 );

	read_count = libfshfs_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              buffer,
	              2,
	              1,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2 );

	result = memory_compare(
	          buffer,
	          "ES",
	          2 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_number_of_extents and get_extent_by_index
	 */
	result = libfshfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

	result = libfshfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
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

	/* Test error cases
	 */
	result = libfshfs_extended_attribute_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extended_attribute_get_utf8_name(
	          NULL,
	          utf8_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extended_attribute_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extended_attribute_get_utf16_name(
	          NULL,
	          utf16_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_extended_attribute_read_buffer(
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

	read_count = libfshfs_extended_attribute_read_buffer_at_offset(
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

	offset = libfshfs_extended_attribute_seek_offset(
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

	result = libfshfs_extended_attribute_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extended_attribute_get_size(
	          NULL,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extended_attribute_get_number_of_extents(
	          NULL,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfshfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "extended_attribute",
	 extended_attribute );

	result = libfshfs_extended_attribute_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          100,
	          attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_extended_attribute_initialize(
	          &extended_attribute,
	          NULL,
	          NULL,
	          NULL,
	          100,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_attribute_record_free(
	          &attribute_record,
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
	if( extended_attribute != NULL )
	{
		libfshfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( attribute_record != NULL )
	{
		libfshfs_attribute_record_free(
		 &attribute_record,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

/* Tests the libfshfs_extended_attribute_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extended_attribute_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_extended_attribute_free(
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
	 "libfshfs_extended_attribute_operations",
	 fshfs_test_extended_attribute_operations );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	FSHFS_TEST_RUN(
	 "libfshfs_extended_attribute_free",
	 fshfs_test_extended_attribute_free );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
