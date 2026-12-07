#include <QApplication>
#include "overlaywindow.h"
#include "preferenceswindow.h"
#include "backendworker.h"
//  main function
//this is my last war
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    OverlayWindow overlay;
    overlay.show();

    PreferencesWindow prefs(&overlay);
    prefs.show();

    BackendWorker worker;
    QObject::connect(&worker, &BackendWorker::metricsUpdated, &overlay, &OverlayWindow::updateMetrics);
    worker.start();

    int result = app.exec();

    worker.requestInterruption();
    worker.wait();

    return result;
}