import std/[dynlib, os]
import ultralight_types
export ultralight_types

var
  ulCreateSettings*: proc(): ULSettings {.cdecl.}
  ulDestroySettings*: proc(settings: ULSettings) {.cdecl.}
  ulSettingsSetFileSystemPath*: proc(settings: ULSettings, path: ULString) {.cdecl.}
  ulSettingsSetForceCPURenderer*: proc(settings: ULSettings, enabled: bool) {.cdecl.}
  ulCreateConfig*: proc(): ULConfig {.cdecl.}
  ulDestroyConfig*: proc(config: ULConfig) {.cdecl.}
  ulConfigSetMemoryProfile*: proc(config: ULConfig, profile: ULMemoryProfile) {.cdecl.}
  ulConfigSetResourcePathPrefix*: proc(config: ULConfig, path: ULString) {.cdecl.}
  ulConfigSetMemoryCacheSize*: proc(config: ULConfig, size: cuint) {.cdecl.}
  ulConfigSetOverrideRAMSize*: proc(config: ULConfig, size: cuint) {.cdecl.}
  ulConfigSetMaxHeapSize*: proc(config: ULConfig, size: cuint) {.cdecl.}
  ulConfigSetIdleGCIdleTime*: proc(config: ULConfig, seconds: cdouble) {.cdecl.}
  ulConfigSetMinLargeHeapSize*: proc(config: ULConfig, size: cuint) {.cdecl.}
  ulConfigSetMinSmallHeapSize*: proc(config: ULConfig, size: cuint) {.cdecl.}
  ulConfigSetRecycleDelay*: proc(config: ULConfig, seconds: cdouble) {.cdecl.}
  ulCreateApp*: proc(settings: ULSettings, config: ULConfig): ULApp {.cdecl.}
  ulDestroyApp*: proc(app: ULApp) {.cdecl.}
  ulAppSetUpdateCallback*: proc(app: ULApp, callback: ULUpdateCallback, userData: pointer, destroy: pointer) {.cdecl.}
  ulAppGetMainMonitor*: proc(app: ULApp): ULMonitor {.cdecl.}
  ulAppRun*: proc(app: ULApp) {.cdecl.}
  ulAppQuit*: proc(app: ULApp) {.cdecl.}
  ulCreateWindow*: proc(monitor: ULMonitor, width, height: cdouble, fullscreen: bool, flags: cuint): ULWindow {.cdecl.}
  ulDestroyWindow*: proc(window: ULWindow) {.cdecl.}
  ulWindowSetTitle*: proc(window: ULWindow, title: cstring) {.cdecl.}
  ulWindowSetCloseCallback*: proc(window: ULWindow, callback: ULCloseCallback, userData: pointer, destroy: pointer) {.cdecl.}
  ulWindowAddPanel*: proc(window: ULWindow, desc: pointer, viewConfig: pointer): ULPanel {.cdecl.}
  ulDestroyPanel*: proc(panel: ULPanel) {.cdecl.}
  ulPanelGetView*: proc(panel: ULPanel): ULView {.cdecl.}
  ulWindowShowWhenReady*: proc(window: ULWindow, timeout: cdouble) {.cdecl.}
  ulCreateJSAPI*: proc(rootPath: cstring): ULJSAPI {.cdecl.}
  ulDestroyJSAPI*: proc(api: ULJSAPI) {.cdecl.}
  ulJSAPIBindFunction*: proc(api: ULJSAPI, path: cstring, callback: ULJSFunctionCallback, userData, destroy: pointer): bool {.cdecl.}
  ulJSAPIEmitEventJSON*: proc(api: ULJSAPI, eventPath, argsJson: cstring) {.cdecl.}
  ulViewAttachJSAPI*: proc(view: ULView, api: ULJSAPI, flags: cuint, rules: pointer, ruleCount: csize_t): bool {.cdecl.}
  ulViewLoadURL*: proc(view: ULView, url: ULString) {.cdecl.}
  ulDestroyView*: proc(view: ULView) {.cdecl.}
  ulCreateString*: proc(value: cstring): ULString {.cdecl.}
  ulDestroyString*: proc(value: ULString) {.cdecl.}
  ulStringGetData*: proc(value: ULString): cstring {.cdecl.}
  ulJSValueToString*: proc(value: ULJSValue, exception: ptr ULJSValue): ULString {.cdecl.}
  ulCreateJSValueStringFromCString*: proc(ctx: ULJSContext, value: cstring): ULJSValue {.cdecl.}

  appCoreHandle: LibHandle
  ultralightHandle: LibHandle

proc resolve(handle: LibHandle, name: string): pointer =
  result = symAddr(handle, name)
  if result == nil:
    raise newException(LibraryError, "missing symbol: " & name)

template bindFn(handle: LibHandle, fn: untyped) =
  fn = cast[typeof(fn)](resolve(handle, astToStr(fn)))

proc openLib(path: string): LibHandle =
  result = loadLib(path, true)
  if result == nil:
    raise newException(LibraryError, "cannot load library: " & path)

proc loadUltralight*(dllDir: string) =
  when defined(windows):
    appCoreHandle = openLib("AppCore.dll")
    ultralightHandle = openLib("Ultralight.dll")
  else:
    discard openLib(dllDir / "libUltralightCore.so")
    discard openLib(dllDir / "libWebCore.so")
    discard openLib(dllDir / "libUltralight.so")
    appCoreHandle = openLib(dllDir / "libAppCore.so")
    ultralightHandle = openLib(dllDir / "libUltralight.so")

  bindFn(appCoreHandle, ulCreateSettings)
  bindFn(appCoreHandle, ulDestroySettings)
  bindFn(appCoreHandle, ulSettingsSetFileSystemPath)
  bindFn(appCoreHandle, ulSettingsSetForceCPURenderer)
  bindFn(appCoreHandle, ulCreateApp)
  bindFn(appCoreHandle, ulDestroyApp)
  bindFn(appCoreHandle, ulAppSetUpdateCallback)
  bindFn(appCoreHandle, ulAppGetMainMonitor)
  bindFn(appCoreHandle, ulAppRun)
  bindFn(appCoreHandle, ulAppQuit)
  bindFn(appCoreHandle, ulCreateWindow)
  bindFn(appCoreHandle, ulDestroyWindow)
  bindFn(appCoreHandle, ulWindowSetTitle)
  bindFn(appCoreHandle, ulWindowSetCloseCallback)
  bindFn(appCoreHandle, ulWindowAddPanel)
  bindFn(appCoreHandle, ulDestroyPanel)
  bindFn(appCoreHandle, ulPanelGetView)
  bindFn(appCoreHandle, ulWindowShowWhenReady)

  bindFn(ultralightHandle, ulCreateConfig)
  bindFn(ultralightHandle, ulDestroyConfig)
  bindFn(ultralightHandle, ulConfigSetMemoryProfile)
  bindFn(ultralightHandle, ulConfigSetResourcePathPrefix)
  bindFn(ultralightHandle, ulConfigSetMemoryCacheSize)
  bindFn(ultralightHandle, ulConfigSetOverrideRAMSize)
  bindFn(ultralightHandle, ulConfigSetMaxHeapSize)
  bindFn(ultralightHandle, ulConfigSetIdleGCIdleTime)
  bindFn(ultralightHandle, ulConfigSetMinLargeHeapSize)
  bindFn(ultralightHandle, ulConfigSetMinSmallHeapSize)
  bindFn(ultralightHandle, ulConfigSetRecycleDelay)
  bindFn(ultralightHandle, ulCreateJSAPI)
  bindFn(ultralightHandle, ulDestroyJSAPI)
  bindFn(ultralightHandle, ulJSAPIBindFunction)
  bindFn(ultralightHandle, ulJSAPIEmitEventJSON)
  bindFn(ultralightHandle, ulViewAttachJSAPI)
  bindFn(ultralightHandle, ulViewLoadURL)
  bindFn(ultralightHandle, ulDestroyView)
  bindFn(ultralightHandle, ulCreateString)
  bindFn(ultralightHandle, ulDestroyString)
  bindFn(ultralightHandle, ulStringGetData)
  bindFn(ultralightHandle, ulJSValueToString)
  bindFn(ultralightHandle, ulCreateJSValueStringFromCString)
