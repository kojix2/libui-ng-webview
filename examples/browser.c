#include <stdlib.h>
#include <ui.h>
#include "../ui_webview.h"

struct Browser {
    uiEntry *url;
    uiWebView *webview;
};

static int onClosing(uiWindow *w, void *data)
{
    (void)w;
    (void)data;
    uiQuit();
    return 1;
}

static void onGoClicked(uiButton *button, void *data)
{
    struct Browser *browser = data;
    char *url;

    (void)button;
    url = uiEntryText(browser->url);
    uiWebViewNavigate(browser->webview, url);
    uiFreeText(url);
}

int main(void)
{
    uiInitOptions options = {0};
    struct Browser browser;
    const char *err;
    uiWindow *window;
    uiBox *content;
    uiBox *toolbar;
    uiButton *go;

    err = uiInit(&options);
    if (err != NULL) {
        uiFreeInitError(err);
        return EXIT_FAILURE;
    }

    window = uiNewWindow("libui-ng-webview browser", 900, 600, 0);
    uiWindowOnClosing(window, onClosing, NULL);

    content = uiNewVerticalBox();
    uiBoxSetPadded(content, 1);

    toolbar = uiNewHorizontalBox();
    uiBoxSetPadded(toolbar, 1);

    browser.url = uiNewEntry();
    uiEntrySetText(browser.url, "https://example.com");
    uiBoxAppend(toolbar, uiControl(browser.url), 1);

    go = uiNewButton("GO");
    uiButtonOnClicked(go, onGoClicked, &browser);
    uiBoxAppend(toolbar, uiControl(go), 0);

    browser.webview = uiNewWebView(1);
    uiWebViewNavigate(browser.webview, "https://example.com");

    uiBoxAppend(content, uiControl(toolbar), 0);
    uiBoxAppend(content, uiControl(browser.webview), 1);
    uiWindowSetChild(window, uiControl(content));

    uiControlShow(uiControl(window));
    uiMain();
    uiUninit();
    return EXIT_SUCCESS;
}
