/*
 * Copyright (C) 2025 Chupligin Sergey <neochapay@gmail.com>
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

#include "ut_qmlheader.h"
#include <QtTest/QtTest>
#include <qmltest.h>

#include <QQuickItem>

void Ut_QmlHeader::checkWarning()
{
    QmlTest* test = new QmlTest(QString(SOURCE_DIR) + "/tests/ut_qmlHeader/test.qml");
    QCOMPARE(test->warnings(), 0);
}

void Ut_QmlHeader::drawerOpensAboveToolbar()
{
    QmlTest* test = new QmlTest(QString(SOURCE_DIR) + "/tests/ut_qmlHeader/drawer.qml");
    QQuickItem* header = test->rootObject()->findChild<QQuickItem*>("header");
    QVERIFY(header);

    // The closed drawer (one level, 40.5 px: text-sized rows give fractional sizes) is above the screen; only the
    // toolbar is visible.
    QVERIFY(QMetaObject::invokeMethod(header, "closeDrawer"));
    QCOMPARE(header->y(), -40.5);
    qreal toolbarHeight = header->height() - 40.5;
    QVERIFY(toolbarHeight > 0);

    // A tap on the toolbar opens the drawer without QML errors.
    QTest::mouseClick(test, Qt::LeftButton, Qt::NoModifier, QPoint(10, int(toolbarHeight / 2)));
    QTRY_COMPARE(header->y(), 0.0);
    QCOMPARE(test->warnings(), 0);
    delete test;
}

QTEST_MAIN(Ut_QmlHeader)
