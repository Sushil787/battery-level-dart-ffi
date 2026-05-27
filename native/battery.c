#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/ps/IOPowerSources.h>
#include <IOKit/ps/IOPSKeys.h>

#define EXPORT __attribute__((visibility("default")))

// Returns battery percentage 0-100, or -1 if unavailable.
EXPORT int battery_level(void) {
    CFTypeRef info = IOPSCopyPowerSourcesInfo();
    if (info == NULL) return -1;

    CFArrayRef list = IOPSCopyPowerSourcesList(info);
    if (list == NULL) {
        CFRelease(info);
        return -1;
    }

    int percent = -1;
    if (CFArrayGetCount(list) > 0) {
        CFDictionaryRef ps = IOPSGetPowerSourceDescription(info, CFArrayGetValueAtIndex(list, 0));
        if (ps != NULL) {
            CFNumberRef current = CFDictionaryGetValue(ps, CFSTR(kIOPSCurrentCapacityKey));
            CFNumberRef max     = CFDictionaryGetValue(ps, CFSTR(kIOPSMaxCapacityKey));
            int cur = 0, mx = 0;
            if (current && max
                && CFNumberGetValue(current, kCFNumberIntType, &cur)
                && CFNumberGetValue(max, kCFNumberIntType, &mx)
                && mx > 0) {
                percent = (int)((cur * 100) / mx);
            }
        }
    }

    CFRelease(list);
    CFRelease(info);
    return percent;
}
