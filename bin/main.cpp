#include <iostream>
#include <lib/argparser.h>
#include <vector>
#include <cstring>

#define EXPECT_FALSE(value) std::cout << (value == 0);
#define EXPECT_TRUE(value) std::cout << (value == 1);
#define EXPECT_EQ(value1, value2) std::cout << (value1 == value2);
#define EXPECT_STREQ(value1, value2) std::cout << (strcmp(value1, value2) == 0);
static const size_t kMaxArgLen = 128;


bool IsEven(const int& value) {
    return value % 2 == 0;
}

bool IsPositive(const int& value) {
    return value > 0;
}

bool IsValidPort(const int& value) {
    return value > 0 && value <= 65535;
}


bool IsPositiveFloat(const float& value) {
    return value > 0.0f;
}

bool IsValidTemperature(const float& value) {
    return value >= -273.15f && value <= 1000.0f;
}

bool IsNormalizedFloat(const float& value) {
    return value >= 0.0f && value <= 1.0f;
}


bool IsNotEmpty(const char* const& value) {
    return std::strlen(value) != 0;
}

bool IsValidEmail(const char* const& value) {
    return (std::strchr(value, '@') != nullptr) && (std::strlen(value) > 3);
}

bool IsAlphaOnly(const char* const& value) {
    if (std::strlen(value) == 0) return false;

    for (const char* c = value; *c != '\0'; ++c) {
        if (!std::isalpha(*c)) return false;
    }
    return true;
}

int main() {
    nargparse::ArgumentParser parser = nargparse::CreateParser("Hello!", nargparse::kMaxArgLen);
    
    bool verbose = false;
    char name[kMaxArgLen] = {};
    int number = 0;

    nargparse::AddFlag(parser, "-v", "--verbose", &verbose, "Verbose");
    nargparse::AddArgument(parser, "-n", "--name", &name, "Name");
    nargparse::AddArgument(parser, &number, "number");

    const char* argv[] = {"program", "-v", "--name", "itmo", "44", "--name=itmo2"};
    EXPECT_FALSE(nargparse::Parse(parser, 6, argv));

    nargparse::FreeParser(parser);
    return 0;
}