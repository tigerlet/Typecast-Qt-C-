#include "MainWindow.h"
#include <QApplication>
#include <QStyleFactory>
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "[DEBUG] Starting application..." << std::endl;
    QApplication app(argc, argv);
    std::cout << "[DEBUG] QApplication created" << std::endl;
    
    app.setStyle(QStyleFactory::create("Fusion"));
    std::cout << "[DEBUG] Style set to Fusion" << std::endl;
    
    MainWindow window;
    std::cout << "[DEBUG] MainWindow created" << std::endl;
    
    window.show();
    std::cout << "[DEBUG] MainWindow shown" << std::endl;
    
    int result = app.exec();
    std::cout << "[DEBUG] Application exited with code:" << result << std::endl;
    return result;
}