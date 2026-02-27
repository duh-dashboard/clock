// Copyright (C) 2026 Sean Moon
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "ClockWidget.h"

#include <QFont>
#include <QLabel>
#include <QTime>
#include <QTimer>

ClockWidget::ClockWidget(QObject* parent) : QObject(parent) {}

void ClockWidget::initialize(dashboard::WidgetContext* /*context*/) {}

QWidget* ClockWidget::createWidget(QWidget* parent) {
    auto* label = new QLabel(parent);
    label->setAlignment(Qt::AlignCenter);

    QFont font = label->font();
    font.setPointSize(24);
    label->setFont(font);

    auto* timer = new QTimer(label);
    QObject::connect(timer, &QTimer::timeout, label, [label]() {
        label->setText(QTime::currentTime().toString("hh:mm:ss"));
    });
    timer->start(1000);

    label->setText(QTime::currentTime().toString("hh:mm:ss"));

    return label;
}

QJsonObject ClockWidget::serialize() const {
    return {};
}

void ClockWidget::deserialize(const QJsonObject& /*data*/) {}

dashboard::WidgetMetadata ClockWidget::metadata() const {
    return {
        .name = "Clock",
        .version = "1.0.0",
        .author = "Dashboard",
        .description = "Displays the current time",
        .minSize = QSize(120, 60),
        .maxSize = QSize(400, 200),
        .defaultSize = QSize(200, 100),
    };
}
