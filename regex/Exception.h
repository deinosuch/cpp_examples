#ifndef _exception_h_
#define _exception_h_

#include <string>

class Exception
{
private:
    std::string message_;

public:
    Exception(const std::string &message);
    Exception(std::string &&message);
    const std::string &what() const;
};

inline const std::string &Exception::what() const
{
    return message_;
}

inline Exception::Exception(const std::string &message) : message_(message) {}

inline Exception::Exception(std::string &&message) : message_(message) {}

class ArgumentException : public Exception
{
public:
    using Exception::Exception;
};

class FileException : public Exception
{
public:
    using Exception::Exception;
};

class ParsingException : public Exception
{
public:
    using Exception::Exception;
};

class MemoryException : public Exception
{
public:
    using Exception::Exception;
};

#endif