#include <QApplication>
#include <QMessageBox>

#include "database/DatabaseManager.h"
#include "views/LoginWindow.h"
#include "views/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    if (!DatabaseManager::instance().connectToDatabase()) {
        QMessageBox::critical(
            nullptr,
            "Ошибка подключения",
            "Не удалось подключиться к базе данных:\n" + DatabaseManager::instance().lastError()
        );
        return 1;
    }

    int resultCode = 0;

    do {
        LoginWindow loginWindow;
        if (loginWindow.exec() != QDialog::Accepted) {
            return 0;
        }

        MainWindow mainWindow(loginWindow.currentUser());
        mainWindow.show();

        resultCode = app.exec();
    } while (resultCode == 100);

    return resultCode;
}
