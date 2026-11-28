import std/[os, strutils]
import ultralight_dyn
import embedded

const
  windowWidth = 720.0
  windowHeight = 460.0

  usage = """Usage: stellar_nim_ul [options] [target]

  target   URL (https://...), file, or directory to load.
           Directories load their index.html.
           Defaults to the bundled views/index.html.

Options:
  -x, --fullscreen   Open the window in fullscreen.
  -h, --help         Show this help and exit."""

var app: ULApp
var view: ULView
var api: ULJSAPI

proc printInBackend(userData: pointer, ctx: ULJSContext, thisValue: ULJSValue,
                    args: ptr ULJSValue, argc: csize_t,
                    exception: ptr ULJSValue): ULJSValue {.cdecl.} =
  var message = "hello front end from backend"
  if argc > 0 and args != nil:
    let values = cast[ptr UncheckedArray[ULJSValue]](args)
    let value = ulJSValueToString(values[0], exception)
    if value != nil:
      message = $ulStringGetData(value)
      ulDestroyString(value)
  stdout.writeLine("[backend] " & message)
  nil

proc ready(userData: pointer, ctx: ULJSContext, thisValue: ULJSValue,
           args: ptr ULJSValue, argc: csize_t,
           exception: ptr ULJSValue): ULJSValue {.cdecl.} =
  ulJSAPIEmitEventJSON(api, "backendMessage", "[\"hello front end from backend\"]")
  nil

proc onUpdate(userData: pointer) {.cdecl.} = discard

proc onClose(userData: pointer, window: ULWindow) {.cdecl.} =
  ulAppQuit(app)

proc toForwardSlashes(path: string): string =
  path.replace('\\', '/')

proc fileURLToPath(url: string): string =
  result = url[7 .. ^1]
  when defined(windows):
    if result.len > 2 and result[0] == '/' and result[2] == ':':
      result = result[1 .. ^1]
  result = result.replace('/', DirSep)

proc exeDir(): string =
  parentDir(getAppFilename())

proc defaultTargetPath(): string =
  let base = exeDir()
  for candidate in [base / "index.html", base / ".." / "views" / "index.html",
                    getCurrentDir() / "views" / "index.html",
                    getCurrentDir() / "index.html"]:
    if fileExists(candidate):
      return absolutePath(candidate)
  absolutePath(base / "index.html")

proc absoluteFileURL(path: string): string =
  let p = toForwardSlashes(absolutePath(path))
  when defined(windows):
    if p.len > 0 and p[0] != '/':
      "file:///" & p
    else:
      "file://" & p
  else:
    "file://" & p

proc prepareRuntime(): tuple[fsPath, resourcePrefix, dllDir: string] =
  embedded.prepareRuntime()

proc resolveTarget(target: string): string =
  var value = target
  if value.len == 0:
    value = defaultTargetPath()

  if value.toLowerAscii().startsWith("file://"):
    value = fileURLToPath(value)

  let lower = value.toLowerAscii()
  for scheme in ["http://", "https://", "about:", "data:", "ws://", "wss://"]:
    if lower.startsWith(scheme):
      return value

  let absPath = absolutePath(expandTilde(value))
  var filePath: string
  if dirExists(absPath):
    filePath = absPath / "index.html"
  elif fileExists(absPath):
    filePath = absPath
  else:
    stderr.writeLine("warning: '" & value & "' does not exist, loading as URL")
    return value

  absoluteFileURL(filePath)

proc parseArgs(): tuple[fullscreen: bool, target: string, showHelp: bool] =
  result = (false, "", false)
  for arg in commandLineParams():
    case arg
    of "-x", "--fullscreen":
      result.fullscreen = true
    of "-h", "--help":
      result.showHelp = true
    else:
      if arg.len > 1 and arg[0] == '-':
        stderr.writeLine("warning: unknown option '" & arg & "'")
      elif result.target.len == 0:
        result.target = arg

proc main() =
  let opts = parseArgs()
  if opts.showHelp:
    echo usage
    return

  let (fsPath, resourcePrefix, dllDir) = prepareRuntime()
  loadUltralight(dllDir)
  let targetUrl = resolveTarget(opts.target)

  let settings = ulCreateSettings()
  ulSettingsSetForceCPURenderer(settings, true)
  let fileSystemPath = ulCreateString(fsPath.cstring)
  ulSettingsSetFileSystemPath(settings, fileSystemPath)
  ulDestroyString(fileSystemPath)

  let config = ulCreateConfig()
  ulConfigSetMemoryProfile(config, lowMemory)
  ulConfigSetMemoryCacheSize(config, 8'u32 * 1024'u32 * 1024'u32)
  ulConfigSetOverrideRAMSize(config, 512'u32 * 1024'u32 * 1024'u32)
  ulConfigSetMaxHeapSize(config, 16'u32 * 1024'u32 * 1024'u32)
  ulConfigSetIdleGCIdleTime(config, 0.5)
  ulConfigSetMinLargeHeapSize(config, 1'u32 * 1024'u32 * 1024'u32)
  ulConfigSetMinSmallHeapSize(config, 256'u32 * 1024'u32)
  ulConfigSetRecycleDelay(config, 0.1)
  let resourcePath = ulCreateString(resourcePrefix.cstring)
  ulConfigSetResourcePathPrefix(config, resourcePath)
  ulDestroyString(resourcePath)

  app = ulCreateApp(settings, config)
  ulDestroySettings(settings)
  ulDestroyConfig(config)

  ulAppSetUpdateCallback(app, onUpdate, nil, nil)
  let flags =
    if opts.fullscreen:
      cuint(windowResizable or windowHidden)
    else:
      cuint(windowTitled or windowResizable or windowHidden)
  let window = ulCreateWindow(ulAppGetMainMonitor(app), windowWidth, windowHeight,
                              opts.fullscreen, flags)
  ulWindowSetTitle(window, (if opts.target.len > 0: opts.target else: "Ultralight").cstring)
  ulWindowSetCloseCallback(window, onClose, nil, nil)
  let panel = ulWindowAddPanel(window, nil, nil)
  view = ulPanelGetView(panel)

  api = ulCreateJSAPI("app")
  discard ulJSAPIBindFunction(api, "printInBackend", printInBackend, nil, nil)
  discard ulJSAPIBindFunction(api, "ready", ready, nil, nil)
  discard ulViewAttachJSAPI(view, api, jsApiAttachNone, nil, 0)

  let url = ulCreateString(targetUrl.cstring)
  ulViewLoadURL(view, url)
  ulDestroyString(url)
  ulWindowShowWhenReady(window, 0.5)
  ulAppRun(app)

  ulDestroyView(view)
  ulDestroyPanel(panel)
  ulDestroyWindow(window)
  ulDestroyJSAPI(api)
  ulDestroyApp(app)

main()
