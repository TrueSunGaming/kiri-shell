import QtQuick

Item {
    id: root

    required property Component component
    required property string stateProperty
    property var state

    property var currentState
    readonly property var nextState: state

    property real animProgress: 0

    Behavior on animProgress {
        Spring {}
    }

    onNextStateChanged: {
        if (nextState != currentState)
            animProgress = 1;
    }

    onAnimProgressChanged: {
        if (animProgress >= 1) {
            currentState = nextState;
            animProgress = 0;
        }
    }

    implicitWidth: Math.max(currentLoader.implicitWidth, nextLoader.implicitWidth, 1)
    implicitHeight: Math.max(currentLoader.implicitHeight, nextLoader.implicitHeight, 1)

    Loader {
        id: currentLoader
        sourceComponent: root.component
        anchors.fill: parent

        opacity: root.nextState == root.currentState ? 1 : 1 - root.animProgress

        Binding {
            target: currentLoader.item
            property: root.stateProperty
            value: root.currentState
            when: currentLoader.item && (root.stateProperty in currentLoader.item)
        }
    }

    Loader {
        id: nextLoader
        sourceComponent: root.component
        anchors.fill: parent

        opacity: root.animProgress
        visible: root.nextState != root.currentState

        Binding {
            target: nextLoader.item
            property: root.stateProperty
            value: root.nextState
            when: nextLoader.item && (root.stateProperty in nextLoader.item)
        }
    }
}
