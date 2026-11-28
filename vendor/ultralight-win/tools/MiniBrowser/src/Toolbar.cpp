#include "Toolbar.h"
#include "UI.h"
#include <Ultralight/URL.h>
#include <string>

using namespace ultralight;

// Turns address-bar input into a loadable URL: pass known schemes through as parsed,
// try an http:// prefix for host-shaped input, and fall back to a web search otherwise.
static String NormalizeAddressInput(const String& input)
{
    URL typed { input };
    if (typed) {
        String scheme = typed.scheme();
        if (scheme == "http" || scheme == "https" || scheme == "file" || scheme == "inspector"
            || scheme == "about" || scheme == "data")
            return typed;
    }

    // Host-shaped input: an IP, localhost, or a dotted name. Free text (spaces, no dot)
    // never parses as a host, so it falls through to the search arm.
    URL with_http { String("http://") + input };
    if (with_http) {
        std::string host(with_http.host().utf8().data(), with_http.host().utf8().length());
        if (host == "localhost" || host.find('.') != std::string::npos)
            return with_http;
    }

    URL search { "https://www.google.com/search" };
    search.AppendQueryParameter("q", input);
    return search;
}

Toolbar::Toolbar(RefPtr<Window> window, UI& ui)
    : ui_(ui)
{
    panel_ = window->AddPanel({ .key = "toolbar", .size = "44px" });

    // Every control is wired by selector; the strip's page runs no script of its own.
    // The command buttons delegate straight to UI's public methods (the receiver form).
    listeners_.On("#back", "click", ui_, &UI::OnBack);
    listeners_.On("#forward", "click", ui_, &UI::OnForward);
    listeners_.On("#refresh", "click", ui_, &UI::OnRefresh);
    listeners_.On("#stop", "click", ui_, &UI::OnStop);
    listeners_.On("#toggle-tools", "click", ui_, &UI::OnToggleTools);
    listeners_.On("#address", "keydown", [this](dom::Event e, dom::Element) {
        if (e.AsKeyboard().key() == "Enter")
            NavigateToAddressInput();
    });
    // Select-all on the click that gives the field focus (and only that one), the way
    // desktop browsers behave: focusin arms it, the next mouseup performs it.
    listeners_.On("#address", "focusin", [this] {
        address_focused_ = true;
        select_address_on_mouseup_ = true;
    });
    listeners_.On("#address", "focusout", [this] {
        address_focused_ = false;
        select_address_on_mouseup_ = false;
    });
    listeners_.On("#address", "mouseup", [this](dom::Element address) {
        if (select_address_on_mouseup_)
            address.AsInput().select();
        select_address_on_mouseup_ = false;
    });
    listeners_.OnDOMReady([this](dom::Document doc) {
        back_button_ = doc.getElementById("back");
        forward_button_ = doc.getElementById("forward");
        refresh_button_ = doc.getElementById("refresh");
        stop_button_ = doc.getElementById("stop");
        address_ = doc.getElementById("address");
        ui_.OnToolbarReady();
    });
    if (listeners_.AttachTo(view().get()))
        view()->LoadURL("file:///ui/ui.html");
}

Toolbar::~Toolbar()
{
    listeners_.DetachFrom(view().get());
}

void Toolbar::SetLoading(bool is_loading)
{
    if (is_loading) {
        refresh_button_.style.display = "none";
        stop_button_.style.display = "flex";
    } else {
        refresh_button_.style.display = "flex";
        stop_button_.style.display = "none";
    }
}

void Toolbar::SetCanGoBack(bool can_go_back)
{
    back_button_.classList.toggle("disabled", !can_go_back);
}

void Toolbar::SetCanGoForward(bool can_go_forward)
{
    forward_button_.classList.toggle("disabled", !can_go_forward);
}

void Toolbar::SetURL(const String& url)
{
    // Never clobber an in-progress edit.
    if (address_focused_)
        return;
    address_.value = url.utf8().data();
}

void Toolbar::NavigateToAddressInput()
{
    std::string input = std::string(address_.value);
    address_.blur();
    if (input.empty())
        return;
    ui_.OnNavigate(NormalizeAddressInput(input.c_str()));
}
