#pragma once

#include <string>
#include <stdexcept>

namespace LTXC { namespace Uipc {
    class CommsException : public std::exception
    {
    public:
        CommsException(const std::string& message) throw();
        virtual ~CommsException() throw();

        void                addContext(const std::string& extra);
        virtual const char* what() const throw();

    private:
        std::string message;
    };

    class NotImplementedException : public std::exception
    {
    public:
        NotImplementedException(const std::string& message) throw();
        virtual ~NotImplementedException() throw();

        virtual const char* what() const throw();

    private:
        std::string message;
    };

    class RemoteException : public std::exception
    {
    public:
        RemoteException(const std::string& message) throw();
        virtual ~RemoteException() throw();

        virtual const char* what() const throw();

    private:
        std::string message;
    };
}}
