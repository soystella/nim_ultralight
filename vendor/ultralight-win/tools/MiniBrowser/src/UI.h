#pragma once
#include <AppCore/AppCore.h>
#include "Config.h"
#include "Page.h"
#include "Browser.h"
#include <memory>

using namespace ultralight;

class Toolbar;

/**
* Browser UI: hosts the toolbar strip (see Toolbar) in the top pane and the page below
* it, and handles the debug hotkeys.
*
* The page exists for the whole UI lifetime (created in the constructor), so command
* handlers act on it unchecked. The toolbar is owned here and delegates commands back
* through the On* methods below; hotkeys and future chrome can share the same entry
* points.
*/
class UI : public WindowListener {
 public:
  UI(Browser* browser);
  ~UI();

  // Inherited from WindowListener
  virtual bool OnKeyEvent(ultralight::Window* window, const ultralight::KeyEvent& evt) override;
  virtual void OnClose(ultralight::Window* window) override;

  // Commands (invoked by the toolbar, and available to hotkeys and future chrome).
  void OnBack();
  void OnForward();
  void OnRefresh();
  void OnStop();
  void OnToggleTools();
  void OnNavigate(const String& url);

  /// The toolbar strip finished wiring; push the page's current state into it (events
  /// fired before the strip was wired landed on empty handles).
  void OnToolbarReady();

  RefPtr<Window> window() { return browser_->window(); }

protected:
  void CreatePage();
  void UpdatePageNavigation(bool is_loading, bool can_go_back, bool can_go_forward);
  void SetTitle(const String& title);
  void SetURL(const String& url);

  Page* page() { return page_.get(); }

  Browser* browser_;
  std::unique_ptr<Toolbar> toolbar_;

  std::unique_ptr<Page> page_;

  friend class Page;
};
