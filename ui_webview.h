#ifndef LIBUI_NG_WEBVIEW_H
#define LIBUI_NG_WEBVIEW_H

#include <ui.h>

#if defined(_WIN32) && defined(UI_WEBVIEW_BUILD)
#define UI_WEBVIEW_API __declspec(dllexport)
#elif defined(__GNUC__)
#define UI_WEBVIEW_API __attribute__((visibility("default")))
#else
#define UI_WEBVIEW_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct uiWebView uiWebView;

/** Creates a WebView control. Pass non-zero to enable developer features when supported. */
UI_WEBVIEW_API uiWebView *uiNewWebView(int debug);

/** Navigates to an absolute URL. */
UI_WEBVIEW_API void uiWebViewNavigate(uiWebView *w, const char *url);

/** Replaces the current document with the supplied HTML string. */
UI_WEBVIEW_API void uiWebViewSetHTML(uiWebView *w, const char *html);

/** Evaluates JavaScript in the current page. This minimal API ignores the result. */
UI_WEBVIEW_API void uiWebViewEval(uiWebView *w, const char *js);

#ifdef __cplusplus
}
#endif

#endif
