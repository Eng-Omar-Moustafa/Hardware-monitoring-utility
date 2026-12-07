#pragma once
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include <QScreen>
#include <QGuiApplication>
#include "backendworker.h"

class OverlayWindow : public QWidget {
    Q_OBJECT
public:
    explicit OverlayWindow(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::WindowTransparentForInput | Qt::SubWindow);
        setAttribute(Qt::WA_TranslucentBackground);

        setWindowOpacity(0.85);

        auto* layout = new QHBoxLayout(this);
        layout->setContentsMargins(15, 6, 15, 6);
        layout->setSpacing(12);

        QString baseStyle = "font-family: 'Segoe UI', 'Arial'; font-weight: 500; font-size: 12px;";

        // RAM
        ramUsageLabel = new QLabel("● RAM --%", this);
        ramFreqLabel  = new QLabel("● RAM Freq -- MHz", this);
        ramUsageLabel->setStyleSheet(baseStyle + "color: #8be9fd;");
        ramFreqLabel->setStyleSheet(baseStyle + "color: #8be9fd;");

        // CPU
        cpuUsageLabel   = new QLabel("● CPU --%", this);
        cpuTempLabel    = new QLabel("● CPU --°C", this);
        cpuFreqWatLabel = new QLabel("● CPU -- GHz | -- W", this);
        cpuUsageLabel->setStyleSheet(baseStyle + "color: #ff5555;");
        cpuTempLabel->setStyleSheet(baseStyle + "color: #ff5555;");
        cpuFreqWatLabel->setStyleSheet(baseStyle + "color: #ff5555;");

        // GPU
        gpuUsageLabel   = new QLabel("● GPU --%", this);
        gpuTempLabel    = new QLabel("● GPU --°C", this);
        gpuFreqWatLabel = new QLabel("● GPU -- MHz | -- W", this);
        gpuUsageLabel->setStyleSheet(baseStyle + "color: #ffb86c;");
        gpuTempLabel->setStyleSheet(baseStyle + "color: #ffb86c;");
        gpuFreqWatLabel->setStyleSheet(baseStyle + "color: #ffb86c;");

        // Disk
        diskUsageLabel = new QLabel("● Disk --%", this);
        diskReadLabel  = new QLabel("● Disk R -- MB/s", this);
        diskWriteLabel = new QLabel("● Disk W -- MB/s", this);
        diskUsageLabel->setStyleSheet(baseStyle + "color: #50fa7b;");
        diskReadLabel->setStyleSheet(baseStyle + "color: #50fa7b;");
        diskWriteLabel->setStyleSheet(baseStyle + "color: #50fa7b;");

        // Network
        netSendLabel = new QLabel("● Net Up -- KB/s (-- Mbps)", this);
        netRecvLabel = new QLabel("● Net Down -- KB/s (-- Mbps)", this);
        netSendLabel->setStyleSheet(baseStyle + "color: #bd93f9;");
        netRecvLabel->setStyleSheet(baseStyle + "color: #bd93f9;");

        layout->addWidget(netRecvLabel);
        layout->addWidget(netSendLabel);
        layout->addWidget(diskWriteLabel);
        layout->addWidget(diskReadLabel);
        layout->addWidget(diskUsageLabel);
        layout->addWidget(gpuFreqWatLabel);
        layout->addWidget(gpuTempLabel);
        layout->addWidget(gpuUsageLabel);
        layout->addWidget(cpuFreqWatLabel);
        layout->addWidget(cpuTempLabel);
        layout->addWidget(cpuUsageLabel);
        layout->addWidget(ramFreqLabel);
        layout->addWidget(ramUsageLabel);

        ramFreqLabel->setVisible(false);
        cpuUsageLabel->setVisible(false);
        cpuFreqWatLabel->setVisible(false);
        gpuUsageLabel->setVisible(false);
        gpuFreqWatLabel->setVisible(false);
        diskUsageLabel->setVisible(false);
        diskReadLabel->setVisible(false);
        diskWriteLabel->setVisible(false);
        netSendLabel->setVisible(false);
        netRecvLabel->setVisible(false);

        repositionRightAligned();
    }

    void setOverlayOpacity(int value) {
        setWindowOpacity(value / 100.0);
    }

    void updateMetrics(const HardwareMetrics& m) {
        ramUsageLabel->setText(QString("● RAM %1%").arg(m.ramUsagePercent, 0, 'f', 0));
        ramFreqLabel->setText(QString("● RAM %1 MHz").arg(m.ramFrequencyMHz));

        cpuUsageLabel->setText(QString("● CPU %1%").arg(m.cpuUsagePercent, 0, 'f', 0));
        cpuTempLabel->setText(QString("● CPU %1°C").arg(m.cpuTempC, 0, 'f', 0));
        cpuFreqWatLabel->setText(QString("● CPU %1 GHz | %2 W").arg(m.cpuFreqGHz, 0, 'f', 2).arg(m.cpuWattageW, 0, 'f', 0));

        gpuUsageLabel->setText(QString("● GPU %1%").arg(m.gpuUsagePercent, 0, 'f', 0));
        gpuTempLabel->setText(QString("● GPU %1°C").arg(m.gpuTempC, 0, 'f', 0));
        gpuFreqWatLabel->setText(QString("● GPU %1 MHz | %2 W").arg(m.gpuFreqMHz).arg(m.gpuWattageW, 0, 'f', 0));

        diskUsageLabel->setText(QString("● Disk %1%").arg(m.diskUsagePercent, 0, 'f', 0));
        diskReadLabel->setText(QString("● Disk R %1 MB/s").arg(m.diskReadMBs, 0, 'f', 1));
        diskWriteLabel->setText(QString("● Disk W %1 MB/s").arg(m.diskWriteMBs, 0, 'f', 1));

        netSendLabel->setText(QString("● Up %1 KB/s (%2 Mbps)").arg(m.netSendKBps, 0, 'f', 1).arg(m.netSendBandwidthMbps, 0, 'f', 0));
        netRecvLabel->setText(QString("● Down %1 KB/s (%2 Mbps)").arg(m.netRecvKBps, 0, 'f', 1).arg(m.netRecvBandwidthMbps, 0, 'f', 0));

        repositionRightAligned();
    }

    void toggleRamUsage(bool v)   { ramUsageLabel->setVisible(v);   repositionRightAligned(); }
    void toggleRamFreq(bool v)    { ramFreqLabel->setVisible(v);    repositionRightAligned(); }
    void toggleCpuUsage(bool v)   { cpuUsageLabel->setVisible(v);   repositionRightAligned(); }
    void toggleCpuTemp(bool v)    { cpuTempLabel->setVisible(v);    repositionRightAligned(); }
    void toggleCpuFreqWat(bool v) { cpuFreqWatLabel->setVisible(v); repositionRightAligned(); }
    void toggleGpuUsage(bool v)   { gpuUsageLabel->setVisible(v);   repositionRightAligned(); }
    void toggleGpuTemp(bool v)    { gpuTempLabel->setVisible(v);    repositionRightAligned(); }
    void toggleGpuFreqWat(bool v) { gpuFreqWatLabel->setVisible(v); repositionRightAligned(); }
    void toggleDiskUsage(bool v)  { diskUsageLabel->setVisible(v);  repositionRightAligned(); }
    void toggleDiskRead(bool v)   { diskReadLabel->setVisible(v);   repositionRightAligned(); }
    void toggleDiskWrite(bool v)  { diskWriteLabel->setVisible(v);  repositionRightAligned(); }
    void toggleNetSend(bool v)    { netSendLabel->setVisible(v);    repositionRightAligned(); }
    void toggleNetRecv(bool v)    { netRecvLabel->setVisible(v);    repositionRightAligned(); }

private:
    QLabel* ramUsageLabel;
    QLabel* ramFreqLabel;
    QLabel* cpuUsageLabel;
    QLabel* cpuTempLabel;
    QLabel* cpuFreqWatLabel;
    QLabel* gpuUsageLabel;
    QLabel* gpuTempLabel;
    QLabel* gpuFreqWatLabel;
    QLabel* diskUsageLabel;
    QLabel* diskReadLabel;
    QLabel* diskWriteLabel;
    QLabel* netSendLabel;
    QLabel* netRecvLabel;

    void repositionRightAligned() {
        layout()->activate();
        adjustSize();
        if (QScreen *screen = QGuiApplication::primaryScreen()) {
            QRect avail = screen->availableGeometry();
            int x = avail.right() - width() - 20;
            int y = avail.top() + 15;
            move(x, y);
        }
    }
};