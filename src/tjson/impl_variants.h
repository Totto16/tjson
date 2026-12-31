#pragma once

#include "./variants.h"

#ifndef _TJSON_IMPL_INTERNAL__
	#error "can only be used internally"
#endif

#define VARIANT_IMPL_JSON_IMPL_VARIANTS_COMPILED_WITH_NARROWED_ENUMS \
	VARIANT_IMPL_JSON_VARIANTS_COMPILED_WITH_NARROWED_ENUMS

#if !defined(_TJSON_USE_VARIANT_IMPL)
	#error "'_TJSON_USE_VARIANT_IMPL' needs to be defined"
#elif _TJSON_USE_VARIANT_IMPL == 1
	#include "json_impl_variants.h"
#elif _TJSON_USE_VARIANT_IMPL == 0
	#ifndef TJSON_ALLOW_BOOTSTRAP
		#error "tjson bootstrap not allowed"
	#else
		#include "./bootstrap_impl_variants.h"
	#endif
#else
	#error "_TJSON_USE_VARIANT_IMPL has to be 0 or 1"
#endif
