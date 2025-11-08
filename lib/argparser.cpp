#include "argparser.h"

#include <cstring>
#include <iostream>
#include <cstddef>

namespace nargparse {

namespace np = nargparse;

#define ADD_NAMED_ARG(v_tp, types_v_tp, checker_ptr, checker_ret_tp)     \
    void AddArgument(np::ArgumentParser& parser, const char* short_flag, \
                     const char* long_flag, v_tp, const char* name,      \
                     np::ArgsOptions type, checker_ptr,                  \
                     const char* description) {                          \
        if (np::Types::types_v_tp != np::Types::checker_ret_tp) {        \
            std::cerr << "Тип аргумента и тип предиката не совпадают.";  \
            exit(1);                                                     \
        }                                                                \
        np::NamedArg new_arg;                                            \
        if (short_flag != nullptr)                                       \
            np::CopyToHeap(new_arg.short_flag, short_flag);              \
        if (long_flag != nullptr)                                        \
            np::CopyToHeap(new_arg.long_flag, long_flag);                \
        if (short_flag != nullptr || long_flag != nullptr) {             \
            new_arg.value_type = np::Types::types_v_tp;                  \
            new_arg.value =                                              \
                const_cast<void*>(static_cast<const void*>(value));      \
            np::CopyToHeap(new_arg.name, name);                          \
            new_arg.type = type;                                         \
            new_arg.checker = reinterpret_cast<void*>(checker);          \
            new_arg.checker_return_type = np::Types::checker_ret_tp;     \
            if (description != nullptr)                                  \
                np::CopyToHeap(new_arg.description, description);        \
        }                                                                \
        PushBack(parser.named_args, parser.named_args_arr_len,           \
                 parser.named_args_num, new_arg);                        \
    }

#define ADD_POS_ARG(v_tp, types_v_tp, checker_ptr, checker_ret_tp)          \
    void AddArgument(np::ArgumentParser& parser, v_tp, const char* name,    \
                     np::ArgsOptions type, checker_ptr,                     \
                     const char* description) {                             \
        if (np::Types::types_v_tp != np::Types::checker_ret_tp) {           \
            std::cerr << "Тип аргумента и тип предиката не совпадают.";     \
            exit(1);                                                        \
        }                                                                   \
        np::PosArg new_arg;                                                 \
        new_arg.value_type = np::Types::types_v_tp;                         \
        new_arg.value = const_cast<void*>(static_cast<const void*>(value)); \
        np::CopyToHeap(new_arg.name, name);                                 \
        new_arg.type = type;                                                \
        new_arg.checker = reinterpret_cast<void*>(checker);                 \
        new_arg.checker_return_type = np::Types::checker_ret_tp;            \
        if (description != nullptr)                                         \
            np::CopyToHeap(new_arg.description, description);               \
        PushBack(parser.pos_args, parser.pos_args_arr_len,                  \
                 parser.pos_args_num, new_arg);                             \
    }

void CopyToHeap(char*& ptr, const char* str) {
    std::size_t str_ln = strlen(str);
    ptr = new char[str_ln + 1]{'\0'};
    memcpy(ptr, str, str_ln);
}

void PushBack(char**& arr, size_t& arr_ln, size_t& el_num, const char* new_el) {
    if (arr_ln == 0) {
        arr = new char*[1];
        arr_ln = 1;
    }
    if (arr_ln == el_num) {
        char** new_arr = new char*[arr_ln * 2];
        for (int i = 0; i < el_num; i++) {
            CopyToHeap(new_arr[i], arr[i]);
            delete[] arr[i];
        }
        arr_ln *= 2;
        delete[] arr;
        arr = new_arr;
    }
    CopyToHeap(arr[el_num], new_el);
    el_num += 1;   
}

void PushBack(Flag*& arr, std::size_t& arr_ln, std::size_t& el_num, Flag new_el) {
    if (arr_ln == 0) {
        arr = new Flag[1];
        arr_ln = 1;
    }
    if (arr_ln == el_num) {
        Flag* new_arr = new Flag[arr_ln * 2];
        for (int i = 0; i < el_num; i++) {
            new_arr[i] = arr[i];
        }
        arr_ln *= 2;
        delete[] arr;
        arr = new_arr;
    }
    arr[el_num] = new_el;
    el_num += 1;
}

void PushBack(NamedArg*& arr, std::size_t& arr_ln, std::size_t& el_num, NamedArg new_el) {
    if (arr_ln == 0) {
        arr = new NamedArg[1];
        arr_ln = 1;
    }
    if (arr_ln == el_num) {
        NamedArg* new_arr = new NamedArg[arr_ln * 2];
        for (int i = 0; i < el_num; i++) {
            new_arr[i] = arr[i];
        }
        arr_ln *= 2;
        delete[] arr;
        arr = new_arr;
    }
    arr[el_num] = new_el;
    el_num += 1;
}

void PushBack(PosArg*& arr, std::size_t& arr_ln, std::size_t& el_num, PosArg new_el) {
    if (arr_ln == 0) {
        arr = new PosArg[1];
        arr_ln = 1;
    }
    if (arr_ln == el_num) {
        PosArg* new_arr = new PosArg[arr_ln * 2];
        for (int i = 0; i < el_num; i++) {
            new_arr[i] = arr[i];
        }
        arr_ln *= 2;
        delete[] arr;
        arr = new_arr;
    }
    arr[el_num] = new_el;
    el_num += 1;
}

ADD_NAMED_ARG(int* value, kInt, bool (*checker)(const int&), kInt)
ADD_NAMED_ARG(float* value, kFloat, bool (*checker)(const float&), kFloat)
ADD_NAMED_ARG(char (*value)[kMaxArgLen], kChr,
              bool (*checker)(const char* const&), kChr)

ADD_POS_ARG(int* value, kInt, bool (*checker)(const int&), kInt)
ADD_POS_ARG(float* value, kFloat, bool (*checker)(const float&), kFloat)
ADD_POS_ARG(char (*value)[kMaxArgLen], kChr,
            bool (*checker)(const char* const&), kChr)

void AddFlag(np::ArgumentParser& parser, const char* short_flag,
             const char* long_flag, bool* flag_ptr, const char* name,
             bool flag_default) {
    np::Flag new_flag;
    *flag_ptr = flag_default;

    if (short_flag != nullptr) np::CopyToHeap(new_flag.short_flag, short_flag);
    if (long_flag != nullptr) np::CopyToHeap(new_flag.long_flag, long_flag);
    np::CopyToHeap(new_flag.name, name);
    new_flag.flag_ptr = flag_ptr;
    PushBack(parser.flags, parser.flags_arr_len, parser.flags_num, new_flag);
}

np::ArgumentParser CreateParser(const char* help, const std::size_t MaxArgLen) {
    ArgumentParser parser;
    CopyToHeap(parser.name, help);
    parser.MaxArgLen = kMaxArgLen;
    return parser;
}

void FreeNamedArg(np::NamedArg named_arg) {
    if (named_arg.short_flag != nullptr) delete[] named_arg.short_flag;
    if (named_arg.long_flag != nullptr) delete[] named_arg.long_flag;
    if (named_arg.name != nullptr) delete[] named_arg.name;
    if (named_arg.description != nullptr) delete[] named_arg.description;
    for (std::size_t j = 0; j < named_arg.repeated_num; j++) {
        delete[] named_arg.repeated[j];
    }
    if (named_arg.repeated != nullptr) delete[] named_arg.repeated;
}

void FreePosArg(np::PosArg pos_arg) {
    if (pos_arg.name != nullptr) delete[] pos_arg.name;
    if (pos_arg.description != nullptr) delete[] pos_arg.description;
    for (std::size_t j = 0; j < pos_arg.repeated_num; j++) {
        delete[] pos_arg.repeated[j];
    }
    if (pos_arg.repeated != nullptr) delete[] pos_arg.repeated;
} 

void FreeFlag(np::Flag flag) {
    if (flag.short_flag != nullptr) delete[] flag.short_flag;
    if (flag.long_flag!= nullptr) delete[] flag.long_flag;
    if (flag.name != nullptr) delete[] flag.name;
}

void FreeParser(np::ArgumentParser& parser) {
    
    if (parser.name != nullptr) {delete[] parser.name;}
    if (parser.help != nullptr) {delete[] parser.help;}

    for (std::size_t i = 0; i < parser.flags_num; i++) {
        FreeFlag(parser.flags[i]);
    }

    for (std::size_t i = 0; i < parser.named_args_num; i++) {
        FreeNamedArg(parser.named_args[i]);
    }

    for (std::size_t i = 0; i < parser.pos_args_num; i++) {
        FreePosArg(parser.pos_args[i]);
    }

    if (parser.flags != nullptr) delete[] parser.flags;
    if (parser.named_args != nullptr) delete[] parser.named_args;
    if (parser.pos_args != nullptr) delete[] parser.pos_args;

    parser.flags = nullptr;
    parser.named_args = nullptr;
    parser.pos_args = nullptr;

    parser.last_parsing_status = 0;
    parser.MaxArgLen = 0;
    parser.name = nullptr;
    parser.help = nullptr;
    parser.flags_num = 0;
    parser.named_args_num = 0;
    parser.pos_args_num = 0;
    parser.flags_arr_len = 0;
    parser.named_args_arr_len = 0;
    parser.pos_args_arr_len = 0;
}

void AddHelp(ArgumentParser& parser, const char* help) {
    CopyToHeap(parser.help, help);
}

void PrintHelp(np::ArgumentParser& parser) {
    if (parser.help == nullptr) {
        std::cout << "Текст помощи не был задан." << '\n';
    } else {
        std::cout << parser.help << '\n';
    }
}

bool CheckArgumentValue(const char* arg, void* checker,
                        np::Types checker_return_type) {
    char* end = nullptr;
    switch (checker_return_type) {
        case np::Types::kChr: {
            bool (*func)(const char* const&) =
                reinterpret_cast<bool (*)(const char* const&)>(checker);
            return func(arg);
        }
        case np::Types::kInt: {
            long value = strtol(arg, &end, 10);
            if (end == arg || *end != '\0') {
                return false;
            }
            bool (*func)(const int&) =
                reinterpret_cast<bool (*)(const int&)>(checker);
            return func(static_cast<int>(value));
        }
        case np::Types::kFloat: {
            float value = strtof(arg, &end);
            if (end == arg || *end != '\0') {
                return false;
            }
            bool (*func)(const float&) =
                reinterpret_cast<bool (*)(const float&)>(checker);
            return func(value);
        }
        case np::Types::kConstChr: {
            std::cerr << "kConstChr недопустимо." << '\n';
            return 0;
        }
        case np::Types::kUndefinedType: {
            return 0;
        }
    }
}

bool WriteToVoidPointer(void* ptr, const char* value, np::Types value_type) {
    char* end = nullptr;
    switch (value_type) {
        case np::Types::kChr: {
            memcpy(ptr, value, strlen(value));
            return 1;
        }
        case np::Types::kInt: {
            int int_value = static_cast<int>(strtol(value, &end, 10));
            if (*end != '\0' || end == value) {
                return 0;  // строку нельзя преобразовать в число
            }
            memcpy(ptr, &int_value, sizeof(int_value));
            return 1;
        }
        case np::Types::kFloat: {
            float float_value = strtof(value, &end);
            if (*end != '\0' || end == value) {
                return 0;  // строку нельзя преобразовать в число
            }
            memcpy(ptr, &float_value, sizeof(float_value));
            return 1;
        }
        case np::Types::kConstChr: {
            memcpy(ptr, &value, sizeof(value));
            return 1;
        }
        case np::Types::kUndefinedType:
            return 0;
    }
    return 0;
}

bool CheckArgument(np::ArgsOptions type, std::size_t repeated_num) {
    switch (type) {
        case np::ArgsOptions::kNargsOptional:
            return repeated_num == 0 || repeated_num == 1;
        case np::ArgsOptions::kNargsRequired:
            return repeated_num == 1;
        case np::ArgsOptions::kNargsZeroOrMore:
            return 1;
        case np::ArgsOptions::kNargsOneOrMore:
            return repeated_num >= 1;
    }
}

bool AddValue(void* value_ptr, const char* value, np::Types value_type,
              void* checker, np::Types checher_return_type,
              char**& repeated_arr, std::size_t& repeated_arr_len,
              std::size_t& repeated_num) {
    if (checker != nullptr &&
        !CheckArgumentValue(value, checker, checher_return_type)) {
        return 0;  // не удовлетворяет чекеру
    }
    if (repeated_num == 0) {
        if (!WriteToVoidPointer(value_ptr, value, value_type)) {
            return 0;
        }
    }
    PushBack(repeated_arr, repeated_arr_len, repeated_num, value);
    return 1;
}

bool ProcessNamedArgWithEqSign(ArgumentParser& parser, const char* arg) {
    std::size_t arg_len = strlen(arg);
    if (arg_len < 3) {
        return 0;
    }
    if (arg_len < 4 && arg[1] == '-') {
        return 0;
    }

    std::size_t flag_ind = arg[1] == '-' ? 2 : 1;
    std::size_t eq_sign_ind = strchr(arg, '=') - arg;

    if (arg_len - eq_sign_ind - 1 >= kMaxArgLen) {
        return 0;
    }

    char* flag = new char[eq_sign_ind + 1]{'\0'};
    char* value = new char[arg_len - eq_sign_ind]{'\0'};

    strncpy(flag, arg, eq_sign_ind);
    strncpy(value, arg + eq_sign_ind + 1, arg_len - eq_sign_ind - 1);

    bool named_arg_found = 0;
    for (int j = 0; j < parser.named_args_num; j++) {
        if ((parser.named_args[j].short_flag != nullptr &&
             strcmp(parser.named_args[j].short_flag, flag) == 0) ||
            (parser.named_args[j].long_flag != nullptr &&
             strcmp(parser.named_args[j].long_flag, flag) == 0)) {
            if (strlen(value) >= kMaxArgLen) {
                delete[] flag;
                delete[] value;
                return 0;
            }
            bool success = AddValue(parser.named_args[j].value, value,
                                    parser.named_args[j].value_type,
                                    parser.named_args[j].checker,
                                    parser.named_args[j].checker_return_type,
                                    parser.named_args[j].repeated,
                                    parser.named_args[j].repeated_arr_len,
                                    parser.named_args[j].repeated_num);
            if (!success) {
                delete[] flag;
                delete[] value;
                return 0;
            }
            named_arg_found = 1;
            break;
        }
    }

    delete[] flag;
    delete[] value;
    return named_arg_found;
}

bool Parse(ArgumentParser& parser, int argc, const char** argv) {
    std::size_t pos_args_counter = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp("--help", argv[i]) == 0) {
            PrintHelp(parser);
            continue;
        }

        if (argv[i][0] == '-' && strchr(argv[i], '=') != nullptr) {
            if (!ProcessNamedArgWithEqSign(parser, argv[i])) {
                return 0;
            }
            continue;
        }

        bool flag_or_named_arg_found = 0;
        for (int j = 0; j < parser.flags_num; j++) {
            if ((parser.flags[j].short_flag != nullptr &&
                 strcmp(parser.flags[j].short_flag, argv[i]) == 0) ||
                (parser.flags[j].long_flag != nullptr &&
                 strcmp(parser.flags[j].long_flag, argv[i]) == 0)) {
                *(parser.flags[j].flag_ptr) = true;
                flag_or_named_arg_found = 1;
                break;
            }
        }

        if (flag_or_named_arg_found) {
            continue;
        }

        for (int j = 0; j < parser.named_args_num; j++) {
            if ((parser.named_args[j].short_flag != nullptr &&
                 strcmp(parser.named_args[j].short_flag, argv[i]) == 0) ||
                (parser.named_args[j].long_flag != nullptr &&
                 strcmp(parser.named_args[j].long_flag, argv[i]) == 0)) {
                const char* arg_value = "";
                if (i < argc - 1) {
                    arg_value = argv[i + 1];
                }
                if (strlen(arg_value) >= kMaxArgLen) {
                    return 0;
                }
                bool success =
                    AddValue(parser.named_args[j].value, arg_value,
                             parser.named_args[j].value_type,
                             parser.named_args[j].checker,
                             parser.named_args[j].checker_return_type,
                             parser.named_args[j].repeated,
                             parser.named_args[j].repeated_arr_len,
                             parser.named_args[j].repeated_num);

                if (!success) {
                    return 0;
                }
                i += 1;
                flag_or_named_arg_found = 1;
                break;
            }
        }

        if (flag_or_named_arg_found) {
            continue;
        }

        if (parser.pos_args_num == 0) {
            return 0;
        }
        std::size_t arg_ind = pos_args_counter;
        if (pos_args_counter >= parser.pos_args_num) {
            arg_ind = parser.pos_args_num - 1;
        }

        if (strlen(argv[i]) >= kMaxArgLen) {
            return 0;
        }
        bool success = AddValue(parser.pos_args[arg_ind].value, argv[i],
                                parser.pos_args[arg_ind].value_type,
                                parser.pos_args[arg_ind].checker,
                                parser.pos_args[arg_ind].checker_return_type,
                                parser.pos_args[arg_ind].repeated,
                                parser.pos_args[arg_ind].repeated_arr_len,
                                parser.pos_args[arg_ind].repeated_num);
        if (!success) {
            return 0;
        }
        pos_args_counter += 1;
    }

    for (std::size_t i = 0; i < parser.named_args_num; i++) {
        if (!CheckArgument(parser.named_args[i].type,
                           parser.named_args[i].repeated_num)) {
            return 0;
        }
    }

    for (std::size_t i = 0; i < parser.pos_args_num; i++) {
        if (!CheckArgument(parser.pos_args[i].type,
                           parser.pos_args[i].repeated_num)) {
            return 0;
        }
    }

    return 1;
}

int GetRepeatedCount(ArgumentParser& parser, const char* name) {
    for (std::size_t i = 0; i < parser.named_args_num; i++) {
        if (strcmp(parser.named_args[i].name, name) == 0) {
            return parser.named_args[i].repeated_num;
        }
    }
    for (std::size_t i = 0; i < parser.pos_args_num; i++) {
        if (strcmp(parser.pos_args[i].name, name) == 0) {
            return parser.pos_args[i].repeated_num;
        }
    }
    return 0;
}

bool GetRepeated(ArgumentParser& parser, const char* name, int num,
                 void* value) {
    for (std::size_t i = 0; i < parser.named_args_num; i++) {
        if (strcmp(parser.named_args[i].name, name) == 0) {
            if (parser.named_args[i].repeated_num <= num) {
                return 0;
            }
            np::Types value_type = parser.named_args[i].value_type;
            if (value_type == np::Types::kChr)
                value_type = np::Types::kConstChr;
            return WriteToVoidPointer(value, parser.named_args[i].repeated[num],
                                      value_type);
        }
    }
    for (std::size_t i = 0; i < parser.pos_args_num; i++) {
        if (strcmp(parser.pos_args[i].name, name) == 0) {
            if (parser.pos_args[i].repeated_num <= num) {
                return 0;
            }
            np::Types value_type = parser.pos_args[i].value_type;
            if (value_type == np::Types::kChr)
                value_type = np::Types::kConstChr;
            return WriteToVoidPointer(value, parser.pos_args[i].repeated[num],
                                      value_type);
        }
    }
    return 0;
}

} 