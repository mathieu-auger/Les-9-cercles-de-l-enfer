#pragma once

#ifdef _WIN32

#include "../../../shared/ISystemFunctions.hpp"
#include <string>
#include <chrono>

class LPTF_Client_Windows : public ISystemFunctions {
private:
    bool _keylogging;

public:
    LPTF_Client_Windows();
    LPTF_Client_Windows(const LPTF_Client_Windows& other);
    LPTF_Client_Windows& operator=(const LPTF_Client_Windows& other);
    ~LPTF_Client_Windows() override;

    std::string getSysInfo()                        override;
    std::string getProcessList()                    override;
    std::string execCommand(const std::string& cmd) override;
    void        startKeylog()                       override;
    void        stopKeylog()                        override;
    std::string getKeylogBuffer()                   override;
    bool        isKeylogging() const                override;
};

#endif // _WIN32