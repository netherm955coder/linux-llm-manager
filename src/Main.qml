import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
ApplicationWindow {
    id: win
    width: 1050; height: 720; minimumWidth: 680; minimumHeight: 480
    visible: true; title: "Linux LLM Manager"; color: "#101013"
    Material.theme: Material.Dark
    Material.accent: theme.accent
    Shortcut { sequence: "Ctrl+Q"; onActivated: Qt.quit() }
    Shortcut { sequence: "Ctrl+R"; onActivated: backend.refresh() }
    ColumnLayout { anchors.fill: parent; anchors.margins: 20; spacing: 12
        Label { text: "Linux LLM Manager"; font.pixelSize: 26; font.bold: true; Layout.fillWidth: true }
    Label { text: backend.hardware; Layout.fillWidth: true; wrapMode: Text.Wrap }
    RowLayout { Layout.fillWidth: true
        TextField { id: modelName; Layout.fillWidth: true; placeholderText: qsTr("Ollama model name") }
        Button { text: qsTr("Pull model"); onClicked: backend.pull(modelName.text) }
        Button { text: qsTr("Refresh"); onClicked: backend.refresh() }
    }
    ListView { id: list; Layout.fillWidth: true; Layout.fillHeight: true; clip: true; model: backend.models
        delegate: Rectangle { required property var modelData; required property int index; width: list.width; height: 58; color: index % 2 ? "#202024" : "#17171b"
            RowLayout { anchors.fill: parent; anchors.margins: 8
                Label { text: modelData.name + "  ·  " + (modelData.size / 1073741824).toFixed(1) + " GiB"; Layout.fillWidth: true; elide: Text.ElideRight }
                Button { text: qsTr("Select"); onClicked: selected=modelData.name }
                Button { text: qsTr("Remove"); onClicked: { pending=modelData.name; confirm.open() } }
            }
        }
    }
    Label { text: qsTr("Selected: %1").arg(selected); Layout.fillWidth: true }
    RowLayout { Layout.fillWidth: true
        Label { text: qsTr("Context") }
        SpinBox { id: context; from: 512; to: 131072; value: 8192; stepSize: 1024; editable: true }
        Label { text: qsTr("GPU layers") }
        SpinBox { id: gpuLayers; from: 0; to: 999; value: 999; editable: true }
        Label { text: qsTr("Temperature") }
        SpinBox { id: temperature; from: 0; to: 20; value: 7; editable: true; textFromValue: function(v) { return (v/10).toFixed(1) }; valueFromText: function(t) { return Math.round(parseFloat(t) * 10) } }
    }
    RowLayout { Layout.fillWidth: true
        TextField { id: prompt; Layout.fillWidth: true; placeholderText: qsTr("Test prompt"); onAccepted: backend.test(selected,text,context.value,gpuLayers.value,temperature.value/10) }
        Button { text: qsTr("Test"); enabled: selected !== ""; onClicked: backend.test(selected,prompt.text,context.value,gpuLayers.value,temperature.value/10) }
    }
        Label { objectName: "status"; text: backend.status; Layout.fillWidth: true; wrapMode: Text.Wrap; color: theme.accent }
    }
    property string selected: ""
    property string pending: ""
    Dialog { id: confirm; title: qsTr("Remove model?"); modal: true; anchors.centerIn: Overlay.overlay; standardButtons: Dialog.Ok | Dialog.Cancel
        onAccepted: backend.remove(pending)
        Label { text: pending }
    }
}
