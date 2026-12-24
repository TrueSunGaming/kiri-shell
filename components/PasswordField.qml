import KiriPlugin.Controls
import QtQuick
import Quickshell.Services.Pam

ThemeTextField {
    id: root

    password: true

    property bool repeatAfterFail: true
    property alias pamContext: pam

    signal completed(result: int)

    PamContext {
        id: pam

        // config: "passwd"

        property string pendingResponse: ""

        function respondOrWait(response: string): void {
            if (responseRequired)
                return respond(response);
            pendingResponse = response;
        }

        onResponseRequiredChanged: {
            if (responseRequired && pendingResponse) {
                respond(pendingResponse);
                pendingResponse = "";
            }
        }

        onCompleted: result => {
            root.completed(result);
            if (root.repeatAfterFail && result !== PamResult.Success && result !== PamResult.MaxTries)
                start();
        }
    }

    Component.onCompleted: pam.start()
    Component.onDestruction: pam.abort()

    onSubmit: pam.respondOrWait(text)
}
