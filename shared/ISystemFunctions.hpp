#pragma once
#include <string>

class ISystemFunctions {
public:
    virtual ~ISystemFunctions() = default;

    virtual std::string getSysInfo()                        = 0;
    virtual std::string getProcessList()                    = 0;
    virtual std::string execCommand(const std::string& cmd) = 0;
    virtual void        startKeylog()                       = 0;
    virtual void        stopKeylog()                        = 0;
    virtual std::string getKeylogBuffer()                   = 0;
    virtual bool        isKeylogging() const                = 0;
};