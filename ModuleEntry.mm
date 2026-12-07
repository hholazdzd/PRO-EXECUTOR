#import <Foundation/Foundation.h>
#include "NativeCore.h"

__attribute__((constructor))
static void OnModuleLoaded() {
    @autoreleasepool {
        NativeCore::Initialize("iPadOS-BaseModule");
        NSString *msg = [NSString stringWithUTF8String:NativeCore::RunSafeTask("ping").c_str()];
        NSLog(@"%@", msg);
    }
}
