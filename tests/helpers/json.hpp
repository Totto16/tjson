

#pragma once

#include <tjson.h>

#include <_impl/utf8.h>
#include <_impl/utils.h>

#include <ostream>
#include <ranges>
#include <vector>

[[nodiscard]] bool operator==(const JsonBoolean& json_boolean1, const JsonBoolean& json_boolean2);

[[nodiscard]] bool operator==(const JsonNumber& json_number1, const JsonNumber& json_number2);

struct JsonStringCpp {
  private:
	JsonString* m_value;

  public:
	explicit JsonStringCpp(JsonString* value);

	[[nodiscard]] bool operator==(const JsonStringCpp& json_string2) const;

	[[nodiscard]] bool operator==(const JsonString* json_string2) const;
};

struct JsonArrayCpp {
  private:
	JsonArray* m_value;

  public:
	explicit JsonArrayCpp(JsonArray* value);

	[[nodiscard]] bool operator==(const JsonArrayCpp& json_array2) const;

	[[nodiscard]] bool operator==(const JsonArray* json_array2) const;

	[[nodiscard]] JsonValue& operator[](size_t index);

	[[nodiscard]] const JsonValue& operator[](size_t index) const;

	[[nodiscard]] size_t size() const;

	[[nodiscard]] JsonValue* begin();
	[[nodiscard]] JsonValue* end();

	[[nodiscard]] const JsonValue* begin() const;

	[[nodiscard]] const JsonValue* end() const;
};

static_assert(std::ranges::range<JsonArrayCpp>);

struct JsonObjectEntryCpp {
	int todo;
};

// TODO
// static_assert(std::iterator_traits<JsonObjectEntryCpp>);

struct JsonObjectCpp {
  private:
	const JsonObject* m_value;

  public:
	explicit JsonObjectCpp(const JsonObject* value);

	[[nodiscard]] bool operator==(const JsonObjectCpp& json_object2) const;

	[[nodiscard]] bool operator==(const JsonObject* json_object2) const;

	[[nodiscard]] const JsonObjectEntryCpp* begin() const;

	[[nodiscard]] const JsonObjectEntryCpp* end() const;
};

static_assert(std::ranges::range<JsonObjectCpp>);

struct JsonValueCpp {
  private:
	const JsonValue* m_value;

  public:
	explicit JsonValueCpp(const JsonValue* value);

	[[nodiscard]] bool operator==(const JsonValueCpp& json_value2) const;

	[[nodiscard]] bool operator==(const JsonValue* json_value2) const;

	friend std::ostream& operator<<(std::ostream& os, const JsonValueCpp& json_error);
};

[[nodiscard]] bool operator==(const JsonValue& json_value1, const JsonValue& json_value2);

std::ostream& operator<<(std::ostream& os, const JsonValueCpp& json_error);

std::ostream& operator<<(std::ostream& os, const JsonValue& json_value);

struct JsonErrorCpp {
  private:
	std::string m_message;
	JsonSourceLocation m_loc;

	JsonErrorCpp(std::string&& message, JsonSourceLocation loc);

  public:
	explicit JsonErrorCpp(const JsonError& value);

	static JsonErrorCpp with_no_loc(std::string&& value);

	static JsonErrorCpp with_string_loc(std::string&& value, tstr_view data,
	                                    JsonSourcePosition pos);

	static JsonErrorCpp with_file_loc(std::string&& value, const tstr* file_path,
	                                  JsonSourcePosition pos);

	[[nodiscard]] bool operator==(const JsonErrorCpp& json_error2) const;

	[[nodiscard]] bool operator==(const JsonError& json_error2) const;

	friend std::ostream& operator<<(std::ostream& os, const JsonErrorCpp& json_error);
};

std::ostream& operator<<(std::ostream& os, const JsonErrorCpp& json_error);

std::ostream& operator<<(std::ostream& os, const JsonError& json_error);

[[nodiscard]] bool operator==(const JsonParseResult& result, JsonParseResultType result_type);

std::ostream& operator<<(std::ostream& os, const JsonParseResult& parse_result);

std::ostream& operator<<(std::ostream& os, JsonParseResultType result_type);

[[nodiscard]] bool operator==(const TjsonHelpersUtf8DataResult& result,
                              TjsonHelpersUtf8DataResultType result_type);

std::ostream& operator<<(std::ostream& os, const TjsonHelpersUtf8DataResult& utf8_data_result);

std::ostream& operator<<(std::ostream& os, TjsonHelpersUtf8DataResultType result_type);

namespace json {

[[nodiscard]] JsonValue null();

[[nodiscard]] JsonValue boolean(const bool& value);

[[nodiscard]] JsonValue number(const double& value);

[[nodiscard]] JsonValue number(const int64_t& value);

[[nodiscard]] JsonValue string(const std::string& value);

[[nodiscard]] JsonValue array(std::initializer_list<JsonValue>&& values);

[[nodiscard]] JsonValue object(std::initializer_list<std::pair<std::string, JsonValue>>&& values);

[[nodiscard]] JsonValue object(std::vector<std::pair<std::string, JsonValue>>&& values);

}; // namespace json
