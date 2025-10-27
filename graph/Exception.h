#ifndef _exception_h_
#define _exception_h_

#include <string>

class Exception
{
public:
    virtual const char *message() const = 0;
};


class StaticException : public Exception
{
private:
    const char *message_;

public:
    StaticException(const char message[]);
    const char *message() const override;
};

StaticException::StaticException(const char message[]) : message_(message) {}

const char* StaticException::message() const
{
    return message_;
}

class MemoryException : public StaticException
{
public:
    using StaticException::StaticException;
};


class RuntimeException : public Exception
{
private:
    std::string message_;
public:
    RuntimeException(const std::string &message);
    const char *message() const override;
};

RuntimeException::RuntimeException(const std::string &message) : message_(message) {}

const char *RuntimeException::message() const
{
    return message_.c_str();
}

class IdentifierException : public RuntimeException
{
public:
    using RuntimeException::RuntimeException;
};

class FileException : public RuntimeException
{
public:
    using RuntimeException::RuntimeException;
};

class ElementException : public RuntimeException
{
public:
    using RuntimeException::RuntimeException;
};

class ConflictException : public RuntimeException
{
public:
    using RuntimeException::RuntimeException;
};

#endif