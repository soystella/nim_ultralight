#include "UI.h"
#include "Toolbar.h"
#include "config/RuntimeConfig.h"
#include <cstdio>

static UI* g_ui = 0;

// F4: dump renderer + GPU memory statistics to stdout.
static void DumpMemoryStats()
{
    auto stats = App::instance()->renderer()->GetMemoryUsage();
    printf("%s\n", stats.utf8().data());

    GPUMemoryStats gpu_stats;
    if (App::instance()->GetGPUMemoryStats(gpu_stats)) {
        auto mb = [](uint64_t bytes) { return bytes / (1024.0 * 1024.0); };
        printf("-- GPU Driver (%s) --\n", gpu_stats.adapter_description);
        printf("Textures:        %8.2f MB (%u)\n", mb(gpu_stats.texture_bytes),
               gpu_stats.texture_count);
        printf("Render Targets:  %8.2f MB (%u)\n", mb(gpu_stats.render_target_bytes),
               gpu_stats.render_target_count);
        printf("Geometry:        %8.2f MB (%u)\n", mb(gpu_stats.geometry_bytes),
               gpu_stats.geometry_count);
        printf("Swap Chains:     %8.2f MB (%u)\n", mb(gpu_stats.swap_chain_bytes),
               gpu_stats.swap_chain_count);
        printf("Transient:       %8.2f MB\n", mb(gpu_stats.transient_bytes));
        if (gpu_stats.allocator_committed_bytes)
            printf("Allocator:       %8.2f MB committed\n",
                   mb(gpu_stats.allocator_committed_bytes));
        printf("Process Usage:   %8.2f MB (budget %.2f MB)\n",
               mb(gpu_stats.process_usage_bytes), mb(gpu_stats.process_budget_bytes));
        printf("\n");
    }
    // Make the dump visible immediately when stdout is redirected (fully buffered on a pipe).
    fflush(stdout);
}

#if UL_EDITION_AT_LEAST(Plus)
// F2: start the remote inspector server; other Ultralight apps connect by loading
// inspector://<address>:7676.
static void StartRemoteInspector()
{
    if (App::instance()->renderer()->StartRemoteInspectorServer("0.0.0.0", 7676))
        printf("[Remote Inspector] Listening on port 7676. Connect from another Ultralight app "
               "by loading inspector://127.0.0.1:7676\n");
    else
        printf("[Remote Inspector] Failed to start.\n");
    fflush(stdout);
}
#endif

UI::UI(Browser* browser)
    : browser_(browser)
{
    g_ui = this;

    // The toolbar cannot call back before the page exists: its wiring fires on later
    // update ticks, and CreatePage() runs before this constructor returns, making the
    // page a UI-lifetime invariant (command handlers act on it unchecked). The toolbar
    // is also constructed first so its strip panel sits above the page area in the
    // window's layout tree.
#ifdef ENABLE_TOOLBAR
    toolbar_ = std::make_unique<Toolbar>(window(), *this);
#endif
    CreatePage();

    // The window was created hidden; it opens once the toolbar and the start page have
    // settled, so the first frame is never blank.
    window()->ShowWhenReady();
}

UI::~UI()
{
    toolbar_.reset();
    g_ui = nullptr;
}

void UI::OnBack() { page_->view()->GoBack(); }

void UI::OnForward() { page_->view()->GoForward(); }

void UI::OnRefresh() { page_->view()->Reload(); }

void UI::OnStop() { page_->view()->Stop(); }

void UI::OnToggleTools() { page_->ToggleInspector(); }

void UI::OnNavigate(const String& url) { page_->view()->LoadURL(url); }

void UI::OnToolbarReady()
{
    auto view = page_->view();
    UpdatePageNavigation(view->is_loading(), view->CanGoBack(), view->CanGoForward());
    SetURL(view->url());
}

bool UI::OnKeyEvent(ultralight::Window* window, const ultralight::KeyEvent& evt)
{
    // The debug hotkeys act on key-down and consume every event type for their key, so
    // the page never sees them. Keys for features this build lacks fall through to the
    // page (the start page lists only the shortcuts that exist).
    bool pressed = evt.type == KeyEvent::kType_RawKeyDown;
    switch (evt.virtual_key_code) {
#if UL_EDITION_AT_LEAST(Plus)
    case KeyCodes::GK_F2:
        if (pressed)
            StartRemoteInspector();
        return false;
#endif
    case KeyCodes::GK_F3:
        if (pressed)
            page_->ToggleCompositorDebugInfo();
        return false;
    case KeyCodes::GK_F4:
        if (pressed)
            DumpMemoryStats();
        return false;
    case KeyCodes::GK_F5:
        if (pressed) {
            App::instance()->renderer()->PurgeMemory();
            printf("Memory purged.\n");
            fflush(stdout);
        }
        return false;
#if UL_HAS(RENDER_TRACE)
    case KeyCodes::GK_F6:
        if (pressed)
            browser_->ToggleRenderTrace();
        return false;
#endif
    default:
        return true;
    }
}

void UI::OnClose(ultralight::Window* window) { App::instance()->Quit(); }

void UI::CreatePage()
{
    page_.reset(new Page(this));
    page_->view()->LoadURL(RuntimeConfig::Get().initial_url.c_str());
}

void UI::UpdatePageNavigation(bool is_loading, bool can_go_back, bool can_go_forward)
{
    if (!toolbar_)
        return;
    toolbar_->SetLoading(is_loading);
    toolbar_->SetCanGoBack(can_go_back);
    toolbar_->SetCanGoForward(can_go_forward);
}

void UI::SetTitle(const String& title) { browser_->SetTitle(title); }

void UI::SetURL(const ultralight::String& url)
{
    if (toolbar_)
        toolbar_->SetURL(url);
}
