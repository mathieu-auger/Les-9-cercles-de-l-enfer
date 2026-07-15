#include <QApplication>
#include "gui/StartDialog.hpp"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    StartDialog dialog;
    dialog.show();

    return app.exec();
}