#pragma once
#include <QDialog>
#include <QCheckBox>
#include <QSlider>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include "overlaywindow.h"

class PreferencesWindow : public QDialog {
    Q_OBJECT
public:
    explicit PreferencesWindow(OverlayWindow* overlay, QWidget *parent = nullptr)
        : QDialog(parent), m_overlay(overlay) {

        setWindowTitle("Hardware Monitor - Preferences");
        setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint | Qt::WindowMinimizeButtonHint);
        setFixedSize(360, 560);

        setStyleSheet(
            "QDialog { background-color: #1a1a1f; font-family: 'Segoe UI', sans-serif; }"
            "QLabel#titleLabel { color: #FFFFFF; font-size: 22px; font-weight: bold; }"
            "QLabel#subTitle { color: #7a7a8a; font-size: 11px; font-weight: 600; text-transform: uppercase; letter-spacing: 1px; }"
            "QLabel#sectionHeader { color: #a0a0b0; font-size: 11px; font-weight: bold; text-transform: uppercase; margin-top: 8px; }"
            "QScrollArea { border: none; background: transparent; }"
            "QScrollBar:vertical { background: #1a1a1f; width: 6px; border-radius: 3px; }"
            "QScrollBar::handle:vertical { background: #3a3a48; border-radius: 3px; }"
            "QCheckBox { color: #e2e2e8; font-size: 13px; spacing: 10px; padding: 4px; background: transparent; }"
            "QCheckBox::indicator { width: 16px; height: 16px; border-radius: 4px; border: 1px solid #4a4a5c; background: #2a2a35; }"
            "QCheckBox::indicator:hover { border-color: #3b82f6; }"
            "QCheckBox::indicator:checked { background: #3b82f6; border-color: #3b82f6; }"
            "QSlider::groove:horizontal { border: 1px solid #2e2e38; height: 4px; background: #3e3e4a; border-radius: 2px; }"
            "QSlider::sub-page:horizontal { background: #3b82f6; border-radius: 2px; }"
            "QSlider::handle:horizontal { background: #3b82f6; border: none; width: 14px; height: 14px; margin: -5px 0; border-radius: 7px; }"
            "QPushButton { background-color: #2a2a35; color: #e2e2e8; border: 1px solid #3a3a48; border-radius: 6px; padding: 10px 20px; font-weight: 600; font-size: 13px; }"
            "QPushButton:hover { background-color: #353542; border-color: #4a4a5c; }"
            "QPushButton#applyBtn { background-color: #0055ff; color: #FFFFFF; border: none; }"
            "QPushButton#applyBtn:hover { background-color: #0044dd; }"
            );

        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(20, 20, 20, 20);
        mainLayout->setSpacing(12);

        auto* titleLabel = new QLabel("Hardware Monitor", this);
        titleLabel->setObjectName("titleLabel");
        auto* subTitle = new QLabel("Preferences", this);
        subTitle->setObjectName("subTitle");
        mainLayout->addWidget(titleLabel);
        mainLayout->addWidget(subTitle);

        auto* metricsHeader = new QLabel("Metrics Toggle", this);
        metricsHeader->setObjectName("sectionHeader");
        mainLayout->addWidget(metricsHeader);

        auto* scrollArea = new QScrollArea(this);
        scrollArea->setWidgetResizable(true);

        auto* metricsCard = new QWidget();
        metricsCard->setStyleSheet(".QWidget { background-color: #22222a; border: 1px solid #2e2e3b; border-radius: 10px; }");
        auto* cardLayout = new QVBoxLayout(metricsCard);
        cardLayout->setContentsMargins(12, 8, 12, 8);
        cardLayout->setSpacing(4);

        auto makeCheck = [&](const QString& text, bool checked) {
            auto* cb = new QCheckBox(text, metricsCard);
            cb->setChecked(checked);
            cardLayout->addWidget(cb);
            return cb;
        };

        ramUsageCheck   = makeCheck("RAM Usage (%)", true);
        ramFreqCheck    = makeCheck("RAM Frequency (MHz)", false);
        cpuUsageCheck   = makeCheck("CPU Usage (%)", false);
        cpuTempCheck    = makeCheck("CPU Temperature (°C)", true);
        cpuFreqWatCheck = makeCheck("CPU Frequency & Wattage", false);
        gpuUsageCheck   = makeCheck("GPU Usage (%)", false);
        gpuTempCheck    = makeCheck("GPU Temperature (°C)", true);
        gpuFreqWatCheck = makeCheck("GPU Frequency & Wattage", false);
        diskUsageCheck  = makeCheck("Disk Usage (%)", false);
        diskReadCheck   = makeCheck("Disk Read Indexing", false);
        diskWriteCheck  = makeCheck("Disk Write Indexing", false);
        netSendCheck    = makeCheck("Network Send & Bandwidth", false);
        netRecvCheck    = makeCheck("Network Receive & Bandwidth", false);

        scrollArea->setWidget(metricsCard);
        mainLayout->addWidget(scrollArea, 1);

        auto* displayHeader = new QLabel("Display Settings", this);
        displayHeader->setObjectName("sectionHeader");
        mainLayout->addWidget(displayHeader);

        auto* displayCard = new QWidget(this);
        displayCard->setStyleSheet(".QWidget { background-color: #22222a; border: 1px solid #2e2e3b; border-radius: 10px; }");
        auto* displayLayout = new QVBoxLayout(displayCard);
        displayLayout->setContentsMargins(14, 12, 14, 12);
        displayLayout->setSpacing(8);

        auto* opacityLabelLayout = new QHBoxLayout();
        auto* opacityText = new QLabel("Overlay Opacity", this);
        opacityText->setStyleSheet("color: #e2e2e8; font-size: 13px;");
        opacityValLabel = new QLabel("85%", this);
        opacityValLabel->setStyleSheet("color: #7a7a8a; font-size: 13px; font-weight: bold;");
        opacityLabelLayout->addWidget(opacityText);
        opacityLabelLayout->addStretch();
        opacityLabelLayout->addWidget(opacityValLabel);
        displayLayout->addLayout(opacityLabelLayout);

        opacitySlider = new QSlider(Qt::Horizontal, this);
        opacitySlider->setRange(10, 100);
        opacitySlider->setValue(85);
        displayLayout->addWidget(opacitySlider);
        mainLayout->addWidget(displayCard);

        auto* btnLayout = new QHBoxLayout();
        auto* applyBtn = new QPushButton("Apply", this);
        applyBtn->setObjectName("applyBtn");
        auto* cancelBtn = new QPushButton("Cancel", this);
        btnLayout->addWidget(applyBtn);
        btnLayout->addWidget(cancelBtn);
        mainLayout->addLayout(btnLayout);

        connect(ramUsageCheck,   &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleRamUsage);
        connect(ramFreqCheck,    &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleRamFreq);
        connect(cpuUsageCheck,   &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleCpuUsage);
        connect(cpuTempCheck,    &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleCpuTemp);
        connect(cpuFreqWatCheck, &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleCpuFreqWat);
        connect(gpuUsageCheck,   &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleGpuUsage);
        connect(gpuTempCheck,    &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleGpuTemp);
        connect(gpuFreqWatCheck, &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleGpuFreqWat);
        connect(diskUsageCheck,  &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleDiskUsage);
        connect(diskReadCheck,   &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleDiskRead);
        connect(diskWriteCheck,  &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleDiskWrite);
        connect(netSendCheck,    &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleNetSend);
        connect(netRecvCheck,    &QCheckBox::toggled, m_overlay, &OverlayWindow::toggleNetRecv);

        connect(opacitySlider, &QSlider::valueChanged, this, [this](int val){
            opacityValLabel->setText(QString("%1%").arg(val));
            m_overlay->setOverlayOpacity(val);
        });

        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
        connect(applyBtn, &QPushButton::clicked, this, &QDialog::accept);
    }

private:
    QCheckBox *ramUsageCheck, *ramFreqCheck;
    QCheckBox *cpuUsageCheck, *cpuTempCheck, *cpuFreqWatCheck;
    QCheckBox *gpuUsageCheck, *gpuTempCheck, *gpuFreqWatCheck;
    QCheckBox *diskUsageCheck, *diskReadCheck, *diskWriteCheck;
    QCheckBox *netSendCheck, *netRecvCheck;
    QSlider* opacitySlider;
    QLabel* opacityValLabel;
    OverlayWindow* m_overlay;
};