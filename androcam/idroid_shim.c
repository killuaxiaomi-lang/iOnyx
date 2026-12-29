// iOS 18 asks H16ISPCaptureDeviceCreate (installed as H13ISP on 22G100); iDroid's driver (GPL-3.0,
// github.com/tiann/iDroid v0.13.0, unmodified but for its profile folder) exports ISPCaptureDeviceCreate.
extern void* dlopen(const char*, int);
extern void* dlsym(void*, const char*);
typedef int (*Create)(const void*, const void*, void**);
__attribute__((visibility("default"))) int H16ISPCaptureDeviceCreate(const void* a, const void* id, void** out) {
  void* lib = dlopen("/usr/lib/idroid-camera.dylib", 2);
  void* f = lib ? dlsym(lib, "ISPCaptureDeviceCreate") : 0;
  if (!f) return -12780;
  __asm__("mov x30, %0\n hint #7\n mov %0, x30" : "+r"(f) :: "x30"); // strip dlsym's signature
  return ((Create)f)(a, id, out);
}
