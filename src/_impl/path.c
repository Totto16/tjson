#include "./path.h"

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

NODISCARD TjsonHelpersReadFileResult read_entire_file(const tstr* const file_path) {

	int file_descriptor = open(tstr_cstr(file_path), O_RDONLY);

	if(file_descriptor < 0) {
		return new_tjson_helpers_read_file_result_error(
		    TSTR_STATIC_LIT("Couldn't open file for reading"));
	}

#define FREE_AT_END() \
	do { \
		close(file_descriptor); \
	} while(false)

	struct stat statbuf;

	int result = fstat(file_descriptor, &statbuf);

	if(result != 0) {
		FREE_AT_END();
		return new_tjson_helpers_read_file_result_error(
		    TSTR_STATIC_LIT("Couldn't get stats of the file"));
	}

	if(statbuf.st_size < 0) {
		FREE_AT_END();
		return new_tjson_helpers_read_file_result_error(
		    TSTR_STATIC_LIT("Couldn't get the file size"));
	}

	const size_t file_size = (size_t)statbuf.st_size;

	LibCChar* const file_data = (LibCChar*)TJSON_MALLOC(file_size * sizeof(LibCChar));

	if(file_data == NULL) {
		FREE_AT_END();
		return new_tjson_helpers_read_file_result_error(
		    TSTR_STATIC_LIT("Couldn't allocate file data"));
	}

#undef FREE_AT_END
#define FREE_AT_END() \
	do { \
		close(file_descriptor); \
		TJSON_FREE(file_data); \
	} while(false)

	{
		LibCChar* buf = file_data;
		size_t remaining_size = file_size;

		while(true) {

			const ssize_t read_result = read(file_descriptor, buf, remaining_size);

			if(read_result < 0) {
				if(errno == EINTR) {
					// try again
					continue;
				}

				FREE_AT_END();
				return new_tjson_helpers_read_file_result_error(
				    TSTR_STATIC_LIT("Couldn't read from the file"));
			}

			if(read_result == 0) {
				if(remaining_size != 0) {
					FREE_AT_END();
					return new_tjson_helpers_read_file_result_error(
					    TSTR_STATIC_LIT("Read to few data"));
				}

				break;
			}

			size_t read_amount = (size_t)read_result;

			if(read_amount == remaining_size) {
				remaining_size = 0;
				buf = buf + read_amount;
				continue;
			}

			if(read_amount > remaining_size) {
				FREE_AT_END();
				return new_tjson_helpers_read_file_result_error(
				    TSTR_STATIC_LIT("File size was wrong, we expected EOF not more data"));
			}

			remaining_size -= read_amount;
			buf = buf + read_amount;
		}
	}

	const LibCInt close_result = close(file_descriptor);

#undef FREE_AT_END
#define FREE_AT_END() \
	do { \
		TJSON_FREE(file_data); \
	} while(false)

	if(close_result != 0) {
		FREE_AT_END();
		return new_tjson_helpers_read_file_result_error(TSTR_STATIC_LIT("Couldn't close file"));
	}

	const tstr result_str = tstr_own(file_data, file_size, file_size);

	return new_tjson_helpers_read_file_result_ok(result_str);
}

#undef FREE_AT_END
