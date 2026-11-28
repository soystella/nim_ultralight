#pragma once
#include <AppCore/AppCore.h>
#include <Ultralight/DOM.h>

class UI;

/**
* The browser toolbar: back/forward/refresh/stop buttons, the address bar, and the
* inspector toggle, rendered from a script-free HTML strip (assets/ui/ui.html).
*
* This class is the in-tree example of driving page UI natively, and it hides every DOM,
* styling, and binding detail from the host: all behavior is dom::Triggers wiring
* registered once in the constructor and applied when the strip's document finishes
* parsing, and every state change mutates a held element handle (classList / style /
* value). The page itself carries no JavaScript.
*
* The strip lives in a fixed-height panel at the top of the window's layout tree, so
* the window owns its placement, sizing, and DPI.
*
* The host UI owns the toolbar and outlives it, so controls invoke the host's command
* methods (UI::OnBack and friends) through a plain reference, unchecked. Once the strip
* is wired the toolbar calls UI::OnToolbarReady(), and the host pushes current page
* state through the setters below (events that fired before wiring are benign no-ops on
* empty handles, so the ready push is what seeds the initial state).
*/
class Toolbar {
 public:
  Toolbar(ultralight::RefPtr<ultralight::Window> window, UI& ui);
  ~Toolbar();

  ultralight::RefPtr<ultralight::View> view() { return panel_->view(); }

  // --- Chrome state, rendered through the held element handles ---

  void SetLoading(bool is_loading);
  void SetCanGoBack(bool can_go_back);
  void SetCanGoForward(bool can_go_forward);

  /// Reflect the page's current URL in the address bar. Ignored while the user is
  /// editing the field (an in-progress edit is never clobbered).
  void SetURL(const ultralight::String& url);

 private:
  void NavigateToAddressInput();

  UI& ui_;
  ultralight::RefPtr<ultralight::Panel> panel_;

  // The chrome wiring, registered once in the constructor. The DOM-ready hook captures
  // the element handles below.
  ultralight::dom::Triggers listeners_;
  ultralight::dom::Element back_button_;
  ultralight::dom::Element forward_button_;
  ultralight::dom::Element refresh_button_;
  ultralight::dom::Element stop_button_;
  ultralight::dom::Element address_;

  // Address-bar interaction state: select-all on the click that focuses the field, and
  // never clobber an in-progress edit with page URL updates.
  bool address_focused_ = false;
  bool select_address_on_mouseup_ = false;
};
