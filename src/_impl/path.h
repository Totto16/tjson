#pragma once

#ifndef _TJSON_IMPL_INTERNAL__
	#error "can only be used internally"
#endif

#include "../allocator.h"

#include "../_impl/utils.h"

#include <tstr.h>

#include "../tjson/impl_variants.h"
#include "../tjson/variants.h"

GENERATE_VARIANT_ALL_TJSON_HELPERS_READ_FILE_RESULT() // GCOVR_EXCL_LINE

#ifdef __cplusplus
extern "C" {
#endif

NODISCARD TjsonHelpersReadFileResult read_entire_file(const tstr* file_path);

#ifdef __cplusplus
}
#endif
