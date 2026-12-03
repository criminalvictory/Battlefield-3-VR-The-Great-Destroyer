// Small DLLs for tools/xrchecktest.cpp, one source built five ways (CMakeLists.txt): what an OpenXR runtime's or layer's library can be
// on a player's PC, made here so the check is tried on the real thing. Never shipped (tools/package.ps1 packs named files only).
//   XRCHECKTEST_DEP        xrchecktest_dep.dll: a DLL another needs
//   XRCHECKTEST_DEPVC      msvcp140_xrchecktest.dll: the same, named as Microsoft's Visual C++ runtime's files are
//   XRCHECKTEST_NEEDS      xrchecktest_needs.dll: needs both (copied alone, Windows can't load it: error 126)
//   XRCHECKTEST_INITFAILS  xrchecktest_initfails.dll: its start-up refuses (error 1114)
//   XRCHECKTEST_RUNTIME    xrchecktest_runtime.dll: an OpenXR runtime that loads and refuses every instance (XR_ERROR_RUNTIME_FAILURE):
//                          the real OpenXR loader goes past it to the API layers; with XRCHECKTEST_UNAVAILABLE set, it answers
//                          XR_ERROR_RUNTIME_UNAVAILABLE itself (the loader passes it through: -51 with the runtime loaded)
#include <windows.h>

#if defined(XRCHECKTEST_DEP)
extern "C" __declspec(dllexport) int XrCheckTestDep() { return 7; }

#elif defined(XRCHECKTEST_DEPVC)
extern "C" __declspec(dllexport) int XrCheckTestDepVc() { return 11; }

#elif defined(XRCHECKTEST_NEEDS)
extern "C" __declspec(dllimport) int XrCheckTestDep();
extern "C" __declspec(dllimport) int XrCheckTestDepVc();
extern "C" __declspec(dllexport) int XrCheckTestNeeds() { return XrCheckTestDep() + XrCheckTestDepVc(); }

#elif defined(XRCHECKTEST_INITFAILS)
BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) { return reason == DLL_PROCESS_ATTACH ? FALSE : TRUE; }

#elif defined(XRCHECKTEST_RUNTIME)
#include <cstring>

#include <openxr/openxr.h>
#include <openxr/openxr_loader_negotiation.h>

namespace {
XRAPI_ATTR XrResult XRAPI_CALL Enumerate(const char*, uint32_t, uint32_t* count, XrExtensionProperties*) {
    if (count)
        *count = 0;
    return XR_SUCCESS;
}
// (XRCHECKTEST_UNAVAILABLE set in the process: XR_ERROR_RUNTIME_UNAVAILABLE instead, the runtime's own, as a runtime not ready yet may answer.)
XRAPI_ATTR XrResult XRAPI_CALL Create(const XrInstanceCreateInfo*, XrInstance*) {
    return GetEnvironmentVariableA("XRCHECKTEST_UNAVAILABLE", nullptr, 0) ? XR_ERROR_RUNTIME_UNAVAILABLE : XR_ERROR_RUNTIME_FAILURE;
}
XRAPI_ATTR XrResult XRAPI_CALL GetProc(XrInstance, const char* name, PFN_xrVoidFunction* function) {
    if (!name || !function)
        return XR_ERROR_VALIDATION_FAILURE;
    if (!std::strcmp(name, "xrEnumerateInstanceExtensionProperties")) {
        *function = reinterpret_cast<PFN_xrVoidFunction>(Enumerate);
        return XR_SUCCESS;
    }
    if (!std::strcmp(name, "xrCreateInstance")) {
        *function = reinterpret_cast<PFN_xrVoidFunction>(Create);
        return XR_SUCCESS;
    }
    *function = nullptr;
    return XR_ERROR_FUNCTION_UNSUPPORTED;
}
}  // namespace

// (Exported by its plain name, as the loader asks for it: a 32-bit __stdcall name is decorated otherwise.)
#pragma comment(linker, "/EXPORT:xrNegotiateLoaderRuntimeInterface=_xrNegotiateLoaderRuntimeInterface@8")
extern "C" XrResult XRAPI_CALL xrNegotiateLoaderRuntimeInterface(const XrNegotiateLoaderInfo* info, XrNegotiateRuntimeRequest* request) {
    if (!info || !request)
        return XR_ERROR_INITIALIZATION_FAILED;
    request->runtimeInterfaceVersion = 1;
    request->runtimeApiVersion = XR_MAKE_VERSION(1, 0, 0);
    request->getInstanceProcAddr = GetProc;
    return XR_SUCCESS;
}
#endif
