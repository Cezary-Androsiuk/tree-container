#ifndef TREEEXCEPTIONS_H
#define TREEEXCEPTIONS_H

#include <exception>
#include <sstream>

#include "TreeConfig.h"

class NoDataTreeException : public std::exception{
public:
    const char *what() const noexcept override{
        return "No data to return";
    }
};

// class NoDataToDeleteTreeException : public std::exception{
// public:
//     const char *what() const noexcept override{
//         return "No data to delete";
//     }
// };

class NoRootParentTreeException : public std::exception{
public:
    const char *what() const noexcept override{
        return "Root does not have any parent";
    }
};

class NotExistingChildTreeException : public std::exception{
public:
    NotExistingChildTreeException(int at_index, int count) noexcept
        : std::exception()
    {
        std::stringstream ss;
        ss << "Trying to acces not exising child at "
           << at_index << ", but last index is " << count-1;
        m_message = ss.str();
    }

    const char *what() const noexcept override{
        return m_message.c_str();
    }
private:
    std::string m_message;
};

class InvalidDataJsonFormatingTreeException : public std::exception{
public:
    InvalidDataJsonFormatingTreeException(const std::string &invalidText) noexcept
        : std::exception()
        , m_message{"JSON string returned by object is not valid: " + invalidText}
    {}

    const char *what() const noexcept override{
        return m_message.c_str();
    }
private:
    std::string m_message;
};

#if TREE_ELEMENTS_NAMING
class InvalidNameJsonFormatingTreeException : public std::exception{
public:
    InvalidNameJsonFormatingTreeException(const std::string &invalidText) noexcept
        : std::exception()
        , m_message{"Tree element name is not valid: " + invalidText}
    {}

    const char *what() const noexcept override{
        return m_message.c_str();
    }
private:
    std::string m_message;
};
#endif // TREE_ELEMENTS_NAMING

#endif // TREEEXCEPTIONS_H
