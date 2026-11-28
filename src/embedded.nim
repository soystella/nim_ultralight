import std/[os, strutils]

const
  stellarBuildId {.strdefine.} = "dev"
  srcFile = currentSourcePath().replace('\\', '/')
  sourceDir = srcFile[0 ..< srcFile.rfind('/')]

type EmbeddedFile = tuple[name: string, data: string]

when defined(windows):
  const
    winBin = sourceDir & "/../vendor/ultralight-win/bin"
    winRes = sourceDir & "/../vendor/ultralight-win/resources"
    embeddedFiles: array[6, EmbeddedFile] = [
      ("AppCore.dll", staticRead(winBin & "/AppCore.dll")),
      ("Ultralight.dll", staticRead(winBin & "/Ultralight.dll")),
      ("UltralightCore.dll", staticRead(winBin & "/UltralightCore.dll")),
      ("WebCore.dll", staticRead(winBin & "/WebCore.dll")),
      ("resources/cacert.pem", staticRead(winRes & "/cacert.pem")),
      ("resources/icudt67l.dat", staticRead(winRes & "/icudt67l.dat")),
    ]
else:
  const
    linBin = sourceDir & "/../vendor/ultralight/bin"
    linRes = sourceDir & "/../vendor/ultralight/resources"
    embeddedFiles: array[6, EmbeddedFile] = [
      ("libUltralightCore.so", staticRead(linBin & "/libUltralightCore.so")),
      ("libWebCore.so", staticRead(linBin & "/libWebCore.so")),
      ("libUltralight.so", staticRead(linBin & "/libUltralight.so")),
      ("libAppCore.so", staticRead(linBin & "/libAppCore.so")),
      ("resources/cacert.pem", staticRead(linRes & "/cacert.pem")),
      ("resources/icudt67l.dat", staticRead(linRes & "/icudt67l.dat")),
    ]

proc toForwardSlashes(path: string): string =
  path.replace('\\', '/')

when defined(windows):
  proc setDllDirectoryW(lpPathName: WideCString): cint
    {.stdcall, importc: "SetDllDirectoryW".}

proc cacheRoot(): string =
  when defined(windows):
    let localAppData = getEnv("LOCALAPPDATA")
    if localAppData.len > 0: localAppData else: getTempDir()
  else:
    let xdgCache = getEnv("XDG_CACHE_HOME")
    if xdgCache.len > 0:
      xdgCache
    else:
      let home = getEnv("HOME")
      if home.len > 0: home / ".cache" else: getTempDir()

proc ensureExtracted(): string =
  result = cacheRoot() / "stellar_nim_ul" / stellarBuildId
  let marker = result / ".ready"
  if fileExists(marker):
    return
  createDir(result)
  for embedded in embeddedFiles:
    let dest = result / embedded.name
    createDir(parentDir(dest))
    writeFile(dest, embedded.data)
  writeFile(marker, stellarBuildId)

proc prepareRuntime*(): tuple[fsPath, resourcePrefix, dllDir: string] =
  let dir = ensureExtracted()
  when defined(windows):
    discard setDllDirectoryW(newWideCString(dir))
    ("", toForwardSlashes(dir / "resources") & "/", dir)
  else:
    let resAbs = toForwardSlashes(dir / "resources")
    ("/", resAbs[1 .. ^1] & "/", dir)
