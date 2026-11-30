/*
 * Copyright (C) 2026 Jozef Mlich <jmlich83@gmail.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include "ut_singletonownership.h"

#include <QQmlComponent>
#include <QQmlEngine>
#include <QtTest/QtTest>

// The plugins keep their singletons for the whole process. If a QML engine takes ownership of one, destroying the
// engine frees it (or frees memory it never allocated), and the next engine gets a dangling object.
void Ut_SingletonOwnership::singletonsOutliveEngine_data()
{
    QTest::addColumn<QByteArray>("qml");
    QTest::newRow("NemoFocus") << QByteArray("import QtQuick\n"
                                             "import Nemo.Controls\n"
                                             "QtObject { Component.onCompleted: NemoFocus.nemoregister(this) }\n");
    QTest::newRow("Theme") << QByteArray("import QtQuick\n"
                                         "import Nemo\n"
                                         "QtObject { property string color: Theme.accentColor }\n");
}

void Ut_SingletonOwnership::singletonsOutliveEngine()
{
    QFETCH(QByteArray, qml);

    for (int round = 0; round < 2; round++) {
        QQmlEngine* engine = new QQmlEngine();
        engine->addImportPath(QString(BUILD_DIR));
        QQmlComponent component(engine);
        component.setData(qml, QUrl());
        QObject* object = component.create();
        QVERIFY2(object, qPrintable(component.errorString()));
        delete object;
        delete engine;
    }
}

QTEST_MAIN(Ut_SingletonOwnership)
