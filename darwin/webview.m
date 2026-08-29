#import <Cocoa/Cocoa.h>
#import <WebKit/WebKit.h>
#include <ui.h>
#include <ui_darwin.h>
#include "../ui_webview.h"

#define uiWebViewSignature 0x57565631
#define uiWebView(this) ((uiWebView *)(this))

struct uiWebView {
    uiDarwinControl c;
    WKWebView *view;
};

uiDarwinControlAllDefaults(uiWebView, view)

uiWebView *uiNewWebView(int debug)
{
    uiWebView *w;
    WKWebViewConfiguration *configuration;

    uiDarwinNewControl(uiWebView, w);

    configuration = [[WKWebViewConfiguration alloc] init];
    if (debug)
        [[configuration preferences] setValue:@YES forKey:@"developerExtrasEnabled"];

    w->view = [[WKWebView alloc] initWithFrame:NSZeroRect configuration:configuration];
    if (debug && [w->view respondsToSelector:NSSelectorFromString(@"setInspectable:")])
        [w->view setValue:@YES forKey:@"inspectable"];

    [configuration release];
    return w;
}

void uiWebViewNavigate(uiWebView *w, const char *url)
{
    NSString *s = [NSString stringWithUTF8String:url];
    NSURL *u = [NSURL URLWithString:s];
    if (u == nil)
        return;
    [w->view loadRequest:[NSURLRequest requestWithURL:u]];
}

void uiWebViewSetHTML(uiWebView *w, const char *html)
{
    NSString *s = [NSString stringWithUTF8String:html];
    [w->view loadHTMLString:s baseURL:nil];
}

void uiWebViewEval(uiWebView *w, const char *js)
{
    NSString *s = [NSString stringWithUTF8String:js];
    [w->view evaluateJavaScript:s completionHandler:nil];
}
