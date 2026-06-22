QT += widgets sql

CONFIG += c++17

SOURCES += \
    main.cpp \
    database/DatabaseManager.cpp \
    models/User.cpp \
    models/Role.cpp \
    models/Reader.cpp \
    models/Tariff.cpp \
    models/Book.cpp \
    models/BookCopy.cpp \
    models/InfoModels.cpp \
    repositories/UserRepository.cpp \
    repositories/ReaderRepository.cpp \
    repositories/BookRepository.cpp \
    repositories/LoanRepository.cpp \
    repositories/ReturnRepository.cpp \
    repositories/ReportRepository.cpp \
    controllers/AuthController.cpp \
    controllers/ReaderController.cpp \
    controllers/BookController.cpp \
    controllers/LoanReturnController.cpp \
    controllers/UserController.cpp \
    controllers/ReportController.cpp \
    views/LoginWindow.cpp \
    views/RegisterDialog.cpp \
    views/MainWindow.cpp

HEADERS += \
    database/DatabaseManager.h \
    models/User.h \
    models/Role.h \
    models/Reader.h \
    models/Tariff.h \
    models/Book.h \
    models/BookCopy.h \
    models/InfoModels.h \
    repositories/UserRepository.h \
    repositories/ReaderRepository.h \
    repositories/BookRepository.h \
    repositories/LoanRepository.h \
    repositories/ReturnRepository.h \
    repositories/ReportRepository.h \
    controllers/AuthController.h \
    controllers/ReaderController.h \
    controllers/BookController.h \
    controllers/LoanReturnController.h \
    controllers/UserController.h \
    controllers/ReportController.h \
    views/LoginWindow.h \
    views/RegisterDialog.h \
    views/MainWindow.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
