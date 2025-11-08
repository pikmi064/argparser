#pragma once

#include <cctype>

#define DECLARE_ADD_NAMED_ARG(v_tp, types_v_tp, checker_ptr, checker_ret_tp) \
    void AddArgument(np::ArgumentParser& parser, const char* short_flag,     \
                     const char* long_flag, v_tp, const char* name,          \
                     np::ArgsOptions type = np::kNargsRequired,              \
                     checker_ptr = nullptr,                                  \
                     const char* description = nullptr);

#define DECLARE_ADD_POS_ARG(v_tp, types_v_tp, checker_ptr, checker_ret_tp) \
    void AddArgument(np::ArgumentParser& parser, v_tp, const char* name,   \
                     np::ArgsOptions type = np::kNargsRequired,            \
                     checker_ptr = nullptr,                                \
                     const char* description = nullptr);

namespace nargparse {

namespace np = nargparse;

const std::size_t kMaxArgLen = 128;

enum class Types { kInt, kFloat, kChr, kConstChr, kUndefinedType };

enum ArgsOptions {
    kNargsOptional,    // 0 or 1
    kNargsRequired,    // 1
    kNargsZeroOrMore,  // 0 or more
    kNargsOneOrMore    // 1 or more
};

struct Flag {
    char* short_flag = nullptr;
    char* long_flag = nullptr;
    char* name = nullptr;
    bool* flag_ptr = nullptr;
};

struct NamedArg {
    np::Types value_type = np::Types::kUndefinedType;
    void* value = nullptr;
    char* short_flag = nullptr;
    char* long_flag = nullptr;
    char* name = nullptr;
    char* description = nullptr;
    np::Types checker_return_type = np::Types::kUndefinedType;
    void* checker = nullptr;
    np::ArgsOptions type = np::kNargsZeroOrMore;

    std::size_t repeated_num = 0;
    std::size_t repeated_arr_len = 0;
    const char** repeated = nullptr;
};

struct PosArg {
    np::Types value_type = np::Types::kUndefinedType;
    void* value = nullptr;
    char* name = nullptr;
    char* description = nullptr;
    np::Types checker_return_type = np::Types::kUndefinedType;
    void* checker = nullptr;
    np::ArgsOptions type = np::kNargsZeroOrMore;

    std::size_t repeated_num = 0;
    std::size_t repeated_arr_len = 0;
    const char** repeated = nullptr;
};

struct ArgumentParser {
    bool last_parsing_status = 1;
    std::size_t MaxArgLen = 0;
    char* name = nullptr;
    char* help = nullptr;
    std::size_t flags_num = 0, named_args_num = 0, pos_args_num = 0;
    std::size_t flags_arr_len = 0, named_args_arr_len = 0, pos_args_arr_len = 0;
    Flag* flags = nullptr;
    NamedArg* named_args = nullptr;
    PosArg* pos_args = nullptr;
};

np::ArgumentParser CreateParser(const char* help = "Default name",
                                const std::size_t MaxArgLen = np::kMaxArgLen);

void FreeParser(np::ArgumentParser& parser);

void AddHelp(ArgumentParser& parser, const char* help = "Default help message");

void PrintHelp(np::ArgumentParser& parser);

bool Parse(ArgumentParser& parser, int argc, const char** argv);

int GetRepeatedCount(ArgumentParser& parser, const char* name);

bool GetRepeated(ArgumentParser& parser, const char* name, int num,
                 void* value);

void AddFlag(np::ArgumentParser& parser, const char* short_flag,
             const char* long_flag, bool* flag_ptr, const char* name,
             bool flag_default = false);

DECLARE_ADD_NAMED_ARG(int* value, kInt, bool (*checker)(const int&), kInt)
DECLARE_ADD_NAMED_ARG(float* value, kFloat, bool (*checker)(const float&),
                      kFloat)
DECLARE_ADD_NAMED_ARG(char (*value)[kMaxArgLen], kChr,
                      bool (*checker)(const char* const&), kChr)

DECLARE_ADD_POS_ARG(int* value, kInt, bool (*checker)(const int&), kInt)
DECLARE_ADD_POS_ARG(float* value, kFloat, bool (*checker)(const float&), kFloat)
DECLARE_ADD_POS_ARG(char (*value)[kMaxArgLen], kChr,
                    bool (*checker)(const char* const&), kChr)

}  