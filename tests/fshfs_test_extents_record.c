/*
 * Library extents_record functions test program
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
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_extents_record.h"
#include "../libfshfs/libfshfs_fork_descriptor.h"

uint8_t fshfs_test_extents_record_data1[ 12 ] = {
	0x00, 0x05, 0x00, 0x02, 0x00, 0x0a, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_extents_record_read_data function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_extents_record_read_data(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfshfs_fork_descriptor_t *fork_descriptor = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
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

	/* Test regular cases
	 */
	result = libfshfs_extents_record_read_data(
	          fork_descriptor,
	          16,
	          fshfs_test_extents_record_data1,
	          12,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->extents[ 0 ][ 0 ]",
	 fork_descriptor->extents[ 0 ][ 0 ],
	 (uint32_t) 21 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->extents[ 0 ][ 1 ]",
	 fork_descriptor->extents[ 0 ][ 1 ],
	 (uint32_t) 2 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->extents[ 1 ][ 0 ]",
	 fork_descriptor->extents[ 1 ][ 0 ],
	 (uint32_t) 26 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->extents[ 1 ][ 1 ]",
	 fork_descriptor->extents[ 1 ][ 1 ],
	 (uint32_t) 3 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->extents[ 2 ][ 0 ]",
	 fork_descriptor->extents[ 2 ][ 0 ],
	 (uint32_t) 0 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->extents[ 2 ][ 1 ]",
	 fork_descriptor->extents[ 2 ][ 1 ],
	 (uint32_t) 0 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "fork_descriptor->number_of_blocks_in_extents",
	 fork_descriptor->number_of_blocks_in_extents,
	 (uint32_t) 5 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_extents_record_read_data(
	          NULL,
	          16,
	          fshfs_test_extents_record_data1,
	          12,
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

	result = libfshfs_extents_record_read_data(
	          fork_descriptor,
	          16,
	          NULL,
	          12,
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

	result = libfshfs_extents_record_read_data(
	          fork_descriptor,
	          16,
	          fshfs_test_extents_record_data1,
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

	result = libfshfs_extents_record_read_data(
	          fork_descriptor,
	          16,
	          fshfs_test_extents_record_data1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( fork_descriptor != NULL )
	{
		libfshfs_fork_descriptor_free(
		 &fork_descriptor,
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
	 "libfshfs_extents_record_read_data",
	 fshfs_test_extents_record_read_data );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
