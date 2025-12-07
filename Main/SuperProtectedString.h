#pragma once
#ifndef SUPER_PROTECTED_STRING_H
#define SUPER_PROTECTED_STRING_H
#include <string>

class SuperProtectedString {
public:
    enum StringType {
        URL_MAIN,
        URL_BACKUP,
        LICENSE_KEY,
        URL_ADS,
        URL_BANNER
    };

    SuperProtectedString(StringType type);
    std::string decrypt() const;

private:
    StringType currentType;
    static const char encryptionKeys[5][36];
    static const char encryptedStrings[5][36];
    static const size_t stringLengths[5];
};

#endif // SUPER_PROTECTED_STRING_H