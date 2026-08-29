#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <ui.h>
#include <ui_windows.h>
#include "../ui_webview.h"

#define WEBVIEW_IMPLEMENTATION
#include "../vendor/webview.h"

#define uiWebViewSignature 0x57565631
#define uiWebView(this) ((uiWebView *)(this))

struct uiWebView {
    uiWindowsControl c;
    HWND hwnd;
    webview_t webview;
};

static void uiWebViewDestroy(uiControl *c)
{
    uiWebView *w = uiWebView(c);
    if (w->webview != NULL) {
        webview_destroy(w->webview);
        w->webview = NULL;
    }
    uiWindowsEnsureDestroyWindow(w->hwnd);
    uiFreeControl(c);
}

uiWindowsControlAllDefaultsExceptDestroy(uiWebView)

static void uiWebViewMinimumSize(uiWindowsControl *c, int *width, int *height)
{
    (void)c;
    *width = 100;
    *height = 100;
}

uiWebView *uiNewWebView(int debug)
{
    uiWebView *w;

    uiWindowsNewControl(uiWebView, w);
    w->hwnd = uiWindowsEnsureCreateControlHWND(
        WS_EX_CONTROLPARENT,
        L"STATIC",
        L"",
        WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
        GetModuleHandleW(NULL),
        NULL,
        FALSE);

    w->webview = webview_create(debug ? 1 : 0, w->hwnd);
    if (w->webview == NULL) {
        uiWindowsEnsureDestroyWindow(w->hwnd);
        uiFreeControl(uiControl(w));
        return NULL;
    }

    return w;
}

void uiWebViewNavigate(uiWebView *w, const char *url)
{
    webview_navigate(w->webview, url);
}

void uiWebViewSetHTML(uiWebView *w, const char *html)
{
    webview_set_html(w->webview, html);
}

void uiWebViewEval(uiWebView *w, const char *js)
{
    webview_eval(w->webview, js);
}
