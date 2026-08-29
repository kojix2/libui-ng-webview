#include <stdlib.h>
#include <string.h>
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
    char *normalized = NULL;
    const char *target;

    (void)button;
    url = uiEntryText(browser->url);
    target = url;
    if (strstr(url, "://") == NULL) {
        normalized = malloc(strlen(url) + sizeof("https://"));
        if (normalized == NULL) {
            uiFreeText(url);
            return;
        }
        strcpy(normalized, "https://");
        strcat(normalized, url);
        target = normalized;
        uiEntrySetText(browser->url, target);
    }
    uiWebViewNavigate(browser->webview, target);
    free(normalized);
    uiFreeText(url);
}

static void onBackClicked(uiButton *button, void *data)
{
    struct Browser *browser = data;

    (void)button;
    uiWebViewEval(browser->webview, "history.back()");
}

static void onForwardClicked(uiButton *button, void *data)
{
    struct Browser *browser = data;

    (void)button;
    uiWebViewEval(browser->webview, "history.forward()");
}

static void onReloadClicked(uiButton *button, void *data)
{
    struct Browser *browser = data;

    (void)button;
    uiWebViewEval(browser->webview, "location.reload()");
}

int main(void)
{
    uiInitOptions options = {0};
    struct Browser browser;
    const char *err;
    uiWindow *window;
    uiBox *content;
    uiBox *toolbar;
    uiButton *back;
    uiButton *forward;
    uiButton *reload;
    uiButton *go;

    err = uiInit(&options);
    if (err != NULL) {
        uiFreeInitError(err);
        return EXIT_FAILURE;
    }

    window = uiNewWindow("libui-ng-webview browser", 900, 600, 0);
    uiWindowOnClosing(window, onClosing, NULL);

    content = uiNewVerticalBox();

    toolbar = uiNewHorizontalBox();

    back = uiNewButton("⬅️");
    uiButtonOnClicked(back, onBackClicked, &browser);
    uiBoxAppend(toolbar, uiControl(back), 0);

    forward = uiNewButton("➡️");
    uiButtonOnClicked(forward, onForwardClicked, &browser);
    uiBoxAppend(toolbar, uiControl(forward), 0);

    reload = uiNewButton("🔃");
    uiButtonOnClicked(reload, onReloadClicked, &browser);
    uiBoxAppend(toolbar, uiControl(reload), 0);

    browser.url = uiNewEntry();
    uiEntrySetText(browser.url, "https://example.com");
    uiBoxAppend(toolbar, uiControl(browser.url), 1);

    go = uiNewButton("🚀");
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
