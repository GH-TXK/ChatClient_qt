// #include <QCoreApplication>

// int main(int argc, char *argv[])
// {
//     QCoreApplication a(argc, argv);

//     // Set up code that uses the Qt event loop here.
//     // Call a.quit() or a.exit() to quit the application.
//     // A not very useful example would be including
//     // #include <QTimer>
//     // near the top of the file and calling
//     // QTimer::singleShot(5000, &a, &QCoreApplication::quit);
//     // which quits the application after 5 seconds.

//     // If you do not need a running Qt event loop, remove the call
//     // to a.exec() or use the Non-Qt Plain C++ Application template.

//     return a.exec();
// }



#include <QCoreApplication>
#include "ChatServer.h"
#include <QDebug>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    ChatServer server;
    if (!server.start(12345)) {
        qCritical() << "Failed to listen";
        return 1;
    }
    qInfo() << "Server listening on port 12345";
    return app.exec();
}
