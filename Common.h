// Common.h - custom exception classes shared by all files
#ifndef COMMON_H
#define COMMON_H

#include <exception>
#include <cstring>

// Base exception for every business-rule problem in this project
class SchedulerException : public std::exception {
protected:
    char message[120];
public:
    SchedulerException(const char* m) {
        std::strncpy(message, m, 119);
        message[119] = '\0';
    }
    const char* what() const noexcept override { return message; }
};

// Thrown when the area number is not in the user's area list
class InvalidAreaException : public SchedulerException {
public:
    InvalidAreaException()
        : SchedulerException("Invalid area. Please choose a number from the area list (add the area first if it is missing).") {}
};

// Thrown when a slot or the request list is full
class CapacityException : public SchedulerException {
public:
    CapacityException(const char* m) : SchedulerException(m) {}
};

// Used internally when keyboard input ends (Ctrl+D / end of file)
struct InputEnded {};

#endif
