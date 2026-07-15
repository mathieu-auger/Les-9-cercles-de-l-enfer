#pragma once

#ifndef _WIN32

#include "../../../shared/ISystemFunctions.hpp"
#include <string>
#include <thread>
#include <mutex>
#include <atomic>

class LPTF_Client_Linux : public ISystemFunctions {
private:
    std::atomic<bool> _keylogging;
    std::string       _keylogBuffer;
    std::mutex        _bufferMutex;
    std::thread       _keylogThread;
    int               _inputFd;

    std::string findKeyboardDevice();
    void        keylogLoop();

public:
    LPTF_Client_Linux();
    LPTF_Client_Linux(const LPTF_Client_Linux& other);
    LPTF_Client_Linux& operator=(const LPTF_Client_Linux& other);
    ~LPTF_Client_Linux() override;

    std::string getSysInfo()                        override;
    std::string getProcessList()                    override;
    std::string execCommand(const std::string& cmd) override;
    void        startKeylog()                       override;
    void        stopKeylog()                        override;
    std::string getKeylogBuffer()                   override;
    bool        isKeylogging() const                override;
};

#endif // ifndef _WIN32