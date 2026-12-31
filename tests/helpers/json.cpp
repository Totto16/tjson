#include "./json.hpp"

#include "./cpp_types.hpp"
#include "./generic.hpp"

std::ostream& operator<<(std::ostream& os, const JsonValue& json_value) {

	auto str =
	    json_value_to_string_advanced(&json_value, {
	                                                   .indent_size = 2,
	                                                   .escape = JsonSerializeEscapeOptionDefault,
	                                               });

	os << str;

	tstr_free(&str);

	return os;
}

[[nodiscard]] bool operator==(const JsonBoolean& json_boolean1, const JsonBoolean& json_boolean2) {
	return json_boolean1.value == json_boolean2.value;
}

[[nodiscard]] bool operator==(const JsonNumber& json_number1, const JsonNumber& json_number2) {

	// NOTE: here it is fine for us, to compare float values, as this is a strict equal!
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wfloat-equal"
	return json_number1.value == json_number2.value;
#pragma GCC diagnostic pop
}

JsonStringCpp::JsonStringCpp(JsonString* value) : m_value{value} {}

[[nodiscard]] bool JsonStringCpp::operator==(const JsonStringCpp& json_string2) const {
	return json_string_eq(this->m_value, json_string2.m_value);
}

[[nodiscard]] bool JsonStringCpp::operator==(const JsonString* const json_string2) const {
	return json_string_eq(this->m_value, json_string2);
}

JsonArrayCpp::JsonArrayCpp(JsonArray* value) : m_value{value} {}

[[nodiscard]] static bool json_array_eq_impl(const JsonArray* const json_array1,
                                             const JsonArray* const json_array2) {
	const size_t size1 = json_array_get_size(json_array1);
	const size_t size2 = json_array_get_size(json_array2);

	if(size1 != size2) {
		return false;
	}

	for(size_t i = 0; i < size1; ++i) {

		const JsonValue* val1 = json_array_get_at(json_array1, i);
		const JsonValue* val2 = json_array_get_at(json_array2, i);

		if(JsonValueCpp{val1} != val2) {
			return false;
		}
	}

	return true;
}

[[nodiscard]] bool JsonArrayCpp::operator==(const JsonArrayCpp& json_array2) const {
	return json_array_eq_impl(this->m_value, json_array2.m_value);
}

[[nodiscard]] bool JsonArrayCpp::operator==(const JsonArray* const json_array2) const {
	return json_array_eq_impl(this->m_value, json_array2);
}

JsonObjectCpp::JsonObjectCpp(const JsonObject* value) : m_value{value} {}

[[nodiscard]] static bool json_object_entry_value_eq(const JsonObjectEntry* const entry1,
                                                     const JsonObjectEntry* const entry2) {

	const JsonValue value1 = json_object_entry_get_value(entry1);

	const JsonValue value2 = json_object_entry_get_value(entry2);

	return value1 == value2;
}

[[nodiscard]] static bool json_object_eq_impl(const JsonObject* const json_object1,
                                              const JsonObject* const json_object2) {

	const size_t size1 = json_object_get_count(json_object1);
	const size_t size2 = json_object_get_count(json_object2);

	if(size1 != size2) {
		return false;
	}

	// as the iteration is not stable, we need to iterate over the one, and assert that the other
	// one has also the same entry!
	JsonObjectIter* iter1 = json_object_get_iterator(json_object1);
	CAutoFreePtr<JsonObjectIter> defer = {iter1, json_object_free_iterator};

	if(iter1 == nullptr) {
		return false;
	}

	while(true) {

		const JsonObjectEntry* entry1 = json_object_iterator_next(iter1);

		if(entry1 == nullptr) {
			break;
		}

		const JsonObjectEntry* entry2 = json_object_get_entry_by_other_entry(json_object2, entry1);

		// the same key was not found
		if(entry2 == nullptr) {
			return false;
		}

		if(!json_object_entry_value_eq(entry1, entry2)) {
			return false;
		}
	}

	return true;
}

[[nodiscard]] bool JsonObjectCpp::operator==(const JsonObjectCpp& json_object2) const {
	return json_object_eq_impl(this->m_value, json_object2.m_value);
}

[[nodiscard]] bool JsonObjectCpp::operator==(const JsonObject* const json_object2) const {
	return json_object_eq_impl(this->m_value, json_object2);
}

[[nodiscard]] static bool json_value_eq_impl(const JsonValue* const json_value1,
                                             const JsonValue* const json_value2) {
	const auto tag1 = get_current_tag_type_for_json_value(*json_value1);
	const auto tag2 = get_current_tag_type_for_json_value(*json_value2);

	if(tag1 != tag2) {
		return false;
	}

	SWITCH_JSON_VALUE(*json_value1) {
		CASE_JSON_VALUE_IS_NULL() {

			IF_JSON_VALUE_IS_NULL(*json_value2) {
				return true;
			}

			return false;
		}
		VARIANT_CASE_END();
		CASE_JSON_VALUE_IS_BOOLEAN_CONST(*json_value1, boolean_1) {

			IF_JSON_VALUE_IS_BOOLEAN_CONST(*json_value2, boolean_2) {

				return boolean_1 == boolean_2;
			}

			return false;
		}
		VARIANT_CASE_END();
		CASE_JSON_VALUE_IS_NUMBER_CONST(*json_value1, number_1) {

			IF_JSON_VALUE_IS_NUMBER_CONST(*json_value2, number_2) {

				return number_1 == number_2;
			}

			return false;
		}
		VARIANT_CASE_END();
		CASE_JSON_VALUE_IS_STRING_CONST(*json_value1, string_1) {

			IF_JSON_VALUE_IS_STRING_CONST(*json_value2, string_2) {

				return JsonStringCpp{string_1} == string_2;
			}

			return false;
		}
		VARIANT_CASE_END();
		CASE_JSON_VALUE_IS_ARRAY_CONST(*json_value1, array_1) {

			IF_JSON_VALUE_IS_ARRAY_CONST(*json_value2, array_2) {

				return JsonArrayCpp{array_1.arr} == array_2.arr;
			}

			return false;
		}
		VARIANT_CASE_END();
		CASE_JSON_VALUE_IS_OBJECT_CONST(*json_value1, object_1) {

			IF_JSON_VALUE_IS_OBJECT_CONST(*json_value2, object_2) {

				return JsonObjectCpp{object_1.obj} == object_2.obj;
			}

			return false;
		}
		VARIANT_CASE_END();
		default: {
			return false;
		}
	}
}

JsonValueCpp::JsonValueCpp(const JsonValue* value) : m_value{value} {}

[[nodiscard]] bool JsonValueCpp::operator==(const JsonValueCpp& json_value2) const {
	return json_value_eq_impl(this->m_value, json_value2.m_value);
}

[[nodiscard]] bool JsonValueCpp::operator==(const JsonValue* json_value2) const {
	return json_value_eq_impl(this->m_value, json_value2);
}

[[nodiscard]] bool operator==(const JsonValue& json_value1, const JsonValue& json_value2) {
	return json_value_eq_impl(&json_value1, &json_value2);
}

[[nodiscard]] JsonValue json::null() {
	return new_json_value_null();
}

[[nodiscard]] JsonValue json::boolean(const bool& value) {
	return new_json_value_boolean(JsonBoolean{.value = value});
}

[[nodiscard]] JsonValue json::number(const double& value) {
	return new_json_value_number(JsonNumber{.value = value});
}

[[nodiscard]] JsonValue json::number(const int64_t& value) {
	return number(static_cast<double>(value));
}

[[nodiscard]] JsonValue json::string(const std::string& value) {
	JsonString* const string = json_get_string_from_tstr_view(helpers::tstr_view_from_str(value));

	if(string == nullptr) {
		throw std::runtime_error("JSON string initialization failed");
	}

	return new_json_value_string_rc(string);
}

[[nodiscard]] JsonValue json::array(std::initializer_list<JsonValue>&& values) {
	JsonArray* const array = json_array_get_empty();

	if(array == nullptr) {
		throw std::runtime_error("JSON array initialization failed");
	}

	for(auto&& value : values) {
		const auto add_result = json_array_add_entry(array, value);
		if(!tstr_static_is_null(add_result)) {
			throw std::runtime_error(std::string{"JSON array initialization failed:"} +
			                         string_from_tstr_static(add_result));
		}
	}

	return new_json_value_array_rc(array);
}

template <typename A>
[[nodiscard]] static JsonValue object_impl(std::move_iterator<A> begin, std::move_iterator<A> end) {
	JsonObject* const object = json_object_get_empty();

	if(object == nullptr) {
		throw std::runtime_error("JSON object initialization failed");
	}

	for(; begin != end; ++begin) {

		auto value = std::move(*begin);

		JsonString* key_moved =
		    json_get_string_from_tstr_view(helpers::tstr_view_from_str(value.first));
		if(key_moved == nullptr) {
			throw std::runtime_error(
			    "JSON object initialization failed: key initialization failed");
		}

		const JsonValue final_value = value.second;
		const auto add_result = json_object_add_entry_moved(
		    object, TJSON_MOVE_EXTENDED(JsonString*, JsonStringPtr, key_moved), final_value);
		if(!tstr_static_is_null(add_result)) {
			throw std::runtime_error(std::string{"JSON object entry addition failed for key: "} +
			                         string_from_tstr_static(add_result));
		}
	}

	return new_json_value_object_rc(object);
}

[[nodiscard]] JsonValue
json::object(std::initializer_list<std::pair<std::string, JsonValue>>&& values) {
	return object_impl(std::make_move_iterator(values.begin()),
	                   std::make_move_iterator(values.end()));
}

[[nodiscard]] JsonValue json::object(std::vector<std::pair<std::string, JsonValue>>&& values) {
	return object_impl(std::make_move_iterator(values.begin()),
	                   std::make_move_iterator(values.end()));
}

JsonErrorCpp::JsonErrorCpp(std::string&& message, JsonSourceLocation loc)
    : m_message{std::move(message)}, m_loc{loc} {}

JsonErrorCpp::JsonErrorCpp(const JsonError& value)
    : JsonErrorCpp{string_from_tstr_static(value.message), value.loc} {}

JsonErrorCpp JsonErrorCpp::with_no_loc(std::string&& value) {
	return {std::move(value), json_source_location_get_null()};
}

JsonErrorCpp JsonErrorCpp::with_string_loc(std::string&& value, tstr_view data,
                                           JsonSourcePosition pos) {
	const JsonSourceLocation loc = {
	    .source = new_json_source_string(JsonStringSource{.data = data}), .pos = pos};
	return {std::move(value), loc};
}

JsonErrorCpp JsonErrorCpp::with_file_loc(std::string&& value, const tstr* const file_path,
                                         JsonSourcePosition pos) {
	const JsonSourceLocation loc = {
	    .source = new_json_source_file(JsonFileSource{.file_path = file_path}), .pos = pos};
	return {std::move(value), loc};
}

[[nodiscard]] static bool operator==(const JsonSourcePosition& source_pos1,
                                     const JsonSourcePosition& source_pos2) {
	if(source_pos1.col != source_pos2.col) {
		return false;
	}

	return source_pos1.line == source_pos2.line;
}

[[nodiscard]] static bool operator==(const tstr_view& str_view1, const tstr_view& str_view2) {

	if(str_view1.data != str_view2.data) {
		return false;
	}

	return str_view1.len == str_view2.len;
}

[[nodiscard]] [[maybe_unused]] static bool operator==(const JsonStringSource& string_source1,
                                                      const JsonStringSource& string_source2) {
	return string_source1.data == string_source2.data;
}

[[nodiscard]] [[maybe_unused]] static bool operator==(const JsonFileSource& file_source1,
                                                      const JsonFileSource& file_source2) {
	return *file_source1.file_path == *file_source2.file_path;
}

[[nodiscard]] static bool operator==(const JsonSourceLocation& source_loc1,
                                     const JsonSourceLocation& source_loc2) {

	if(source_loc1.pos != source_loc2.pos) {
		return false;
	}

	if(get_current_tag_type_for_json_source(source_loc1.source) !=
	   get_current_tag_type_for_json_source(source_loc2.source)) {
		return false;
	}

	SWITCH_JSON_SOURCE(source_loc1.source) {
		CASE_JSON_SOURCE_IS_STRING_CONST(source_loc1.source, string_1) {

			IF_JSON_SOURCE_IS_STRING_CONST(source_loc2.source, string_2) {
				return true;
				// NOTE: not checking for the exact same value, just the type has to be the same
				UNUSED(string_1);
				UNUSED(string_2);
				// return string_1 == string_2;
			}
			return false;
		}
		VARIANT_CASE_END();
		CASE_JSON_SOURCE_IS_FILE_CONST(source_loc1.source, file_1) {
			IF_JSON_SOURCE_IS_FILE_CONST(source_loc2.source, file_2) {
				return true;
				// NOTE: not checking for the exact same value, just the type has to be the same
				UNUSED(file_1);
				UNUSED(file_2);
				// return file_1 == file_2;
			}
			return false;
		}
		VARIANT_CASE_END();
		default: {
			return false;
		}
	}
}

[[nodiscard]] bool JsonErrorCpp::operator==(const JsonErrorCpp& json_error2) const {
	if(this->m_loc != json_error2.m_loc) {
		return false;
	}

	return this->m_message == json_error2.m_message;
}

[[nodiscard]] bool JsonErrorCpp::operator==(const JsonError& json_error2) const {
	if(this->m_loc != json_error2.loc) {
		return false;
	}

	return this->m_message == string_from_tstr_static(json_error2.message);
}

std::ostream& operator<<(std::ostream& os, const JsonErrorCpp& json_error) {
	os << json_error.m_message;
	if(!json_source_location_is_null(json_error.m_loc)) {
		tstr src_loc = json_format_source_location(json_error.m_loc);
		os << ": " << src_loc;
		tstr_free(&src_loc);
	}

	return os;
}

std::ostream& operator<<(std::ostream& os, const JsonError& json_error) {
	tstr error = json_format_error(json_error);
	os << error;
	tstr_free(&error);
	return os;
}

[[nodiscard]] bool operator==(const JsonParseResult& result, JsonParseResultType result_type) {
	return get_current_tag_type_for_json_parse_result(result) == result_type;
}

std::ostream& operator<<(std::ostream& os, const JsonParseResult& parse_result) {

	SWITCH_JSON_PARSE_RESULT(parse_result) {
		CASE_JSON_PARSE_RESULT_IS_ERROR_CONST(parse_result) {
			os << "JsonParseResult::Error -> ";

			os << error;

			return os;
		}
		VARIANT_CASE_END();
		CASE_JSON_PARSE_RESULT_IS_OK_CONST(parse_result) {
			os << "JsonParseResult::Ok -> ";

			os << ok;

			return os;
		}
		VARIANT_CASE_END();
		default: {
			return os;
		}
	}
}

std::ostream& operator<<(std::ostream& os, JsonParseResultType result_type) {

	switch(result_type) {
		case JsonParseResultTypeError: {
			os << "JsonParseResult::Error";

			return os;
		}
		case JsonParseResultTypeOk: {
			os << "JsonParseResult::Ok";

			return os;
		}
		default: {
			return os;
		}
	}
}

[[nodiscard]] bool operator==(const TjsonHelpersUtf8DataResult& result,
                              TjsonHelpersUtf8DataResultType result_type) {
	return get_current_tag_type_for_tjson_helpers_utf8_data_result(result) == result_type;
}

std::ostream& operator<<(std::ostream& os, const TjsonHelpersUtf8DataResult& utf8_data_result) {
	SWITCH_TJSON_HELPERS_UTF8_DATA_RESULT(utf8_data_result) {
		CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_ERROR_CONST(utf8_data_result) {
			os << "Utf8DataResult::Error -> ";

			os << error;

			return os;
		}
		VARIANT_CASE_END();
		CASE_TJSON_HELPERS_UTF8_DATA_RESULT_IS_OK_CONST(utf8_data_result) {
			os << "Utf8DataResult::Ok -> ";

			// TODO
			UNUSED(ok);
			os << "<TODO>";

			return os;
		}
		VARIANT_CASE_END();
		default: {
			return os;
		}
	}
}

std::ostream& operator<<(std::ostream& os, TjsonHelpersUtf8DataResultType result_type) {

	switch(result_type) {
		case TjsonHelpersUtf8DataResultTypeError: {
			os << "Utf8DataResult::Error";

			return os;
		}
		case TjsonHelpersUtf8DataResultTypeOk: {
			os << "Utf8DataResult::Ok";

			return os;
		}
		default: {
			return os;
		}
	}
}
