#include <stdlib.h>
#include <ui.h>
#include "../ui_webview.h"

static int quit(void *data)
{
    (void)data;
    uiQuit();
    return 0;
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

    window = uiNewWindow("smoke", 320, 240, 0);
    webview = uiNewWebView(0);
    if (webview == NULL) {
        uiControlDestroy(uiControl(window));
        uiUninit();
        return EXIT_FAILURE;
    }

    uiWebViewSetHTML(webview, "<!doctype html><title>smoke</title><p>ok</p>");
    uiWindowSetChild(window, uiControl(webview));
    uiControlShow(uiControl(window));
    uiTimer(100, quit, NULL);
    uiMain();

    uiControlDestroy(uiControl(window));
    uiUninit();
    return EXIT_SUCCESS;
}
