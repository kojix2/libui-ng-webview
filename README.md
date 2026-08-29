# libui-ng-webview

WebView control for [libui-ng](https://github.com/libui-ng/libui-ng).

`uiWebView` is a normal `uiControl` and can be added to libui-ng containers. The WebView implementation lives in this separate library so libui-ng itself does not gain a browser dependency.

## Platforms

- Linux: WebKitGTK 4.1
- macOS: WKWebView
- Windows: WebView2

## Build

libui-ng must be built or installed first.

```sh
meson setup build \
  -Dlibui_include=/path/to/libui-ng \
  -Dlibui_libdir=/path/to/libui-ng/builddir/meson-out
meson compile -C build
```

Build a static library with:

```sh
meson setup build --default-library=static \
  -Dlibui_include=/path/to/libui-ng \
  -Dlibui_libdir=/path/to/libui-ng/builddir/meson-out
meson compile -C build
```

Linux requires the GTK 3 and WebKitGTK 4.1 development packages.

Windows also requires the WebView2 SDK headers. Pass their include directory when Meson cannot find `WebView2.h`:

```sh
-Dwebview2_include=/path/to/Microsoft.Web.WebView2/build/native/include
```

## Usage

```c
#include <ui.h>
#include <ui_webview.h>

uiWebView *webview = uiNewWebView(0);
uiWebViewNavigate(webview, "https://example.com");
uiWindowSetChild(window, uiControl(webview));
```

Available functions:

```c
uiWebView *uiNewWebView(int debug);
void uiWebViewNavigate(uiWebView *w, const char *url);
void uiWebViewSetHTML(uiWebView *w, const char *html);
void uiWebViewEval(uiWebView *w, const char *js);
```

See `examples/basic.c` for a complete example.

## License

MIT
