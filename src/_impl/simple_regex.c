#include "./simple_regex.h"

#define ERR_BUF_SIZE 512

NODISCARD TjsonHelpersSimpleRegexResult simple_regex_compile(const tstr* const str) {
	// see: https://json-schema.org/understanding-json-schema/reference/regular_expressions
	// and man regcomp

	SimpleRegex result = ZERO_STRUCT(SimpleRegex);

	// flags for the json schema regex and don't use capture groups, only return overall match
	const LibCInt compile_flags = REG_NEWLINE | REG_NOSUB;

	const LibCInt compile_result = regcomp(&result.regex, tstr_cstr(str), compile_flags);

	if(compile_result != 0) {

		char* errbuf = TJSON_MALLOC(sizeof(char) * (ERR_BUF_SIZE + 1));

		const size_t bytes_written = regerror(compile_result, NULL, errbuf, ERR_BUF_SIZE);

		if(bytes_written > ERR_BUF_SIZE) { // GCOVR_EXCL_BR_WITHOUT_HIT: 1/2
			// NOTE: I checked all possible errors, and there are no big ones, so this can't bet
			// tested
			TJSON_FREE(errbuf);                                 // GCOVR_EXCL_LINE
			return new_tjson_helpers_simple_regex_result_error( // GCOVR_EXCL_LINE
			    TSTR_LIT("error in error allocation"));         // GCOVR_EXCL_LINE
		}

		errbuf[bytes_written] = (LibCChar)'\0';
		const tstr error = tstr_own(errbuf, bytes_written, ERR_BUF_SIZE);

		return new_tjson_helpers_simple_regex_result_error(error);
	}

	return new_tjson_helpers_simple_regex_result_ok(result);
}

NODISCARD bool simple_regex_match(const SimpleRegex* const regex, const tstr* const str) {

	if(regex == NULL || str == NULL) {
		return false;
	}

#ifdef REG_STARTEND

	// define string boundaries in the first pmatch value
	const LibCInt execute_flags = REG_STARTEND;

	regmatch_t pmatch[1] = {(regmatch_t){.rm_so = 0, .rm_eo = (regoff_t)tstr_len(str)}};

	const LibCInt match_result = regexec(&(regex->regex), tstr_cstr(str), 1, pmatch, execute_flags);

#else
	const LibCInt execute_flags = 0;

	const LibCInt match_result = regexec(&(regex->regex), tstr_cstr(str), 0, NULL, execute_flags);
#endif

	if(match_result == REG_NOMATCH) {
		return false;
	}

	if(match_result == 0) { // GCOVR_EXCL_BR_WITHOUT_HIT: 1/2
		return true;
	}

	// NOTE: this is never reached, as glibc regexec returns a boolean (0 or 1 (REG_NOMATCH == 1))
	// and only returns an error (REG_BADPAT) when passed invalid flags, but the user can never
	// specify bad flags, except REG_STARTEND is defined and not supported? (so never I hope)
	return false; // GCOVR_EXCL_LINE
}

void free_simple_regex(SimpleRegex* const regex) {
	regfree(&(regex->regex));
}
