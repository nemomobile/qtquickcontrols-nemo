import QtQuick
import QtQuick.Controls
import Nemo.Controls

Item {
    width: 400
    height: 600

    Header {
        id: header
        objectName: "header"
        appWindow: Item {
            property var pageStack: stack
            property bool isUiPortrait: true
        }
        stackView: StackView {
            id: stack
        }
        toolBarLayout: Item {
            property list<Item> drawerLevels: [
                Item {
                    width: 400
                    height: 40.5
                }
            ]
        }
    }
}
