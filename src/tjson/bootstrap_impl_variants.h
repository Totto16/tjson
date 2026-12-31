
#pragma once

/** Generated header
 * with: c_variant_generator
 * version: 1.1.4
 * commit: a34d98e9816d
 * date: 2026-12-31T22:41:04.381Z
 * repo: https://github.com/Totto16/c_variant_generator
 * lang: JS / TS
 * ABI: v1.0.1
 **/

// NOTE: manually stripped an changed in some parts

/* NOLINTBEGIN(readability-identifier-naming,bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp,bugprone-macro-parentheses)
 */

#ifdef __cplusplus

	#if defined(__clang__)
		#define __INTERNALS_IGNORE_C_COMPOUND_LITERALS_ERROR_IN_CPP() \
			_Pragma("GCC diagnostic ignored \"-Wc99-extensions\"")
	#elif defined(__GNUC__)
	/* I don't care, that this disables many errors, as this header should only be used from C, if
	 * it is used fom C++, the errors don't matter */
		#define __INTERNALS_IGNORE_C_COMPOUND_LITERALS_ERROR_IN_CPP() \
			_Pragma("GCC diagnostic ignored \"-Wpedantic\"")
	#else
		#define __INTERNALS_IGNORE_C_COMPOUND_LITERALS_ERROR_IN_CPP()
	#endif

	#define __INTERNAL_VARIANT_DECLARATION_START_IMPL_() \
		_Pragma("GCC diagnostic push") __INTERNALS_IGNORE_C_COMPOUND_LITERALS_ERROR_IN_CPP()
	#define __INTERNAL_VARIANT_DECLARATION_END_IMPL_() _Pragma("GCC diagnostic pop")
#else
	#define __INTERNAL_VARIANT_DECLARATION_START_IMPL_()
	#define __INTERNAL_VARIANT_DECLARATION_END_IMPL_()
#endif

#include <tstr.h>

#ifdef __cplusplus
extern "C" {
__INTERNAL_VARIANT_DECLARATION_START_IMPL_()
#endif

// utils macros

#if !defined(VARIANT_IMPL_JSON_IMPL_VARIANTS_COMPILED_WITH_NARROWED_ENUMS)
	#error \
	    "define 'VARIANT_IMPL_JSON_IMPL_VARIANTS_COMPILED_WITH_NARROWED_ENUMS' to make enums work in all cases"
#elif VARIANT_IMPL_JSON_IMPL_VARIANTS_COMPILED_WITH_NARROWED_ENUMS == 1
	#define _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(x) : x
#elif VARIANT_IMPL_JSON_IMPL_VARIANTS_COMPILED_WITH_NARROWED_ENUMS == 0
	#define _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(x)
#else
	#error \
	    "value of 'VARIANT_IMPL_JSON_IMPL_VARIANTS_COMPILED_WITH_NARROWED_ENUMS' can only be 0 or 1 (like a boolean)"
#endif

#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202000) || __cplusplus
	#define JSON_IMPL_VARIANTS_NODISCARD [[nodiscard]]
	#define JSON_IMPL_VARIANTS_MAYBE_UNUSED [[maybe_unused]]
#else
    // see e.g. https://www.gnu.org/software/gnulib/manual/html_node/Attributes.html
	#define JSON_IMPL_VARIANTS_NODISCARD __attribute__((__warn_unused_result__))
	#define JSON_IMPL_VARIANTS_MAYBE_UNUSED __attribute__((__unused__))
#endif

#define JSON_IMPL_VARIANTS_UNUSED(v) ((void)(v))

// cool trick from here:
// https://stackoverflow.com/questions/777261/avoiding-unused-variables-warnings-when-using-assert-in-a-release-build
#ifdef NDEBUG
	#define JSON_IMPL_VARIANTS_UNREACHABLE() \
		do { \
			fprintf(stderr, "[%s %s:%d]: UNREACHABLE\n", __func__, __FILE__, __LINE__); \
			exit(EXIT_FAILURE); \
		} while(false)
#else
	#include <assert.h>

	#define JSON_IMPL_VARIANTS_UNREACHABLE() \
		do { \
			assert(false && "UNREACHABLE"); /* NOLINT(cert-dcl03-c,misc-static-assert) */ \
		} while(false)
#endif

// end utils macros

#ifndef VARIANT_CASE_END
	#define VARIANT_CASE_END() \
		JSON_IMPL_VARIANTS_UNREACHABLE_WITH_MESSAGE_SINGLE( \
		    "macro trick with for loops for getting the value was implemented wrong")
#endif

#ifndef VARIANT_STATE_ASSERT
	#define VARIANT_STATE_ASSERT(state, expected_state, variant_name, VariantName) \
		do { \
			if((state) != (expected_state)) { \
				tstr_static const state_str = \
				    _impl_get_state_string_for_variant_##variant_name(state); \
				tstr_static const expected_state_str = \
				    _impl_get_state_string_for_variant_##variant_name(expected_state); \
				JSON_IMPL_VARIANTS_UNREACHABLE_WITH_MESSAGE( \
				    "Invalid variant access for variant '%s': state was " TSTR_FMT \
				    " but expected " TSTR_FMT, \
				    VariantName, TSTR_STATIC_FMT_ARGS(state_str), \
				    TSTR_STATIC_FMT_ARGS(expected_state_str)); \
			} \
		} while(false)
#endif

#define JSON_IMPL_VARIANTS_UNREACHABLE_WITH_MESSAGE(msg, ...) \
	do { \
		fprintf(stderr, "[%s %s:%d]: UNREACHABLE: " msg "\n", __func__, __FILE__, __LINE__, \
		        __VA_ARGS__); \
		JSON_IMPL_VARIANTS_UNREACHABLE(); \
	} while(false)

#define JSON_IMPL_VARIANTS_UNREACHABLE_WITH_MESSAGE_SINGLE(msg) \
	JSON_IMPL_VARIANTS_UNREACHABLE_WITH_MESSAGE(msg "%s", "")

#define VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT(state, expected_state) \
	VARIANT_STATE_ASSERT(state, expected_state, tjson_helpers_utf8_next_char_result, \
	                     "TjsonHelpersUtf8NextCharResult")

#define GENERATE_VARIANT_ENUM_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT() \
	/* @enum value */ \
	typedef enum _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(bool) { \
		TjsonHelpersUtf8NextCharResultTypeOk = false, \
		TjsonHelpersUtf8NextCharResultTypeError = true \
	} TjsonHelpersUtf8NextCharResultType;

#define GENERATE_VARIANT_CORE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT() \
	__INTERNAL_VARIANT_DECLARATION_START_IMPL_() \
	/* raw union for variant */ \
	typedef union { \
		Utf8Codepoint ok; \
		JsonError error; \
	} _AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE; \
\
	/* tagged union (variant) implementation */ \
	typedef struct { \
		TjsonHelpersUtf8NextCharResultType \
		    _variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_utf8_next_char_result_data_member; \
	} TjsonHelpersUtf8NextCharResult; \
	typedef struct { \
		TjsonHelpersUtf8NextCharResultType \
		    _variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_utf8_next_char_result_data_member; \
	} AssertTypeImplForTjsonHelpersUtf8NextCharResultImpl_1_DONT_USE_; \
	typedef struct { \
		_AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_utf8_next_char_result_data_member; \
		TjsonHelpersUtf8NextCharResultType \
		    _variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member; \
	} AssertTypeImplForTjsonHelpersUtf8NextCharResultImpl_2_DONT_USE_; \
	static_assert(sizeof(AssertTypeImplForTjsonHelpersUtf8NextCharResultImpl_1_DONT_USE_) <= \
	                  sizeof(AssertTypeImplForTjsonHelpersUtf8NextCharResultImpl_2_DONT_USE_), \
	              "Size for variant TjsonHelpersUtf8NextCharResult not smaller as the inverted " \
	              "order, current order: tag is first"); \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	_impl_get_state_string_for_variant_tjson_helpers_utf8_next_char_result( \
	    TjsonHelpersUtf8NextCharResultType const enum_value) { \
		_Pragma("GCC diagnostic push") \
		    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ \
		    switch(enum_value) { \
		_Pragma("GCC diagnostic pop") case TjsonHelpersUtf8NextCharResultTypeOk: { \
			return TSTR_STATIC_LIT("ok"); \
		} \
		case TjsonHelpersUtf8NextCharResultTypeError: { \
			return TSTR_STATIC_LIT("error"); \
		} \
		default: { \
			return TSTR_STATIC_LIT("<unknown>"); \
		} \
		} \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersUtf8NextCharResultType \
	get_current_tag_type_for_tjson_helpers_utf8_next_char_result( \
	    TjsonHelpersUtf8NextCharResult const variant_entry) { \
		return variant_entry._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	get_current_tag_name_for_tjson_helpers_utf8_next_char_result( \
	    TjsonHelpersUtf8NextCharResult const variant_entry) { \
		return _impl_get_state_string_for_variant_tjson_helpers_utf8_next_char_result( \
		    variant_entry._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersUtf8NextCharResult \
	new_tjson_helpers_utf8_next_char_result_ok(Utf8Codepoint const value) { \
		return (TjsonHelpersUtf8NextCharResult){ \
		    ._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member = \
		        TjsonHelpersUtf8NextCharResultTypeOk, \
		    ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE){ \
		            .ok = value}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline Utf8Codepoint \
	tjson_helpers_utf8_next_char_result_get_as_ok( \
	    TjsonHelpersUtf8NextCharResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member, \
		    TjsonHelpersUtf8NextCharResultTypeOk); \
		return variant_entry._variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline Utf8Codepoint* \
	tjson_helpers_utf8_next_char_result_get_as_ok_mut_ref( \
	    TjsonHelpersUtf8NextCharResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member, \
		    TjsonHelpersUtf8NextCharResultTypeOk); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline Utf8Codepoint const* \
	tjson_helpers_utf8_next_char_result_get_as_ok_const_ref( \
	    const TjsonHelpersUtf8NextCharResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member, \
		    TjsonHelpersUtf8NextCharResultTypeOk); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersUtf8NextCharResult \
	new_tjson_helpers_utf8_next_char_result_error(JsonError const value) { \
		return (TjsonHelpersUtf8NextCharResult){ \
		    ._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member = \
		        TjsonHelpersUtf8NextCharResultTypeError, \
		    ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE){ \
		            .error = value}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline JsonError \
	tjson_helpers_utf8_next_char_result_get_as_error( \
	    TjsonHelpersUtf8NextCharResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member, \
		    TjsonHelpersUtf8NextCharResultTypeError); \
		return variant_entry._variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
		    .error; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline JsonError* \
	tjson_helpers_utf8_next_char_result_get_as_error_mut_ref( \
	    TjsonHelpersUtf8NextCharResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member, \
		    TjsonHelpersUtf8NextCharResultTypeError); \
		return &(variant_entry->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
		             .error); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline JsonError const* \
	tjson_helpers_utf8_next_char_result_get_as_error_const_ref( \
	    const TjsonHelpersUtf8NextCharResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member, \
		    TjsonHelpersUtf8NextCharResultTypeError); \
		return &(variant_entry->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
		             .error); \
	} \
\
	_Pragma("GCC poison _impl_get_state_string_for_variant_tjson_helpers_utf8_next_char_result") \
	    __INTERNAL_VARIANT_DECLARATION_END_IMPL_()

#define GENERATE_VARIANT_ALL_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT() \
	GENERATE_VARIANT_ENUM_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT() \
	GENERATE_VARIANT_CORE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT()

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(Utf8Codepoint const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(Utf8Codepoint var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeOk)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(const Utf8Codepoint* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(Utf8Codepoint* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(JsonError const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			             .error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(JsonError var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			             .error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeError)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(const JsonError* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			              .error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member == \
	   TjsonHelpersUtf8NextCharResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(JsonError* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			              .error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_NOT_OK(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member != \
	   TjsonHelpersUtf8NextCharResultTypeOk)

#define IF_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_NOT_ERROR(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member != \
	   TjsonHelpersUtf8NextCharResultTypeError)

#define SWITCH_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT(variant_entry) \
	_Pragma("GCC diagnostic push") \
	    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ switch( \
	        (variant_entry)._variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member) \
	        _Pragma("GCC diagnostic pop")

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(Utf8Codepoint const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(Utf8Codepoint var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_IGN() \
	case TjsonHelpersUtf8NextCharResultTypeOk:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(const Utf8Codepoint* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(Utf8Codepoint* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(JsonError const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			             .error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(JsonError var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			             .error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_IGN() \
	case TjsonHelpersUtf8NextCharResultTypeError:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(const JsonError* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			              .error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_NEXT_CHAR_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8NextCharResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
		        false) \
			for(JsonError* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_next_char_result_data_member \
			              .error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl = \
			        false)

// TODO: maybe use different identifier names for implementations, so that this doesn't trigger a
// poisoned identifier error: see
//  https://github.com/Totto16/trc/commit/07901470b42f00e415f15d9985b524d2a5aa3b00
#pragma GCC poison _variant_tag_for_tjson_helpers_utf8_next_char_result_tag_member _variant_data_for_tjson_helpers_utf8_next_char_result_data_member _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_next_char_result_variant_impl _AnonymousUnionForVariantTjsonHelpersUtf8NextCharResultImpl_DONT_USE AssertTypeImplForTjsonHelpersUtf8NextCharResultImpl_1_DONT_USE_ AssertTypeImplForTjsonHelpersUtf8NextCharResultImpl_2_DONT_USE_

#define VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT(state, expected_state) \
	VARIANT_STATE_ASSERT(state, expected_state, tjson_helpers_read_file_result, \
	                     "TjsonHelpersReadFileResult")

#define GENERATE_VARIANT_ENUM_TJSON_HELPERS_READ_FILE_RESULT() \
	/* @enum value */ \
	typedef enum _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(bool) { \
		TjsonHelpersReadFileResultTypeOk = false, \
		TjsonHelpersReadFileResultTypeError = true \
	} TjsonHelpersReadFileResultType;

#define GENERATE_VARIANT_CORE_TJSON_HELPERS_READ_FILE_RESULT() \
	__INTERNAL_VARIANT_DECLARATION_START_IMPL_() \
	typedef struct { \
		tstr file; \
	} _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_; \
\
	typedef struct { \
		tstr_static error; \
	} _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_; \
\
	/* raw union for variant */ \
	typedef union { \
		_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ \
		    ok; \
		_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ \
		    error; \
	} _AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE; \
\
	/* tagged union (variant) implementation */ \
	typedef struct { \
		TjsonHelpersReadFileResultType _variant_tag_for_tjson_helpers_read_file_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_read_file_result_data_member; \
	} TjsonHelpersReadFileResult; \
	typedef struct { \
		TjsonHelpersReadFileResultType _variant_tag_for_tjson_helpers_read_file_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_read_file_result_data_member; \
	} AssertTypeImplForTjsonHelpersReadFileResultImpl_1_DONT_USE_; \
	typedef struct { \
		_AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_read_file_result_data_member; \
		TjsonHelpersReadFileResultType _variant_tag_for_tjson_helpers_read_file_result_tag_member; \
	} AssertTypeImplForTjsonHelpersReadFileResultImpl_2_DONT_USE_; \
	static_assert(sizeof(AssertTypeImplForTjsonHelpersReadFileResultImpl_1_DONT_USE_) <= \
	                  sizeof(AssertTypeImplForTjsonHelpersReadFileResultImpl_2_DONT_USE_), \
	              "Size for variant TjsonHelpersReadFileResult not smaller as the inverted " \
	              "order, current order: tag is first"); \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	_impl_get_state_string_for_variant_tjson_helpers_read_file_result( \
	    TjsonHelpersReadFileResultType const enum_value) { \
		_Pragma("GCC diagnostic push") \
		    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ \
		    switch(enum_value) { \
		_Pragma("GCC diagnostic pop") case TjsonHelpersReadFileResultTypeOk: { \
			return TSTR_STATIC_LIT("ok"); \
		} \
		case TjsonHelpersReadFileResultTypeError: { \
			return TSTR_STATIC_LIT("error"); \
		} \
		default: { \
			return TSTR_STATIC_LIT("<unknown>"); \
		} \
		} \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersReadFileResultType \
	get_current_tag_type_for_tjson_helpers_read_file_result( \
	    TjsonHelpersReadFileResult const variant_entry) { \
		return variant_entry._variant_tag_for_tjson_helpers_read_file_result_tag_member; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	get_current_tag_name_for_tjson_helpers_read_file_result( \
	    TjsonHelpersReadFileResult const variant_entry) { \
		return _impl_get_state_string_for_variant_tjson_helpers_read_file_result( \
		    variant_entry._variant_tag_for_tjson_helpers_read_file_result_tag_member); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersReadFileResult \
	new_tjson_helpers_read_file_result_ok(tstr const file) { \
		return (TjsonHelpersReadFileResult){ \
		    ._variant_tag_for_tjson_helpers_read_file_result_tag_member = \
		        TjsonHelpersReadFileResultTypeOk, \
		    ._variant_data_for_tjson_helpers_read_file_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE){ \
		            .ok = \
		                (_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_){ \
		                    .file = file}}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ \
	tjson_helpers_read_file_result_get_as_ok(TjsonHelpersReadFileResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_read_file_result_tag_member, \
		    TjsonHelpersReadFileResultTypeOk); \
		return variant_entry._variant_data_for_tjson_helpers_read_file_result_data_member.ok; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_* \
	tjson_helpers_read_file_result_get_as_ok_mut_ref( \
	    TjsonHelpersReadFileResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_read_file_result_tag_member, \
		    TjsonHelpersReadFileResultTypeOk); \
		return &(variant_entry->_variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline const _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_* \
	tjson_helpers_read_file_result_get_as_ok_const_ref( \
	    const TjsonHelpersReadFileResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_read_file_result_tag_member, \
		    TjsonHelpersReadFileResultTypeOk); \
		return &(variant_entry->_variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersReadFileResult \
	new_tjson_helpers_read_file_result_error(tstr_static const error) { \
		return (TjsonHelpersReadFileResult){ \
		    ._variant_tag_for_tjson_helpers_read_file_result_tag_member = \
		        TjsonHelpersReadFileResultTypeError, \
		    ._variant_data_for_tjson_helpers_read_file_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE){ \
		            .error = \
		                (_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_){ \
		                    .error = error}}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ \
	tjson_helpers_read_file_result_get_as_error(TjsonHelpersReadFileResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_read_file_result_tag_member, \
		    TjsonHelpersReadFileResultTypeError); \
		return variant_entry._variant_data_for_tjson_helpers_read_file_result_data_member.error; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_* \
	tjson_helpers_read_file_result_get_as_error_mut_ref( \
	    TjsonHelpersReadFileResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_read_file_result_tag_member, \
		    TjsonHelpersReadFileResultTypeError); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_read_file_result_data_member.error); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline const _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_* \
	tjson_helpers_read_file_result_get_as_error_const_ref( \
	    const TjsonHelpersReadFileResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_READ_FILE_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_read_file_result_tag_member, \
		    TjsonHelpersReadFileResultTypeError); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_read_file_result_data_member.error); \
	} \
\
	_Pragma("GCC poison _impl_get_state_string_for_variant_tjson_helpers_read_file_result") \
	    __INTERNAL_VARIANT_DECLARATION_END_IMPL_()

#define GENERATE_VARIANT_ALL_TJSON_HELPERS_READ_FILE_RESULT() \
	GENERATE_VARIANT_ENUM_TJSON_HELPERS_READ_FILE_RESULT() \
	GENERATE_VARIANT_CORE_TJSON_HELPERS_READ_FILE_RESULT()

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ const \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeOk)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(const _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_* const \
			        var_name = \
			            &((variant_entry) \
			                  ->_variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_* const \
			        var_name = \
			            &((variant_entry) \
			                  ->_variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ const \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeError)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(const _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_read_file_result_tag_member == \
	   TjsonHelpersReadFileResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_NOT_OK(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member != \
	   TjsonHelpersReadFileResultTypeOk)

#define IF_TJSON_HELPERS_READ_FILE_RESULT_IS_NOT_ERROR(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member != \
	   TjsonHelpersReadFileResultTypeError)

#define SWITCH_TJSON_HELPERS_READ_FILE_RESULT(variant_entry) \
	_Pragma("GCC diagnostic push") \
	    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ switch( \
	        (variant_entry)._variant_tag_for_tjson_helpers_read_file_result_tag_member) \
	        _Pragma("GCC diagnostic pop")

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ const \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_IGN() case TjsonHelpersReadFileResultTypeOk:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(const _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_* const \
			        var_name = \
			            &((variant_entry) \
			                  ->_variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_* const \
			        var_name = \
			            &((variant_entry) \
			                  ->_variant_data_for_tjson_helpers_read_file_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ const \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_IGN() case TjsonHelpersReadFileResultTypeError:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(const _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_READ_FILE_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersReadFileResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_read_file_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl = \
			        false)

// TODO: maybe use different identifier names for implementations, so that this doesn't trigger a
// poisoned identifier error: see
//  https://github.com/Totto16/trc/commit/07901470b42f00e415f15d9985b524d2a5aa3b00
#pragma GCC poison _variant_tag_for_tjson_helpers_read_file_result_tag_member _variant_data_for_tjson_helpers_read_file_result_data_member _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_read_file_result_variant_impl _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_0_name_ok_impl_ _variant_impl_unnamed_struct_for_variant_tjson_helpers_read_file_result_id_1_name_error_impl_ _AnonymousUnionForVariantTjsonHelpersReadFileResultImpl_DONT_USE AssertTypeImplForTjsonHelpersReadFileResultImpl_1_DONT_USE_ AssertTypeImplForTjsonHelpersReadFileResultImpl_2_DONT_USE_

#define VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT(state, expected_state) \
	VARIANT_STATE_ASSERT(state, expected_state, tjson_helpers_simple_regex_result, \
	                     "TjsonHelpersSimpleRegexResult")

#define GENERATE_VARIANT_ENUM_TJSON_HELPERS_SIMPLE_REGEX_RESULT() \
	/* @enum value */ \
	typedef enum _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(bool) { \
		TjsonHelpersSimpleRegexResultTypeOk = false, \
		TjsonHelpersSimpleRegexResultTypeError = true \
	} TjsonHelpersSimpleRegexResultType;

#define GENERATE_VARIANT_CORE_TJSON_HELPERS_SIMPLE_REGEX_RESULT() \
	__INTERNAL_VARIANT_DECLARATION_START_IMPL_() \
	/* raw union for variant */ \
	typedef union { \
		SimpleRegex ok; \
		tstr error; \
	} _AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE; \
\
	/* tagged union (variant) implementation */ \
	typedef struct { \
		TjsonHelpersSimpleRegexResultType \
		    _variant_tag_for_tjson_helpers_simple_regex_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_simple_regex_result_data_member; \
	} TjsonHelpersSimpleRegexResult; \
	typedef struct { \
		TjsonHelpersSimpleRegexResultType \
		    _variant_tag_for_tjson_helpers_simple_regex_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_simple_regex_result_data_member; \
	} AssertTypeImplForTjsonHelpersSimpleRegexResultImpl_1_DONT_USE_; \
	typedef struct { \
		_AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_simple_regex_result_data_member; \
		TjsonHelpersSimpleRegexResultType \
		    _variant_tag_for_tjson_helpers_simple_regex_result_tag_member; \
	} AssertTypeImplForTjsonHelpersSimpleRegexResultImpl_2_DONT_USE_; \
	static_assert(sizeof(AssertTypeImplForTjsonHelpersSimpleRegexResultImpl_1_DONT_USE_) <= \
	                  sizeof(AssertTypeImplForTjsonHelpersSimpleRegexResultImpl_2_DONT_USE_), \
	              "Size for variant TjsonHelpersSimpleRegexResult not smaller as the inverted " \
	              "order, current order: tag is first"); \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	_impl_get_state_string_for_variant_tjson_helpers_simple_regex_result( \
	    TjsonHelpersSimpleRegexResultType const enum_value) { \
		_Pragma("GCC diagnostic push") \
		    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ \
		    switch(enum_value) { \
		_Pragma("GCC diagnostic pop") case TjsonHelpersSimpleRegexResultTypeOk: { \
			return TSTR_STATIC_LIT("ok"); \
		} \
		case TjsonHelpersSimpleRegexResultTypeError: { \
			return TSTR_STATIC_LIT("error"); \
		} \
		default: { \
			return TSTR_STATIC_LIT("<unknown>"); \
		} \
		} \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersSimpleRegexResultType \
	get_current_tag_type_for_tjson_helpers_simple_regex_result( \
	    TjsonHelpersSimpleRegexResult const variant_entry) { \
		return variant_entry._variant_tag_for_tjson_helpers_simple_regex_result_tag_member; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	get_current_tag_name_for_tjson_helpers_simple_regex_result( \
	    TjsonHelpersSimpleRegexResult const variant_entry) { \
		return _impl_get_state_string_for_variant_tjson_helpers_simple_regex_result( \
		    variant_entry._variant_tag_for_tjson_helpers_simple_regex_result_tag_member); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersSimpleRegexResult \
	new_tjson_helpers_simple_regex_result_ok(SimpleRegex const value) { \
		return (TjsonHelpersSimpleRegexResult){ \
		    ._variant_tag_for_tjson_helpers_simple_regex_result_tag_member = \
		        TjsonHelpersSimpleRegexResultTypeOk, \
		    ._variant_data_for_tjson_helpers_simple_regex_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE){.ok = \
		                                                                                  value}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline SimpleRegex \
	tjson_helpers_simple_regex_result_get_as_ok( \
	    TjsonHelpersSimpleRegexResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_simple_regex_result_tag_member, \
		    TjsonHelpersSimpleRegexResultTypeOk); \
		return variant_entry._variant_data_for_tjson_helpers_simple_regex_result_data_member.ok; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline SimpleRegex* \
	tjson_helpers_simple_regex_result_get_as_ok_mut_ref( \
	    TjsonHelpersSimpleRegexResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member, \
		    TjsonHelpersSimpleRegexResultTypeOk); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline SimpleRegex const* \
	tjson_helpers_simple_regex_result_get_as_ok_const_ref( \
	    const TjsonHelpersSimpleRegexResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member, \
		    TjsonHelpersSimpleRegexResultTypeOk); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersSimpleRegexResult \
	new_tjson_helpers_simple_regex_result_error(tstr const value) { \
		return (TjsonHelpersSimpleRegexResult){ \
		    ._variant_tag_for_tjson_helpers_simple_regex_result_tag_member = \
		        TjsonHelpersSimpleRegexResultTypeError, \
		    ._variant_data_for_tjson_helpers_simple_regex_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE){.error = \
		                                                                                  value}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr \
	tjson_helpers_simple_regex_result_get_as_error( \
	    TjsonHelpersSimpleRegexResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_simple_regex_result_tag_member, \
		    TjsonHelpersSimpleRegexResultTypeError); \
		return variant_entry._variant_data_for_tjson_helpers_simple_regex_result_data_member \
		    .error; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr* \
	tjson_helpers_simple_regex_result_get_as_error_mut_ref( \
	    TjsonHelpersSimpleRegexResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member, \
		    TjsonHelpersSimpleRegexResultTypeError); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr const* \
	tjson_helpers_simple_regex_result_get_as_error_const_ref( \
	    const TjsonHelpersSimpleRegexResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_SIMPLE_REGEX_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member, \
		    TjsonHelpersSimpleRegexResultTypeError); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
	} \
\
	_Pragma("GCC poison _impl_get_state_string_for_variant_tjson_helpers_simple_regex_result") \
	    __INTERNAL_VARIANT_DECLARATION_END_IMPL_()

#define GENERATE_VARIANT_ALL_TJSON_HELPERS_SIMPLE_REGEX_RESULT() \
	GENERATE_VARIANT_ENUM_TJSON_HELPERS_SIMPLE_REGEX_RESULT() \
	GENERATE_VARIANT_CORE_TJSON_HELPERS_SIMPLE_REGEX_RESULT()

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(SimpleRegex const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(SimpleRegex var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeOk)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(const SimpleRegex* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(SimpleRegex* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(tstr const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(tstr var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeError)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(const tstr* const var_name = &( \
			        (variant_entry) \
			            ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_simple_regex_result_tag_member == \
	   TjsonHelpersSimpleRegexResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(tstr* const var_name = &( \
			        (variant_entry) \
			            ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_NOT_OK(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member != \
	   TjsonHelpersSimpleRegexResultTypeOk)

#define IF_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_NOT_ERROR(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member != \
	   TjsonHelpersSimpleRegexResultTypeError)

#define SWITCH_TJSON_HELPERS_SIMPLE_REGEX_RESULT(variant_entry) \
	_Pragma("GCC diagnostic push") \
	    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ switch( \
	        (variant_entry)._variant_tag_for_tjson_helpers_simple_regex_result_tag_member) \
	        _Pragma("GCC diagnostic pop")

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(SimpleRegex const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(SimpleRegex var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_IGN() case TjsonHelpersSimpleRegexResultTypeOk:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(const SimpleRegex* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(SimpleRegex* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(tstr const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(tstr var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_IGN() \
	case TjsonHelpersSimpleRegexResultTypeError:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(const tstr* const var_name = &( \
			        (variant_entry) \
			            ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_SIMPLE_REGEX_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersSimpleRegexResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
		        false) \
			for(tstr* const var_name = &( \
			        (variant_entry) \
			            ->_variant_data_for_tjson_helpers_simple_regex_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl = \
			        false)

// TODO: maybe use different identifier names for implementations, so that this doesn't trigger a
// poisoned identifier error: see
//  https://github.com/Totto16/trc/commit/07901470b42f00e415f15d9985b524d2a5aa3b00
#pragma GCC poison _variant_tag_for_tjson_helpers_simple_regex_result_tag_member _variant_data_for_tjson_helpers_simple_regex_result_data_member _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_simple_regex_result_variant_impl _AnonymousUnionForVariantTjsonHelpersSimpleRegexResultImpl_DONT_USE AssertTypeImplForTjsonHelpersSimpleRegexResultImpl_1_DONT_USE_ AssertTypeImplForTjsonHelpersSimpleRegexResultImpl_2_DONT_USE_

#define VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT(state, expected_state) \
	VARIANT_STATE_ASSERT(state, expected_state, tjson_helpers_utf8_data_result, \
	                     "TjsonHelpersUtf8DataResult")

#define GENERATE_VARIANT_ENUM_TJSON_HELPERS_UTF8_DATA_RESULT() \
	/* @enum value */ \
	typedef enum _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(bool) { \
		TjsonHelpersUtf8DataResultTypeOk = false, \
		TjsonHelpersUtf8DataResultTypeError = true \
	} TjsonHelpersUtf8DataResultType;

#define GENERATE_VARIANT_CORE_TJSON_HELPERS_UTF8_DATA_RESULT() \
	__INTERNAL_VARIANT_DECLARATION_START_IMPL_() \
	/* raw union for variant */ \
	typedef union { \
		Utf8Data ok; \
		tstr_static error; \
	} _AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE; \
\
	/* tagged union (variant) implementation */ \
	typedef struct { \
		TjsonHelpersUtf8DataResultType _variant_tag_for_tjson_helpers_utf8_data_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_utf8_data_result_data_member; \
	} TjsonHelpersUtf8DataResult; \
	typedef struct { \
		TjsonHelpersUtf8DataResultType _variant_tag_for_tjson_helpers_utf8_data_result_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_utf8_data_result_data_member; \
	} AssertTypeImplForTjsonHelpersUtf8DataResultImpl_1_DONT_USE_; \
	typedef struct { \
		_AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_utf8_data_result_data_member; \
		TjsonHelpersUtf8DataResultType _variant_tag_for_tjson_helpers_utf8_data_result_tag_member; \
	} AssertTypeImplForTjsonHelpersUtf8DataResultImpl_2_DONT_USE_; \
	static_assert(sizeof(AssertTypeImplForTjsonHelpersUtf8DataResultImpl_1_DONT_USE_) <= \
	                  sizeof(AssertTypeImplForTjsonHelpersUtf8DataResultImpl_2_DONT_USE_), \
	              "Size for variant TjsonHelpersUtf8DataResult not smaller as the inverted " \
	              "order, current order: tag is first"); \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	_impl_get_state_string_for_variant_tjson_helpers_utf8_data_result( \
	    TjsonHelpersUtf8DataResultType const enum_value) { \
		_Pragma("GCC diagnostic push") \
		    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ \
		    switch(enum_value) { \
		_Pragma("GCC diagnostic pop") case TjsonHelpersUtf8DataResultTypeOk: { \
			return TSTR_STATIC_LIT("ok"); \
		} \
		case TjsonHelpersUtf8DataResultTypeError: { \
			return TSTR_STATIC_LIT("error"); \
		} \
		default: { \
			return TSTR_STATIC_LIT("<unknown>"); \
		} \
		} \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersUtf8DataResultType \
	get_current_tag_type_for_tjson_helpers_utf8_data_result( \
	    TjsonHelpersUtf8DataResult const variant_entry) { \
		return variant_entry._variant_tag_for_tjson_helpers_utf8_data_result_tag_member; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	get_current_tag_name_for_tjson_helpers_utf8_data_result( \
	    TjsonHelpersUtf8DataResult const variant_entry) { \
		return _impl_get_state_string_for_variant_tjson_helpers_utf8_data_result( \
		    variant_entry._variant_tag_for_tjson_helpers_utf8_data_result_tag_member); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersUtf8DataResult \
	new_tjson_helpers_utf8_data_result_ok(Utf8Data const value) { \
		return (TjsonHelpersUtf8DataResult){ \
		    ._variant_tag_for_tjson_helpers_utf8_data_result_tag_member = \
		        TjsonHelpersUtf8DataResultTypeOk, \
		    ._variant_data_for_tjson_helpers_utf8_data_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE){.ok = value}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline Utf8Data \
	tjson_helpers_utf8_data_result_get_as_ok(TjsonHelpersUtf8DataResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_utf8_data_result_tag_member, \
		    TjsonHelpersUtf8DataResultTypeOk); \
		return variant_entry._variant_data_for_tjson_helpers_utf8_data_result_data_member.ok; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline Utf8Data* \
	tjson_helpers_utf8_data_result_get_as_ok_mut_ref( \
	    TjsonHelpersUtf8DataResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member, \
		    TjsonHelpersUtf8DataResultTypeOk); \
		return &(variant_entry->_variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline Utf8Data const* \
	tjson_helpers_utf8_data_result_get_as_ok_const_ref( \
	    const TjsonHelpersUtf8DataResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member, \
		    TjsonHelpersUtf8DataResultTypeOk); \
		return &(variant_entry->_variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersUtf8DataResult \
	new_tjson_helpers_utf8_data_result_error(tstr_static const value) { \
		return (TjsonHelpersUtf8DataResult){ \
		    ._variant_tag_for_tjson_helpers_utf8_data_result_tag_member = \
		        TjsonHelpersUtf8DataResultTypeError, \
		    ._variant_data_for_tjson_helpers_utf8_data_result_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE){.error = \
		                                                                               value}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	tjson_helpers_utf8_data_result_get_as_error(TjsonHelpersUtf8DataResult const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT( \
		    variant_entry._variant_tag_for_tjson_helpers_utf8_data_result_tag_member, \
		    TjsonHelpersUtf8DataResultTypeError); \
		return variant_entry._variant_data_for_tjson_helpers_utf8_data_result_data_member.error; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static* \
	tjson_helpers_utf8_data_result_get_as_error_mut_ref( \
	    TjsonHelpersUtf8DataResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member, \
		    TjsonHelpersUtf8DataResultTypeError); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static const* \
	tjson_helpers_utf8_data_result_get_as_error_const_ref( \
	    const TjsonHelpersUtf8DataResult* const variant_entry) { \
		VARIANT_TJSON_HELPERS_UTF8_DATA_RESULT_STATE_ASSERT( \
		    variant_entry->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member, \
		    TjsonHelpersUtf8DataResultTypeError); \
		return &( \
		    variant_entry->_variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
	} \
\
	_Pragma("GCC poison _impl_get_state_string_for_variant_tjson_helpers_utf8_data_result") \
	    __INTERNAL_VARIANT_DECLARATION_END_IMPL_()

#define GENERATE_VARIANT_ALL_TJSON_HELPERS_UTF8_DATA_RESULT() \
	GENERATE_VARIANT_ENUM_TJSON_HELPERS_UTF8_DATA_RESULT() \
	GENERATE_VARIANT_CORE_TJSON_HELPERS_UTF8_DATA_RESULT()

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(Utf8Data const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(Utf8Data var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeOk)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(const Utf8Data* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeOk) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(Utf8Data* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(tstr_static const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(tstr_static var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_IGN(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeError)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(const tstr_static* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry)->_variant_tag_for_tjson_helpers_utf8_data_result_tag_member == \
	   TjsonHelpersUtf8DataResultTypeError) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(tstr_static* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_NOT_OK(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member != \
	   TjsonHelpersUtf8DataResultTypeOk)

#define IF_TJSON_HELPERS_UTF8_DATA_RESULT_IS_NOT_ERROR(variant_entry) \
	if((variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member != \
	   TjsonHelpersUtf8DataResultTypeError)

#define SWITCH_TJSON_HELPERS_UTF8_DATA_RESULT(variant_entry) \
	_Pragma("GCC diagnostic push") \
	    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ switch( \
	        (variant_entry)._variant_tag_for_tjson_helpers_utf8_data_result_tag_member) \
	        _Pragma("GCC diagnostic pop")

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(Utf8Data const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(Utf8Data var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_IGN() case TjsonHelpersUtf8DataResultTypeOk:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(const Utf8Data* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_2( \
	    variant_entry, ok)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeOk: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(Utf8Data* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.ok); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(tstr_static const var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(tstr_static var_name = \
			        ((variant_entry) \
			             ._variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_IGN() case TjsonHelpersUtf8DataResultTypeError:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(const tstr_static* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
	    variant_entry, error)

#define CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersUtf8DataResultTypeError: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
		        false) \
			for(tstr_static* const var_name = \
			        &((variant_entry) \
			              ->_variant_data_for_tjson_helpers_utf8_data_result_data_member.error); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl = \
			        false)

// TODO: maybe use different identifier names for implementations, so that this doesn't trigger a
// poisoned identifier error: see
//  https://github.com/Totto16/trc/commit/07901470b42f00e415f15d9985b524d2a5aa3b00
#pragma GCC poison _variant_tag_for_tjson_helpers_utf8_data_result_tag_member _variant_data_for_tjson_helpers_utf8_data_result_data_member _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_utf8_data_result_variant_impl _AnonymousUnionForVariantTjsonHelpersUtf8DataResultImpl_DONT_USE AssertTypeImplForTjsonHelpersUtf8DataResultImpl_1_DONT_USE_ AssertTypeImplForTjsonHelpersUtf8DataResultImpl_2_DONT_USE_

#define VARIANT_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_STATE_ASSERT(state, \
                                                                             expected_state) \
	VARIANT_STATE_ASSERT(state, expected_state, tjson_helpers_allocator_function_handle_content, \
	                     "TjsonHelpersAllocatorFunctionHandleContent")

#define GENERATE_VARIANT_ENUM_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT() \
	/* @enum value */ \
	typedef enum _IMPL_JSON_IMPL_VARIANTS_C_23_NARROW_ENUM_TO(uint8_t) { \
		TjsonHelpersAllocatorFunctionHandleTypeFailAlways = 0, \
		TjsonHelpersAllocatorFunctionHandleTypeFailAfter, \
		TjsonHelpersAllocatorFunctionHandleTypeFailNever \
	} TjsonHelpersAllocatorFunctionHandleType;

#define GENERATE_VARIANT_CORE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT() \
	__INTERNAL_VARIANT_DECLARATION_START_IMPL_() \
	typedef struct { \
		size_t count; \
	} _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_; \
\
	/* raw union for variant */ \
	typedef union { \
		_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ \
		    fail_after; \
	} _AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE; \
\
	/* tagged union (variant) implementation */ \
	typedef struct { \
		TjsonHelpersAllocatorFunctionHandleType \
		    _variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_allocator_function_handle_content_data_member; \
	} TjsonHelpersAllocatorFunctionHandleContent; \
	typedef struct { \
		TjsonHelpersAllocatorFunctionHandleType \
		    _variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member; \
		_AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_allocator_function_handle_content_data_member; \
	} AssertTypeImplForTjsonHelpersAllocatorFunctionHandleContentImpl_1_DONT_USE_; \
	typedef struct { \
		_AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE \
		    _variant_data_for_tjson_helpers_allocator_function_handle_content_data_member; \
		TjsonHelpersAllocatorFunctionHandleType \
		    _variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member; \
	} AssertTypeImplForTjsonHelpersAllocatorFunctionHandleContentImpl_2_DONT_USE_; \
	static_assert( \
	    sizeof(AssertTypeImplForTjsonHelpersAllocatorFunctionHandleContentImpl_1_DONT_USE_) <= \
	        sizeof(AssertTypeImplForTjsonHelpersAllocatorFunctionHandleContentImpl_2_DONT_USE_), \
	    "Size for variant TjsonHelpersAllocatorFunctionHandleContent not smaller as the inverted " \
	    "order, current order: tag is first"); \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	_impl_get_state_string_for_variant_tjson_helpers_allocator_function_handle_content( \
	    TjsonHelpersAllocatorFunctionHandleType const enum_value) { \
		_Pragma("GCC diagnostic push") \
		    _Pragma("GCC diagnostic ignored \"-Wswitch-bool\"") /* FOR GCC */ \
		    switch(enum_value) { \
		_Pragma("GCC diagnostic pop") case TjsonHelpersAllocatorFunctionHandleTypeFailAlways: { \
			return TSTR_STATIC_LIT("fail_always"); \
		} \
		case TjsonHelpersAllocatorFunctionHandleTypeFailAfter: { \
			return TSTR_STATIC_LIT("fail_after"); \
		} \
		case TjsonHelpersAllocatorFunctionHandleTypeFailNever: { \
			return TSTR_STATIC_LIT("fail_never"); \
		} \
		default: { \
			return TSTR_STATIC_LIT("<unknown>"); \
		} \
		} \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersAllocatorFunctionHandleType \
	get_current_tag_type_for_tjson_helpers_allocator_function_handle_content( \
	    TjsonHelpersAllocatorFunctionHandleContent const variant_entry) { \
		return variant_entry \
		    ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline tstr_static \
	get_current_tag_name_for_tjson_helpers_allocator_function_handle_content( \
	    TjsonHelpersAllocatorFunctionHandleContent const variant_entry) { \
		return _impl_get_state_string_for_variant_tjson_helpers_allocator_function_handle_content( \
		    variant_entry \
		        ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersAllocatorFunctionHandleContent \
	new_tjson_helpers_allocator_function_handle_content_fail_always(void) { \
		return (TjsonHelpersAllocatorFunctionHandleContent){ \
		    ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member = \
		        TjsonHelpersAllocatorFunctionHandleTypeFailAlways, \
		    ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE){}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersAllocatorFunctionHandleContent \
	new_tjson_helpers_allocator_function_handle_content_fail_after(size_t const count) { \
		return (TjsonHelpersAllocatorFunctionHandleContent){ \
		    ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member = \
		        TjsonHelpersAllocatorFunctionHandleTypeFailAfter, \
		    ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE){ \
		            .fail_after = \
		                (_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_){ \
		                    .count = count}}}; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ \
	tjson_helpers_allocator_function_handle_content_get_as_fail_after( \
	    TjsonHelpersAllocatorFunctionHandleContent const variant_entry) { \
		VARIANT_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_STATE_ASSERT( \
		    variant_entry \
		        ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member, \
		    TjsonHelpersAllocatorFunctionHandleTypeFailAfter); \
		return variant_entry \
		    ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
		    .fail_after; \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_* \
	tjson_helpers_allocator_function_handle_content_get_as_fail_after_mut_ref( \
	    TjsonHelpersAllocatorFunctionHandleContent* const variant_entry) { \
		VARIANT_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_STATE_ASSERT( \
		    variant_entry \
		        ->_variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member, \
		    TjsonHelpersAllocatorFunctionHandleTypeFailAfter); \
		return &( \
		    variant_entry \
		        ->_variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
		        .fail_after); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline const _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_* \
	tjson_helpers_allocator_function_handle_content_get_as_fail_after_const_ref( \
	    const TjsonHelpersAllocatorFunctionHandleContent* const variant_entry) { \
		VARIANT_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_STATE_ASSERT( \
		    variant_entry \
		        ->_variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member, \
		    TjsonHelpersAllocatorFunctionHandleTypeFailAfter); \
		return &( \
		    variant_entry \
		        ->_variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
		        .fail_after); \
	} \
\
	JSON_IMPL_VARIANTS_NODISCARD \
	JSON_IMPL_VARIANTS_MAYBE_UNUSED static inline TjsonHelpersAllocatorFunctionHandleContent \
	new_tjson_helpers_allocator_function_handle_content_fail_never(void) { \
		return (TjsonHelpersAllocatorFunctionHandleContent){ \
		    ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member = \
		        TjsonHelpersAllocatorFunctionHandleTypeFailNever, \
		    ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member = \
		        (_AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE){}}; \
	} \
\
	_Pragma("GCC poison " \
	        "_impl_get_state_string_for_variant_tjson_helpers_allocator_function_handle_content") \
	    __INTERNAL_VARIANT_DECLARATION_END_IMPL_()

#define GENERATE_VARIANT_ALL_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT() \
	GENERATE_VARIANT_ENUM_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT() \
	GENERATE_VARIANT_CORE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT()

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_ALWAYS(variant_entry) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAlways)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_2( \
	    variant_entry, fail_after)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAfter) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ const \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                 .fail_after); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_2( \
	    variant_entry, fail_after)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAfter) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                 .fail_after); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_IGN(variant_entry) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAfter)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_2( \
	    variant_entry, fail_after)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry) \
	       ->_variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAfter) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(const _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                .fail_after); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_2( \
	    variant_entry, fail_after)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	if((variant_entry) \
	       ->_variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAfter) \
		for(bool \
		        _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                .fail_after); \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_NEVER(variant_entry) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member == \
	   TjsonHelpersAllocatorFunctionHandleTypeFailNever)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_NOT_FAIL_ALWAYS(variant_entry) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member != \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAlways)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_NOT_FAIL_AFTER(variant_entry) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member != \
	   TjsonHelpersAllocatorFunctionHandleTypeFailAfter)

#define IF_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_NOT_FAIL_NEVER(variant_entry) \
	if((variant_entry) \
	       ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member != \
	   TjsonHelpersAllocatorFunctionHandleTypeFailNever)

#define SWITCH_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT(variant_entry) \
	switch((variant_entry) \
	           ._variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_ALWAYS() \
	case TjsonHelpersAllocatorFunctionHandleTypeFailAlways:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_2( \
	    variant_entry, fail_after)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersAllocatorFunctionHandleTypeFailAfter: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ const \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                 .fail_after); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_2( \
	    variant_entry, fail_after)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersAllocatorFunctionHandleTypeFailAfter: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ \
			        var_name = \
			            ((variant_entry) \
			                 ._variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                 .fail_after); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_IGN() \
	case TjsonHelpersAllocatorFunctionHandleTypeFailAfter:

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_2( \
	    variant_entry, fail_after)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_CONST_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersAllocatorFunctionHandleTypeFailAfter: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(const _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                .fail_after); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_MACRO_HELPER_IMPL_( \
    _1, _2, NAME, ...) \
	NAME

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_1( \
    variant_entry) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_2( \
	    variant_entry, fail_after)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF(...) \
	__INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_MACRO_HELPER_IMPL_( \
	    __VA_ARGS__, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_2, \
	    __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_1)( \
	    __VA_ARGS__)

#define __INTERNAL_HELPER_MACRO_DONT_USE_CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_AFTER_MUT_REF_IMPL_2( \
    variant_entry, var_name) \
	case TjsonHelpersAllocatorFunctionHandleTypeFailAfter: \
		for(bool \
		        _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		            true; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
		    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
		        false) \
			for(_variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_* const \
			        var_name = &( \
			            (variant_entry) \
			                ->_variant_data_for_tjson_helpers_allocator_function_handle_content_data_member \
			                .fail_after); \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl; \
			    _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl = \
			        false)

#define CASE_TJSON_HELPERS_ALLOCATOR_FUNCTION_HANDLE_CONTENT_IS_FAIL_NEVER() \
	case TjsonHelpersAllocatorFunctionHandleTypeFailNever:

// TODO: maybe use different identifier names for implementations, so that this doesn't trigger a
// poisoned identifier error: see
//  https://github.com/Totto16/trc/commit/07901470b42f00e415f15d9985b524d2a5aa3b00
#pragma GCC poison _variant_tag_for_tjson_helpers_allocator_function_handle_content_tag_member _variant_data_for_tjson_helpers_allocator_function_handle_content_data_member _for_macro_trick_for_if_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl _for_macro_trick_for_case_expr_impl_once_variant_tjson_helpers_allocator_function_handle_content_variant_impl _variant_impl_unnamed_struct_for_variant_tjson_helpers_allocator_function_handle_content_id_2_name_fail_after_impl_ _AnonymousUnionForVariantTjsonHelpersAllocatorFunctionHandleContentImpl_DONT_USE AssertTypeImplForTjsonHelpersAllocatorFunctionHandleContentImpl_1_DONT_USE_ AssertTypeImplForTjsonHelpersAllocatorFunctionHandleContentImpl_2_DONT_USE_

#ifdef __cplusplus
__INTERNAL_VARIANT_DECLARATION_END_IMPL_()
}
#endif

#ifdef __cplusplus
	#define CPP_DEFINE_ERROR_VARIANTS_START_DECLS() \
		namespace cpp::error_variants { \
		template <typename T> struct IsErrorVariant : std::false_type {}; \
\
		template <typename T> struct ErrorVariantConversionImpl; \
		}
	#define CPP_DEFINE_ERROR_VARIANTS_JSON_IMPL_VARIANTS() \
		namespace cpp::error_variants {}
	#if !defined(CPP_DEFINE_ERROR_VARIANTS) && !defined(CPP_DEFINE_ERROR_VARIANTS_HAVE_MULTIPLE)
		#define CPP_DEFINE_ERROR_VARIANTS() \
			CPP_DEFINE_ERROR_VARIANTS_START_DECLS() \
			CPP_DEFINE_ERROR_VARIANTS_JSON_IMPL_VARIANTS
	#else
	    // NOTE: if we have multiple generated variant header available, this macros can't be used,
	    // so disable them!
		#ifdef CPP_DEFINE_ERROR_VARIANTS
			#undef CPP_DEFINE_ERROR_VARIANTS
		#endif

		#ifndef CPP_DEFINE_ERROR_VARIANTS_HAVE_MULTIPLE
			#define CPP_DEFINE_ERROR_VARIANTS_HAVE_MULTIPLE
		#endif
	#endif

#endif

/* NOLINTEND(readability-identifier-naming,bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp,bugprone-macro-parentheses)
 */
