#include <stdlib.h>
#include <ui.h>
#include "../ui_webview.h"

static int onClosing(uiWindow *w, void *data)
{
    (void)w;
    (void)data;
    uiQuit();
    return 1;
}

int main(void)
{
    uiInitOptions options = {0};
    const char *err;
    uiWindow *window;
    uiWebView *webview;

    err = uiInit(&options);
    if (err != NULL) {
        uiFreeInitError(err);
        return EXIT_FAILURE;
    }

    window = uiNewWindow("libui-ng-webview", 900, 600, 1);
    uiWindowOnClosing(window, onClosing, NULL);

    webview = uiNewWebView(1);
    if (webview == NULL) {
        uiUninit();
        return EXIT_FAILURE;
    }

    uiWebViewSetHTML(webview,
        "<!doctype html><meta charset='utf-8'>"
        "<style>body{font:16px system-ui;margin:3rem}</style>"
        "<h1>Hello from libui-ng-webview</h1>"
        "<p>This is an external <code>uiControl</code>.</p>");

    uiWindowSetChild(window, uiControl(webview));
    uiControlShow(uiControl(window));
    uiMain();
    uiUninit();
    return EXIT_SUCCESS;
}
