#import <Foundation/Foundation.h>
#include "NativeCore.h"
#include "ModuleConfig.h"

__attribute__((constructor))
static void OnModuleLoaded() {
    @autoreleasepool {
        NativeCore::Initialize(ModuleConfig::kModuleName);
        NSString *msg = [NSString stringWithUTF8String:NativeCore::RunSafeTask("ping").c_str()];
        NSLog(@"[%@ v%s] %@",
              [NSString stringWithUTF8String:ModuleConfig::kModuleName],
              ModuleConfig::kModuleVersion,
              msg);
    }
}
