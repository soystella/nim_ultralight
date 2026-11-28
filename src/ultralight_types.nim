type
  ULApp* = pointer
  ULConfig* = pointer
  ULSettings* = pointer
  ULMonitor* = pointer
  ULWindow* = pointer
  ULPanel* = pointer
  ULView* = pointer
  ULJSAPI* = pointer
  ULString* = pointer
  ULJSContext* = pointer
  ULJSValue* = pointer
  ULMemoryProfile* {.size: sizeof(cint).} = enum
    balanced = 0, lowMemory = 1, performance = 2

  ULUpdateCallback* = proc(userData: pointer) {.cdecl.}
  ULCloseCallback* = proc(userData: pointer, window: ULWindow) {.cdecl.}
  ULJSFunctionCallback* = proc(userData: pointer, ctx: ULJSContext,
                               thisValue: ULJSValue, args: ptr ULJSValue,
                               argc: csize_t, exception: ptr ULJSValue): ULJSValue {.cdecl.}

const
  windowTitled* = 1 shl 1
  windowResizable* = 1 shl 2
  windowHidden* = 1 shl 4
  jsApiAttachNone* = 0'u32
