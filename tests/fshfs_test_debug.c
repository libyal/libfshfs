/*
 * Library debug functions test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_functions.h"
#include "fshfs_test_libbfio.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_debug.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_libfdatetime.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libfshfs_debug_print_btree_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_btree_attribute_flags(
     void )
{
	/* Test regular cases
	 */
	libfshfs_debug_print_btree_attribute_flags(
	 0xffffffffUL );

	libfshfs_debug_print_btree_attribute_flags(
	 0 );

	return( 1 );
}

/* Tests the libfshfs_debug_print_catalog_file_record_flags function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_catalog_file_record_flags(
     void )
{
	/* Test regular cases
	 */
	libfshfs_debug_print_catalog_file_record_flags(
	 0xffff );

	libfshfs_debug_print_catalog_file_record_flags(
	 0 );

	return( 1 );
}

/* Tests the libfshfs_debug_print_volume_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_volume_attribute_flags(
     void )
{
	/* Test regular cases
	 */
	libfshfs_debug_print_volume_attribute_flags(
	 0xffffffffUL );

	libfshfs_debug_print_volume_attribute_flags(
	 0 );

	return( 1 );
}

/* Tests the libfshfs_debug_print_attributes_record_type function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_attributes_record_type(
     void )
{
	const char *string = NULL;

	string = libfshfs_debug_print_attributes_record_type(
	          0x00000010UL );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_attributes_record_type(
	          0x00000020UL );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_attributes_record_type(
	          0x00000030UL );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_attributes_record_type(
	          0xffffffffUL );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_debug_print_btree_node_type function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_btree_node_type(
     void )
{
	const char *string = NULL;

	string = libfshfs_debug_print_btree_node_type(
	          0x00 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_btree_node_type(
	          0x01 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_btree_node_type(
	          0x02 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_btree_node_type(
	          0xff );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_btree_node_type(
	          0x55 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_debug_print_catalog_record_type function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_catalog_record_type(
     void )
{
	const char *string = NULL;

	string = libfshfs_debug_print_catalog_record_type(
	          0x0001 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_catalog_record_type(
	          0x0002 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_catalog_record_type(
	          0x0100 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_catalog_record_type(
	          0xffff );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_debug_print_text_encoding_hint function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_text_encoding_hint(
     void )
{
	const char *string = NULL;

	string = libfshfs_debug_print_text_encoding_hint(
	          0 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libfshfs_debug_print_text_encoding_hint(
	          0xffffffffUL );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_debug_print_hfs_time_value function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_hfs_time_value(
     void )
{
	uint8_t byte_stream[ 4 ] = { 0xc9, 0xd3, 0xe6, 0x1f };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfshfs_debug_print_hfs_time_value(
	          "fshfs_test_debug_print_hfs_time_value",
	          "time\t\t\t\t",
	          byte_stream,
	          4,
	          LIBFDATETIME_ENDIAN_BIG,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
	          0,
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
	result = libfshfs_debug_print_hfs_time_value(
	          "fshfs_test_debug_print_hfs_time_value",
	          "time\t\t\t\t",
	          NULL,
	          4,
	          LIBFDATETIME_ENDIAN_BIG,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfshfs_debug_print_string_value and UTF-16 print functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_string_values(
     void )
{
	uint8_t ascii_stream[ 4 ] = { 'T', 'e', 's', 't' };
	uint8_t utf16_stream[ 8 ] = { 0x00, 'T', 0x00, 'e', 0x00, 's', 0x00, 't' };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	result = libfshfs_debug_print_string_value(
	          "fshfs_test_debug_print_string_values",
	          "name\t\t\t\t",
	          ascii_stream,
	          4,
	          LIBFSHFS_CODEPAGE_ASCII,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_debug_print_utf16_string_value(
	          "fshfs_test_debug_print_string_values",
	          "name\t\t\t\t",
	          utf16_stream,
	          8,
	          LIBFSHFS_ENDIAN_BIG,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_debug_print_utf16_name_value(
	          "fshfs_test_debug_print_string_values",
	          "name\t\t\t\t",
	          utf16_stream,
	          8,
	          LIBFSHFS_ENDIAN_BIG,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the libfshfs_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ]               = { 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_debug_print_read_offsets(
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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

#if defined( HAVE_DEBUG_OUTPUT )

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_btree_attribute_flags",
	 fshfs_test_debug_print_btree_attribute_flags );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_catalog_file_record_flags",
	 fshfs_test_debug_print_catalog_file_record_flags );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_volume_attribute_flags",
	 fshfs_test_debug_print_volume_attribute_flags );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_attributes_record_type",
	 fshfs_test_debug_print_attributes_record_type );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_btree_node_type",
	 fshfs_test_debug_print_btree_node_type );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_catalog_record_type",
	 fshfs_test_debug_print_catalog_record_type );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_text_encoding_hint",
	 fshfs_test_debug_print_text_encoding_hint );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_hfs_time_value",
	 fshfs_test_debug_print_hfs_time_value );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_string_values",
	 fshfs_test_debug_print_string_values );

	FSHFS_TEST_RUN(
	 "libfshfs_debug_print_read_offsets",
	 fshfs_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */
}
