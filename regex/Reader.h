#ifndef _reader_h_
#define _reader_h_

#include <vector>
#include <string>

#include "Exception.h"

constexpr char FILE_OPTION = 'f';
constexpr char ARGUMENT_OPTION = 'a';

enum class Mode
{
    ARGUMENT,
    FILE
};

class Reader
{
private:
    static Mode process_option(char option);
    static void process_file(const std::string &filename, std::vector<std::string> &expressions);

public:
    static void process_arguments(const std::vector<std::string> &arguments, std::vector<std::string> &expressions);
};

#endif