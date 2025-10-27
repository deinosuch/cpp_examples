#include "Reader.h"

#include <fstream>

Mode Reader::process_option(char option)
{
    switch (option)
    {
    case (FILE_OPTION):
        return Mode::FILE;
    case (ARGUMENT_OPTION):
        return Mode::ARGUMENT;
    default:
        throw ArgumentException("Invalid option");
    }
}

void Reader::process_file(const std::string &filename, std::vector<std::string> &expressions)
{
    std::ifstream ifs;
    ifs.open(filename);
    if (!ifs)
    {
        throw FileException("Unable to open input file");
    }

    std::string line;
    while (std::getline(ifs, line))
    {
        if (line.empty())
        {
            continue;
        }

        expressions.push_back(line);
    }

    ifs.close();
}

void Reader::process_arguments(const std::vector<std::string> &arguments, std::vector<std::string> &expressions)
{
    Mode mode = Mode::ARGUMENT;
    for (auto it = arguments.begin(); it != arguments.end(); ++it)
    {
        const std::string &item = *it;

        if (item[0] == '-')
        {
            mode = process_option(item[1]);
            continue;
        }

        switch (mode)
        {
        case (Mode::ARGUMENT):
            expressions.push_back(item);
            break;
        case (Mode::FILE):
            process_file(item, expressions);
            break;
        }
    }
}