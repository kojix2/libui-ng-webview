#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include <ui.h>
#include <ui_unix.h>
#include "../ui_webview.h"

#define uiWebViewSignature 0x57565631
#define uiWebView(this) ((uiWebView *)(this))

struct uiWebView {
    uiUnixControl c;
    GtkWidget *widget;
};

uiUnixControlAllDefaults(uiWebView)

uiWebView *uiNewWebView(int debug)
{
    uiWebView *w;
    WebKitSettings *settings;

    uiUnixNewControl(uiWebView, w);
    w->widget = webkit_web_view_new();

    /* WebKitWebView has no useful natural width.  libui-ng's window child
     * holder therefore collapses it unless the widget explicitly expands. */
    gtk_widget_set_hexpand(w->widget, TRUE);
    gtk_widget_set_halign(w->widget, GTK_ALIGN_FILL);
    gtk_widget_set_vexpand(w->widget, TRUE);
    gtk_widget_set_valign(w->widget, GTK_ALIGN_FILL);

    settings = webkit_web_view_get_settings(WEBKIT_WEB_VIEW(w->widget));
    if (debug)
        webkit_settings_set_enable_developer_extras(settings, TRUE);

    return w;
}

void uiWebViewNavigate(uiWebView *w, const char *url)
{
    webkit_web_view_load_uri(WEBKIT_WEB_VIEW(w->widget), url);
}

void uiWebViewSetHTML(uiWebView *w, const char *html)
{
    webkit_web_view_load_html(WEBKIT_WEB_VIEW(w->widget), html, NULL);
}

void uiWebViewEval(uiWebView *w, const char *js)
{
#if WEBKIT_CHECK_VERSION(2, 40, 0)
    webkit_web_view_evaluate_javascript(WEBKIT_WEB_VIEW(w->widget),
        js, -1, NULL, NULL, NULL, NULL, NULL);
#else
    webkit_web_view_run_javascript(WEBKIT_WEB_VIEW(w->widget), js, NULL, NULL, NULL);
#endif
}
