#include <QApplication>
#include "gui/StartDialog.hpp"

#ifdef _WIN32
    #include <windows.h>
#endif



int main(int argc, char* argv[])
{
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif
    QApplication app(argc, argv);

    StartDialog dialog;
    dialog.show();

    return app.exec();
}