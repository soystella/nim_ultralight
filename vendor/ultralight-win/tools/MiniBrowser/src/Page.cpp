#include "Page.h"
#include "UI.h"
#include "config/RuntimeConfig.h"
#include <Ultralight/DOM.h>
#include <Ultralight/platform/Platform.h>
#include <iostream>
#include <string>

// The bundled start page. It lists the debug shortcuts, so it is told which
// build-dependent features exist (see OnDOMReady).
static const char* const kWelcomePageURL = "file:///ui/welcome.html";

Page::Page(UI* ui)
    : ui_(ui)
{
    // The page area is a resizable column beneath the toolbar strip: the page content
    // panel, plus an inspector panel when the inspector is open. The engine provides
    // the divider between them.
    container_ = ui->window()->layout()->AddColumn({ .key = "page-area", .resizable = true });
    if (RuntimeConfig::Get().enable_javascript) {
        panel_ = container_->AddPanel({ .key = "page" });
    } else {
        // Scripting disabled for the page view; start from the window's defaults so the
        // host-owned fields and the app-level font defaults carry over.
        ViewConfig view_config = ui->window()->default_view_config();
        view_config.enable_javascript = false;
        panel_ = container_->AddPanel({ .key = "page" }, view_config);
    }
    view()->set_view_listener(this);
    view()->set_load_listener(this);
    view()->set_download_listener(this);
    view()->set_network_listener(this);
}

Page::~Page()
{
    RefPtr<View> page_view = panel_->view();
    if (page_view) {
        page_view->set_network_listener(nullptr);
        page_view->set_download_listener(nullptr);
        page_view->set_view_listener(nullptr);
        page_view->set_load_listener(nullptr);
    }

    // Handles are identity, not lifetime: dropping them would leave the page area in the
    // window's layout, so remove it explicitly (a benign no-op after the window closes).
    ui_->window()->layout()->Remove(container_);
}

void Page::ToggleInspector()
{
    if (!inspector_panel_) {
        view()->CreateLocalInspectorView();
    } else if (inspector_panel_->is_hidden()) {
        inspector_panel_->Show();
    } else {
        inspector_panel_->Hide();
    }
}

void Page::ToggleCompositorDebugInfo()
{
    view()->set_compositor_debug_info_enabled(!view()->compositor_debug_info_enabled());
}

void Page::OnChangeTitle(View* caller, const String& title)
{
    ui_->SetTitle(title);
}

void Page::OnChangeURL(View* caller, const String& url)
{
    ui_->SetURL(url);
}

void Page::OnChangeTooltip(View* caller, const String& tooltip) {}

void Page::OnAddConsoleMessage(View* caller, const ConsoleMessage& msg)
{
#if 0
    std::cout << "[OnAddConsoleMessage]\n\t"
              << "\n\tsource:\t" << (uint32_t)msg.source()
              << "\n\ttype:\t" << (uint32_t)msg.type()
              << "\n\tlevel:\t" << (uint32_t)msg.level()
              << "\n\tmessage:\t" << msg.message().utf8().data()
              << "\n\tline_number:\t" << msg.line_number()
              << "\n\tcolumn_number:\t" << msg.column_number()
              << "\n\tsource_id:\t" << msg.source_id().utf8().data()
              << "\n\tnum_arguments:\t" << msg.num_arguments() << std::endl;
#endif
}

RefPtr<View> Page::OnCreateChildView(ultralight::View* caller,
    const String& opener_url, const String& target_url,
    bool is_popup, const IntRect& popup_rect)
{

    // TODO: handle child view in new window
    return nullptr;
}

RefPtr<View> Page::OnCreateInspectorView(ultralight::View* caller, bool is_local,
    const String& inspected_url)
{
    if (inspector_panel_)
        return nullptr;

    // Dock the inspector under the page as a second panel in the resizable page area.
    inspector_panel_ = container_->AddPanel({ .key = "inspector", .size = "50%" });

    return inspector_panel_->view();
}

void Page::OnBeginLoading(View* caller, uint64_t frame_id, bool is_main_frame, const String& url)
{
    ui_->UpdatePageNavigation(caller->is_loading(), caller->CanGoBack(), caller->CanGoForward());

#if 0
    std::cout << "[OnBeginLoading]\n\t"
              << "\n\tframe_id:\t" << frame_id
              << "\n\tis_main_frame:\t" << is_main_frame
              << "\n\turl:\t" << url.utf8().data()
              << std::endl;
#endif
}

void Page::OnFinishLoading(View* caller, uint64_t frame_id, bool is_main_frame, const String& url)
{
    ui_->UpdatePageNavigation(caller->is_loading(), caller->CanGoBack(), caller->CanGoForward());
#if 0
    std::cout << "[OnFinishLoading]\n\t"
              << "\n\tframe_id:\t" << frame_id << "\n\tis_main_frame:\t" << is_main_frame
              << "\n\turl:\t" << url.utf8().data() << std::endl;
#endif
}

void Page::OnFailLoading(View* caller, uint64_t frame_id, bool is_main_frame, const String& url,
    const String& description, const String& error_domain, int error_code)
{
#if 0
    if (is_main_frame) {
        char error_code_str[16];
        sprintf(error_code_str, "%d", error_code);

        String html_string = "<html><head><style>";
        html_string += "* { font-family: sans-serif; }";
        html_string += "body { background-color: #CCC; color: #555; padding: 4em; }";
        html_string += "dt { font-weight: bold; padding: 1em; }";
        html_string += "</style></head><body>";
        html_string += "<h2>A Network Error was Encountered</h2>";
        html_string += "<dl>";
        html_string += "<dt>URL</dt><dd>" + url + "</dd>";
        html_string += "<dt>Description</dt><dd>" + description + "</dd>";
        html_string += "<dt>Error Domain</dt><dd>" + error_domain + "</dd>";
        html_string += "<dt>Error Code</dt><dd>" + String(error_code_str) + "</dd>";
        html_string += "</dl></body></html>";

        view()->LoadHTML(html_string);
    }
#endif

#if 0
    std::cout << "[OnFailLoading]\n\t"
              << "\n\tframe_id:\t" << frame_id << "\n\tis_main_frame:\t" << is_main_frame
              << "\n\turl:\t" << url.utf8().data() << "\n\tdescription:\t"
              << description.utf8().data() << "\n\terror_domain:\t" << error_domain.utf8().data()
              << "\n\terror_code:\t" << error_code << std::endl;
#endif
}

void Page::OnWindowObjectReady(ultralight::View* caller, uint64_t frame_id, bool is_main_frame,
    const String& url)
{
#if 0
    std::cout << "[OnWindowObjectReady]\n\t"
              << "\n\tframe_id:\t" << frame_id << "\n\tis_main_frame:\t" << is_main_frame
              << "\n\turl:\t" << url.utf8().data() << std::endl;
#endif
}

void Page::OnDOMReady(ultralight::View* caller, uint64_t frame_id, bool is_main_frame,
    const String& url)
{
#if 0
    std::cout << "[OnDOMReady]\n\t"
              << "\n\tframe_id:\t" << frame_id << "\n\tis_main_frame:\t" << is_main_frame
              << "\n\turl:\t" << url.utf8().data() << std::endl;
#endif

    // The start page shows a shortcut only when this build has the feature behind it.
    // Marking the root element through the DOM API works with page scripting disabled.
    if (is_main_frame && url == kWelcomePageURL) {
        dom::Element root = dom::Document::Adopt(caller->GetDOMDocument()).documentElement();
#if UL_EDITION_AT_LEAST(Plus)
        root.classList.add("has-remote-inspector");
#endif
#if UL_HAS(RENDER_TRACE)
        root.classList.add("has-render-trace");
#endif
    }
}

void Page::OnUpdateHistory(View* caller)
{
    ui_->UpdatePageNavigation(caller->is_loading(), caller->CanGoBack(), caller->CanGoForward());
}

bool Page::OnRequestDownload(View* caller, DownloadId id, const String& url)
{
    printf("Page::OnRequestDownload [%d] %s\n", id, url.utf8().data());
    return true;
}

void Page::OnBeginDownload(View* caller, DownloadId id, const String& url, const String& filename,
    int64_t expected_content_length)
{
    printf("Page::OnBeginDownload [%d] %s\n", id, url.utf8().data());
}

void Page::OnReceiveDataForDownload(View* caller, DownloadId id, RefPtr<Buffer> data)
{
    printf("Page::OnReceiveDataForDownload [%d]\n", id);
}

void Page::OnFinishDownload(View* caller, DownloadId id)
{
    printf("Page::OnFinishDownload [%d]\n", id);
}

void Page::OnFailDownload(View* caller, DownloadId id)
{
    printf("Page::OnFailDownload [%d]\n", id);
}
